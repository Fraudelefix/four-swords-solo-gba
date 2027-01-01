# Four Swords Solo (GBA)

Play the **Four Swords** half of *The Legend of Zelda: A Link to the Past & Four Swords* (Game Boy Advance) **alone**, with one console and no link cable.

You control two Links, with controls modelled on the single-player mode of *Four Swords Anniversary Edition* (Nintendo DSi). The stages, items and bosses are the ones from the GBA game: none of the DS version's extra content is added.

![Walking up to the other Link, carrying him, throwing him](docs/lift_the_other_link.png)

**No ROM is included here, and none will be provided.** You need your own copy of the game.

- **Download:** [Europe patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_EU.bps) · [USA patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_USA.bps) · [all releases](https://github.com/Fraudelefix/four-swords-solo-gba/releases)
- **How to install, controls, troubleshooting:** [INSTRUCTIONS.md](INSTRUCTIONS.md)

## Made with Claude

This patch was made with Claude. Humans chose what the patch should do and tried it in play. Claude wrote the code, the test scripts and this documentation, and ran the automated tests. Please report anything that looks wrong: see [Testing](#testing) for what was and wasn't checked.

## Based on these projects

The solo rules could only be reproduced because other people had already taken these games apart:

| Project | What it was used for |
|---|---|
| [0jasonn/fsae](https://github.com/0jasonn/fsae) | Decompilation of *Four Swords Anniversary Edition*. Main reference for how the DS solo mode behaves, and for the meaning of the game's data |
| [999sian/four-swords-anniversary-decomp](https://github.com/999sian/four-swords-anniversary-decomp) | Second decompilation of the same game, used as a cross-check |
| [camthesaxman/zeldaalttp](https://github.com/camthesaxman/zeldaalttp) | Disassembly of the GBA game (USA). Used to find the matching code on the GBA side |

## Features: GBA, DS and this patch

✅ yes · 🟡 partly · ❌ no · ➖ not applicable

### Solo play

<table>
<tr>
<th width="230" align="left">Feature&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
<th width="90" align="center">GBA original</th>
<th width="120" align="center">DS Anniversary Edition</th>
<th width="80" align="center">This patch</th>
<th width="310" align="left">Notes&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
</tr>
<tr>
<td width="230">Play alone</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Switch between the two Links</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310">L</td>
</tr>
<tr>
<td width="230">Partner follows you</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Whistle to call the partner back</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310">Hold L. The DS uses X</td>
</tr>
<tr>
<td width="230">The waiting Link sits down</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">🟡</td>
<td width="310">Looks very close to the DS. It uses a seated pose already in the GBA game, as the DS animation isn't in it</td>
</tr>
<tr>
<td width="230">"YOU" marker when you switch</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Choose the partner's colour</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310">In the pause menu</td>
</tr>
<tr>
<td width="230">Partner cannot be hurt while following</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Shared health</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Shared power, defence and speed boosts</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Shared keys while walking together</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Enemies go for the Link you control</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Lift and throw the other Link</td>
<td width="90" align="center">✅</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310">Separate first, as on DS</td>
</tr>
</table>

### Puzzles that need two players

<table>
<tr>
<th width="230" align="left">Feature&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
<th width="90" align="center">GBA original</th>
<th width="120" align="center">DS Anniversary Edition</th>
<th width="80" align="center">This patch</th>
<th width="310" align="left">Notes&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
</tr>
<tr>
<td width="230">Partner helps with big blocks and rocks</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Partner pulls the other side of a Hikkun</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Partner slashes a thrown Nokkun</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Partner boards and pumps the rail cart</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Double damage on breakable barriers, together</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">🟡</td>
<td width="310">Only blows that land in step count double</td>
</tr>
<tr>
<td width="230">Coloured floors match the Link you control</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Boss parts and effects match the Link you control</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Room layouts unsuited to solo play are left out</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310">One layout and one map section can still appear. Which ones is only recorded in the DS game's data</td>
</tr>
<tr>
<td width="230">Solo versions of some character dialogue</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310">That text isn't in the GBA game</td>
</tr>
</table>

"❌" in the GBA column means the original leaves it to a second human player.

### Display, multiplayer and content

<table>
<tr>
<th width="230" align="left">Feature&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
<th width="90" align="center">GBA original</th>
<th width="120" align="center">DS Anniversary Edition</th>
<th width="80" align="center">This patch</th>
<th width="310" align="left">Notes&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th>
</tr>
<tr>
<td width="230">Both Links' items on screen</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">✅</td>
<td width="310">Only the active item has a coloured ring</td>
</tr>
<tr>
<td width="230">Map and radar on a second screen</td>
<td width="90" align="center">➖</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">➖</td>
<td width="310">Hold or tap Select instead</td>
</tr>
<tr>
<td width="230">Wider picture</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310"></td>
</tr>
<tr>
<td width="230">Multiplayer</td>
<td width="90" align="center">✅ cable</td>
<td width="120" align="center">✅ wireless</td>
<td width="80" align="center">❌</td>
<td width="310">The patch takes over the link cable. Keep an unpatched copy for link cable multiplayer</td>
</tr>
<tr>
<td width="230">Medals of Courage</td>
<td width="90" align="center">✅</td>
<td width="120" align="center">🟡</td>
<td width="80" align="center">✅</td>
<td width="310">On DS, multiplayer only. Kept here because <em>A Link to the Past</em> uses them</td>
</tr>
<tr>
<td width="230">Works with the <em>A Link to the Past</em> save</td>
<td width="90" align="center">✅</td>
<td width="120" align="center">➖</td>
<td width="80" align="center">✅</td>
<td width="310">That half of the cartridge is untouched</td>
</tr>
<tr>
<td width="230">Realm of Memories stages</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310">Left out on purpose</td>
</tr>
<tr>
<td width="230">Hero's Trial stages</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310">Left out on purpose</td>
</tr>
<tr>
<td width="230">DS sound, title screen and file menu changes</td>
<td width="90" align="center">❌</td>
<td width="120" align="center">✅</td>
<td width="80" align="center">❌</td>
<td width="310">Left out on purpose</td>
</tr>
</table>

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
