"""Show a recorded story to fresh AI readers who know nothing about the game.

Usage: python Scripts/BlindRead.py OUTPUT NAME=RECORDING [NAME=RECORDING ...]
See docs/blind-reading.md.
"""

import argparse
import base64
import json
import os
import queue
import subprocess
import sys
import tempfile
import threading
from collections.abc import Callable
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any, NamedTuple


class Beat(NamedTuple):
    image: Path
    title: str
    body: str
    rows: str
    prompt: str


class Stop(NamedTuple):
    reached: Callable[[Beat], bool]
    question: str


SYSTEM = (
    "You are playing a first-person computer game for the first time. You will be shown moments "
    "from one playthrough, in order, a few at a time. Somebody else is steering, so you cannot "
    "choose the route. Fights and long walks between moments are left out. After each group, "
    "answer as the player from what you have seen so far. Give your honest first impression, "
    "including boredom, doubt or confusion. Say so when you don't know. Do not try to guess "
    "what the makers want to hear. Answer in under 150 words unless asked for more."
)
NEXT = "What do you think is going on, and what would you do next? Why?"
PERSON = (
    "Describe the person you just spoke to and their situation, as you understand it. "
    "How did what they said strike you? "
)
# Questions stay neutral. A question must not reveal a fact the reader may have missed.
STOPS = [
    Stop(
        lambda b: b.prompt == "[E] Take Rowan tonic",
        "What are you here to do, for whom, and why does it matter to them? "
        "What would you do next?",
    ),
    Stop(lambda b: b.title == "boarding tally", PERSON + NEXT),
    Stop(lambda b: b.title == "Passenger roll", PERSON + NEXT),
    Stop(
        lambda b: b.prompt == "[E] Take Namesake relic",
        "What are you trying to do now? What questions are still open in your mind?",
    ),
    Stop(
        lambda b: b.prompt == "[E] Return the Namesake",
        "Would you press E now? What do you expect to happen if you do?",
    ),
    Stop(lambda b: b.title == "burial tablets", NEXT),
    Stop(lambda b: b.title == "Edda" and "Belfry" in b.body, PERSON + NEXT),
    Stop(
        lambda b: b.prompt == "The last crossing has been tolled",
        "What have you just done, and for whom? What would you do next? Why?",
    ),
    Stop(
        lambda b: b.title == "Adventure complete",
        "The adventure is over. Use up to 400 words. 1. Tell the story in your own words. "
        "2. For each person you spoke to, say who they were and what became of them. "
        "3. What stood in your way down there, and why was it there? "
        "4. What confused you, felt wrong or was never explained? "
        "5. Which single line do you remember best?",
    ),
]


def load(recording: Path) -> list[Beat]:
    beats = []
    for line in (recording / "beats.txt").read_text("utf-8").splitlines():
        image, title, body, rows, prompt = line.split("StoryBeat\t")[1].split("\t")
        beats.append(Beat(recording / image, title, body, rows, prompt))
    return beats


def groups(beats: list[Beat]) -> list[tuple[list[Beat], str]]:
    result = []
    start = 0
    for stop in STOPS:
        end = next(
            (i for i in range(start, len(beats)) if stop.reached(beats[i])), None
        )
        if end is None:
            raise ValueError(f"The recording never reaches: {stop.question}")
        result.append((beats[start : end + 1], stop.question))
        start = end + 1
    if start != len(beats):
        raise ValueError(f"{len(beats) - start} moments follow the last question")
    return result


def message(beats: list[Beat], question: str) -> str:
    content: list[dict[str, Any]] = []
    for beat in beats:
        data = base64.b64encode(beat.image.read_bytes()).decode()
        content.append(
            {
                "type": "image",
                "source": {"type": "base64", "media_type": "image/png", "data": data},
            }
        )
        words = [beat.title, beat.body, beat.rows, beat.prompt]
        text = "\n".join(word for word in words if word)
        content.append({"type": "text", "text": f"On screen:\n{text or '(no text)'}"})
    content.append({"type": "text", "text": question})
    return json.dumps({"type": "user", "message": {"role": "user", "content": content}})


def read(
    story: list[tuple[list[Beat], str]], command: list[str], model: str, timeout: float
) -> list[dict[str, str]]:
    # No project files, tools, web access or personal instructions may reach the reader.
    arguments = [
        *command,
        "--print",
        "--safe-mode",
        "--restricted",
        "--strict-mcp-config",
        "--disable-slash-commands",
        "--no-session-persistence",
        "--verbose",
        "--tools",
        "",
        "--model",
        model,
        "--system-prompt",
        SYSTEM,
        "--input-format",
        "stream-json",
        "--output-format",
        "stream-json",
    ]
    # A reader started from an agent session must not inherit that session.
    environment = {k: v for k, v in os.environ.items() if not k.startswith("CLAUDE")}
    answers = []
    with tempfile.TemporaryDirectory() as empty, tempfile.TemporaryFile("w+") as errors:
        process = subprocess.Popen(
            arguments,
            cwd=empty,
            env=environment,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=errors,
            encoding="utf-8",
        )
        assert process.stdin and process.stdout
        output = process.stdout
        lines: queue.Queue[str] = queue.Queue()

        def pump() -> None:
            for line in output:
                lines.put(line)
            lines.put("")

        pumping = threading.Thread(target=pump, daemon=True)
        pumping.start()
        try:
            # Each answer is final before the next moments are sent.
            for beats, question in story:
                process.stdin.write(message(beats, question) + "\n")
                process.stdin.flush()
                while True:
                    line = lines.get(timeout=timeout)
                    if not line:
                        errors.seek(0)
                        raise RuntimeError(f"Reader stopped early: {errors.read()}")
                    if not line.startswith("{"):
                        continue
                    event = json.loads(line)
                    if event["type"] == "system" and event.get("subtype") == "init":
                        if event["tools"] or event["mcp_servers"]:
                            raise RuntimeError("The reader has tools and is not blind")
                    if event["type"] == "result":
                        break
                if event["is_error"]:
                    raise RuntimeError(f"Reader failed: {event.get('result')}")
                last = beats[-1]
                answers.append(
                    {
                        "after": last.title or last.prompt,
                        "question": question,
                        "answer": event["result"],
                    }
                )
            process.stdin.close()
            process.wait(timeout=30)
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()
            pumping.join(timeout=5)
    return answers


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("recordings", nargs="+", metavar="NAME=RECORDING")
    parser.add_argument("--readers", type=int, default=4)
    parser.add_argument("--parallel", type=int, default=4)
    parser.add_argument("--model", default="claude-sonnet-5-6")
    parser.add_argument("--timeout", type=float, default=240, help="seconds per answer")
    parser.add_argument("--claude", nargs="+", default=["claude"])
    options = parser.parse_args()
    stories = {}
    for recording in options.recordings:
        name, _, path = recording.partition("=")
        stories[name] = groups(load(Path(path)))
    options.output.mkdir(parents=True, exist_ok=True)

    def run(job: tuple[str, int]) -> str | None:
        name, number = job
        try:
            answers = read(
                stories[name], options.claude, options.model, options.timeout
            )
        except (RuntimeError, OSError, queue.Empty, subprocess.TimeoutExpired) as error:
            return f"{name} reader {number}: {error or type(error).__name__}"
        text = f"# {name}, reader {number} ({options.model})\n"
        for entry in answers:
            text += f"\n## After: {entry['after']}\n\n> {entry['question']}\n\n{entry['answer']}\n"
        (options.output / f"{name}-{number}.md").write_text(text, "utf-8", newline="\n")
        print(f"{name} reader {number} finished", flush=True)
        return None

    jobs = [(name, n + 1) for n in range(options.readers) for name in stories]
    with ThreadPoolExecutor(options.parallel) as pool:
        failures = [failure for failure in pool.map(run, jobs) if failure]
    if failures:
        sys.exit("\n".join(failures))


if __name__ == "__main__":
    main()
