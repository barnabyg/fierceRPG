#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "VaultHUD.h"
#include "VaultWalkSteps.h"

// Record what a player could see and read at each beat of a walk, for a reader who has never seen the game.
// Text checks are recorded instead of asserted, so the same walk can record an earlier script.
class FVaultStory
{
public:
	const bool bRecording = FParse::Param(FCommandLine::Get(), TEXT("CaptureStory"));

	static bool ReadsText(VaultWalk::EStep Action)
	{
		using S = VaultWalk::EStep;
		return Action == S::ReadText || Action == S::MenuRow || Action == S::MissingRow || Action == S::Clue;
	}
	// Returns true while the walk should hold still for a settled view.
	bool Hold(const UWorld& World, const AVaultHUD& HUD, const VaultWalk::FStep& Step)
	{
		using S = VaultWalk::EStep;
		// The smith's first speech has no text check of its own.
		const FStringView Name(Step.Text);
		const bool View = Step.Action == S::Capture &&
		                  (Name.StartsWith(TEXT("Story")) || Name.EndsWith(TEXT("Greeting.png")));
		if (!bRecording || !(View || ReadsText(Step.Action) || (Step.Action == S::Prompt && *Step.Text)))
			return false;
		const double Now = World.GetTimeSeconds();
		if (Settle == 0)
		{
			if (!View && Seen.Contains(Describe(HUD)))
				return false;
			Settle = Now + 1.2;
			return true;
		}
		if (Now < Settle)
			return true;
		if (!bTaken)
		{
			const FString Words = Describe(HUD);
			Seen.Add(Words);
			const FString Shot = FString::Printf(TEXT("%03d.png"), ++Beats);
			UE_LOG(LogTemp, Display, TEXT("StoryBeat\t%s\t%s"), *Shot, *Words);
			FScreenshotRequest::RequestScreenshot(FPaths::ScreenShotDir() / TEXT("Story") / Shot, false,
			                                      false);
			bTaken = true;
			Settle = Now + .1;
			return true;
		}
		Settle = 0;
		bTaken = false;
		return false;
	}

private:
	static FString Describe(const AVaultHUD& HUD)
	{
		const auto Page = HUD.MenuPage();
		const FString Rows = FString::Join(Page.Rows, TEXT(" | "));
		FString Words =
		    FString::Printf(TEXT("%s\t%s\t%s\t%s"), *Page.Title, *Page.Body, *Rows, *HUD.InteractionPrompt());
		Words.ReplaceInline(TEXT("\n"), TEXT(" "));
		return Words;
	}
	// One walk is split across many latent commands.
	inline static TSet<FString> Seen;
	inline static int32 Beats = 0;
	double Settle = 0;
	bool bTaken = false;
};
#endif
