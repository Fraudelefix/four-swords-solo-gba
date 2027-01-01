# Four Swords Solo (GBA)

Play the **Four Swords** half of *The Legend of Zelda: A Link to the Past & Four Swords* (Game Boy Advance) **alone**, with one console and no link cable.

You control two Links, with controls modelled on the single-player mode of *Four Swords Anniversary Edition* (Nintendo DSi). The stages, items and bosses are the ones from the GBA game: none of the DS version's extra content is added.

![Walking up to the other Link, carrying him, throwing him](docs/lift_the_other_link.png)

**No ROM is included here, and none will be provided.** You need your own copy of the game.

- **Download:** [Europe patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_EU.bps) · [USA patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_USA.bps) · [all releases](https://github.com/Fraudelefix/four-swords-solo-gba/releases)
- **How to install, controls, troubleshooting:** [INSTRUCTIONS.md](INSTRUCTIONS.md)

## Made with Claude

This patch was made with **Claude**, Anthropic's AI model. Fraudelefix chose what the patch should do and tried it in play. Claude wrote the code, the test scripts and this documentation, and ran the automated tests. Please report anything that looks wrong: see [Testing](#testing) for what was and wasn't checked.

## Based on these projects

The solo rules could only be reproduced because other people had already taken these games apart:

| Project | What it was used for |
|---|---|
| [0jasonn/fsae](https://github.com/0jasonn/fsae) | Decompilation of *Four Swords Anniversary Edition*. Main reference for how the DS solo mode behaves, and for the meaning of the game's data |
| [999sian/four-swords-anniversary-decomp](https://github.com/999sian/four-swords-anniversary-decomp) | Second decompilation of the same game, used as a cross-check |
| [camthesaxman/zeldaalttp](https://github.com/camthesaxman/zeldaalttp) | Disassembly of the GBA game (USA). Used to find the matching code on the GBA side |

An earlier hack, [Zelda Four Swords Solo on romhacking.net](https://www.romhacking.net/hacks/10626/), already made the game start with one player, and was the starting point for the idea. This is a separate patch: its code was written from scratch, and it adds the partner behaviour needed to get past the two-player puzzles.

## Features: GBA, DS and this patch

✅ yes · 🟡 partly · ❌ no · ➖ not applicable

### Solo play

| Feature | GBA original | DS Anniversary Edition | This patch | Notes |
|---|:---:|:---:|:---:|---|
| Play alone | ❌ | ✅ | ✅ | |
| Switch between the two Links | ❌ | ✅ | ✅ | L |
| Partner follows you | ❌ | ✅ | ✅ | |
| Whistle to call the partner back | ❌ | ✅ | ✅ | Hold L. The DS uses X |
| The waiting Link sits down | ❌ | ✅ | 🟡 | Uses a pose already in the GBA game, not the DS animation |
| "YOU" marker when you switch | ❌ | ✅ | ✅ | |
| Choose the partner's colour | ❌ | ✅ | ✅ | In the pause menu |
| Partner cannot be hurt while following | ❌ | ✅ | ✅ | |
| Shared health | ❌ | ✅ | ✅ | |
| Shared power, defence and speed boosts | ❌ | ✅ | ✅ | |
| Shared keys while walking together | ❌ | ✅ | ✅ | |
| Enemies go for the Link you control | ❌ | ✅ | ✅ | |
| Lift and throw the other Link | ✅ | ✅ | ✅ | Separate first, as on DS |

### Puzzles that need two players

| Feature | GBA original | DS Anniversary Edition | This patch | Notes |
|---|:---:|:---:|:---:|---|
| Partner helps with big blocks and rocks | ❌ | ✅ | ✅ | |
| Partner pulls the other side of a Hikkun | ❌ | ✅ | ✅ | |
| Partner slashes a thrown Nokkun | ❌ | ✅ | ✅ | |
| Partner boards and pumps the rail cart | ❌ | ✅ | ✅ | |
| Double damage on breakable barriers, together | ❌ | ✅ | 🟡 | Only blows that land in step count double |
| Coloured floors match the Link you control | ❌ | ✅ | ✅ | |
| Boss parts and effects match the Link you control | ❌ | ✅ | ✅ | |
| Room layouts unsuited to solo play are left out | ❌ | ✅ | ❌ | One layout and one map section can still appear. Which ones is only recorded in the DS game's data |
| Solo versions of some character dialogue | ❌ | ✅ | ❌ | That text isn't in the GBA game |

"❌" in the GBA column means the original leaves it to a second human player.

### Display, multiplayer and content

| Feature | GBA original | DS Anniversary Edition | This patch | Notes |
|---|:---:|:---:|:---:|---|
| Both Links' items on screen | ❌ | ✅ | ✅ | Only the active item has a coloured ring |
| Map and radar on a second screen | ➖ | ✅ | ➖ | Hold or tap Select instead |
| Wider picture | ❌ | ✅ | ❌ | |
| Multiplayer | ✅ cable | ✅ wireless | ❌ | The patch takes over the link cable. Keep an unpatched copy for multiplayer |
| Medals of Courage | ✅ | 🟡 | ✅ | On DS, multiplayer only. Kept here because *A Link to the Past* uses them |
| Works with the *A Link to the Past* save | ✅ | ➖ | ✅ | That half of the cartridge is untouched |
| Realm of Memories stages | ❌ | ✅ | ❌ | Left out on purpose |
| Hero's Trial stages | ❌ | ✅ | ❌ | Left out on purpose |
| DS sound, title screen and file menu changes | ❌ | ✅ | ❌ | Left out on purpose |

## Testing

Tested automatically in an emulator (mGBA), on both the Europe and USA versions:

- Ice, fire and Vaati boss fights won, through to the ending. The test scripts refilled health, so this shows the game can be finished, not how hard it is.
- Two-player blocks and rocks, rail carts, coloured floors, floor buttons, pausing, lifting and throwing.
- Hikkuns and Nokkuns, on the Europe version only.

Not tested: original hardware, the forest boss beyond the start of the fight, and a full normal playthrough from start to finish.

## Building from source

Requires Python 3 and `arm-none-eabi-gcc`.

```sh
cd src
python3 build.py EU  /path/to/clean_eu.gba  /path/to/patched_eu.gba
python3 build.py USA /path/to/clean_usa.gba /path/to/patched_usa.gba
```

| File | Contents |
|---|---|
| `src/solo.c` | The solo mode: partner behaviour, shared rules, display |
| `src/hooks.s` | Entry points from the original game into the new code |
| `src/region.h` | Addresses for the Europe and USA versions |
| `src/build.py` | Compiles the code and inserts it into a clean ROM |

---

Unofficial fan project, not affiliated with or endorsed by Nintendo or Anthropic. The Legend of Zelda is a trademark of Nintendo.
