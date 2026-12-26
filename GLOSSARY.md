# Glossary

Use these terms in issues, code, tests and documentation.

| Term | Meaning |
| --- | --- |
| **Character** | The person the player controls and everything that belongs to them, wherever they are. A character keeps their progress from one adventure to the next. |
| **Class** | A character's calling, which decides the skills they can learn. Fighter is the only class. |
| **Attribute** | A number the player raises with points: two at [character creation](docs/persistence.md#character-creation) and one for each level gained. Strength adds [weapon damage](docs/combat.md#strength). Vigour and Endurance add 10 maximum health and stamina. |
| **Skill** | An ability that changes how the character fights. A class has its own [skills](docs/combat.md#skills), and learning one uses a skill point. |
| **Skill point** | What learning a skill costs. Levels 2, 4 and 6 bring one each. |
| **Stagger** | How hard a strike knocks a foe off balance. [Enough of it](docs/combat.md#stagger) breaks a raised shield or stops an attack. |
| **Character creation** | The steps that make a new character: name, class, two attribute points, glove colour and a summary. The character exists only once the player confirms the summary. |
| **Character sheet** | The page that shows a character, what their points and gear come to, and where they [spend attribute points and learn skills](docs/inventory.md#character-sheet). |
| **Journal** | The page that lists the adventures a character has begun, what to do next and what they have done. It never names a step still ahead. The Field journal is an item, and a different thing. |
| **Settings** | The player’s own choices of volume, mouse and display. They belong to the computer, not to a character. |
| **Title screen** | The first screen of the game, over the untouched village. The player continues, creates, loads or deletes a character there. Nobody is being played while it is open. |
| **Standard fighter** | The known character that automated scenarios and practice rooms use: a Fighter with no name and no attribute points spent. A player never gets one in their saves. |
| **Trial character** | A character made by a launch from `Game.ps1` for trying the game out, in a save folder apart from the player's own. |
| **Adventure** | A story with a goal and an ending, such as bringing the Namesake home. Each has a [status](docs/persistence.md#adventures) for each character: unavailable, available, active or complete. |
| **Current adventure** | The one whose objective the game shows: the active adventure, or else the first available one. |
| **Objective** | What to do next in the current adventure. The road, the pause menu and the journal show it. |
| **Dungeon** | A place where an adventure happens, such as the Barrow. |
| **Landing** | A place that saves the game and sets the return point. The checkpoints are landings, and so are the places in and around Hollowmere that save: its edge, the square, the sun arch, the well, the west gate and the rest on the western road. |
| **Checkpoint** | A landing in a dungeon. It saves the game when the character reaches it. Each dungeon has its own, and they only advance within it. |
| **Way** | A route in and out of Hollowmere, such as the sun arch. It has a landing for each direction. |
| **Save** | The stored state of one character and their world. The game writes it automatically. |
| **Snapshot** | The character record and world state captured at one moment. Retry restores it and a save stores it. |
| **Return point** | Where the character stands after a retry or a load. |
| **Discovery** | A story fact the character has learned or an event they have caused, such as the burial rite. |
| **Award** | XP given once for a named achievement. |
| **Level** | How far a character has grown, from 1 to 6. It follows from their [total XP](docs/inventory.md#level-increases). |
| **Stable ID** | The permanent name of a world object in saves. It stays the same on every launch and is never reused. |

Avoid **run** for a character's progress, because quitting no longer ends it. Use **level** only for character level, never for a place.
