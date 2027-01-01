# Four Swords Solo (GBA)

Play the **Four Swords** half of *The Legend of Zelda: A Link to the Past & Four Swords* (Game Boy Advance) **alone**, with one console and no link cable. Link cable multiplayer still works: you choose between the two in the game menu.

You control two Links, with controls modelled on the single-player mode of *Four Swords Anniversary Edition* (Nintendo DSi). The stages, items and bosses are the ones from the GBA game: none of the DS version's extra content is added.

<table>
<tr>
<td align="center" valign="top" width="33%"><img src="docs/menu_alttp.png" alt="Game menu showing A Link to the Past"><br><b>A Link to the Past:</b> unchanged</td>
<td align="center" valign="top" width="33%"><img src="docs/menu_solo.png" alt="Game menu showing Four Swords with the label SOLO"><br><b>Four Swords:</b> solo</td>
<td align="center" valign="top" width="33%"><img src="docs/menu_cable.png" alt="Game menu showing Four Swords with the label LINK CABLE"><br><b>Four Swords:</b> multiplayer</td>
</tr>
<tr>
<td align="center" valign="top" width="33%"><img src="docs/forest.png" alt="Green Link carrying the red Link in the forest"><br><b>Forest:</b> carry and throw your partner</td>
<td align="center" valign="top" width="33%"><img src="docs/fire.png" alt="Both Links riding a rail cart over lava"><br><b>Fire:</b> ride the rail cart together</td>
<td align="center" valign="top" width="33%"><img src="docs/ice.png" alt="Red Link on a red path while the green Link sits and waits"><br><b>Ice:</b> each Link sees his own path</td>
</tr>
</table>

**No ROM is included here, and none will be provided.** You need your own copy of the game.

- **Download:** [Europe patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_EU.bps) · [USA patch](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_USA.bps)
- **Jump to:** [Features compared](#features-gba-ds-and-this-patch) · [Instructions](#instructions) · [Controls](#controls) · [Tips](#tips) · [Problems](#problems)

## Made with Claude

This patch was made with Claude. Humans chose what the patch should do and tried it in play. Claude wrote the code, the test scripts and this documentation, and ran the automated tests. Please report anything that looks wrong.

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
<td width="80" align="center">✅ cable</td>
<td width="310">Choose LINK CABLE in the game menu. Works with other patched or original cartridges of the same region</td>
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

## Building from source

Requires Python 3 and `arm-none-eabi-gcc`.

```sh
cd src
python3 build.py EU  /path/to/clean_eu.gba  /path/to/patched_eu.gba
python3 build.py USA /path/to/clean_usa.gba /path/to/patched_usa.gba
```

| File | Contents |
|---|---|
| `src/solo.c` | The solo mode: partner behaviour, shared rules, display, game menu |
| `src/hooks.s` | Entry points from the original game into the new code |
| `src/region.h` | Addresses for the Europe and USA versions |
| `src/build.py` | Compiles the code and inserts it into a clean ROM |

## Instructions

### 1. Check that your ROM is supported

You need a clean, unpatched dump of your own cartridge.

| Version | Game code | CRC32 | SHA-1 |
|---|---|---|---|
| Europe | AZLP | `5A164321` | `3bb7f97ada7d60d8d334b271084effd1db853b32` |
| USA | AZLE | `8E91CD13` | `a272055abbbf6c26b0cd54c87395d01699589161` |

The Japanese version is not supported.

The Europe version is currently being tested in real gameplay. The USA version has not been yet.

### 2. Download the patch

- Europe: [four_swords_solo_EU.bps](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_EU.bps)
- USA: [four_swords_solo_USA.bps](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_USA.bps)

### 3. Apply the patch

Always apply the patch to a clean ROM, even when updating a patch.

**On a web browser**

1. Open [Rom Patcher JS](https://www.marcrobledo.com/RomPatcher.js/) in your browser.
2. Select your clean ROM, then the `.bps` file.
3. Apply the patch and save the new ROM.

**On Windows**

1. Download [Floating IPS (Flips)](https://github.com/Alcaro/Flips).
2. Open Floating IPS (Flips).
3. Choose **Apply Patch**.
4. Select the `.bps` file, then your clean ROM.
5. Save the new ROM.

### 4. Play

On the **Choose a game** screen, press any direction to go through the three choices:

- **A Link to the Past**
- **Four Swords, SOLO:** you control both Links. No cable needed.
- **Four Swords, LINK CABLE:** the original multiplayer. Each player needs a console and a cartridge. Patched and original cartridges can play together, but a Europe and a USA cartridge can't link, which is also true of the original game.

Multiplayer has been tested with two players in an emulator, not yet on real consoles, nor with three or four players.

## Controls

| Button | Action |
|---|---|
| L (tap) | First press: separate the two Links. Next presses: switch between them |
| L (hold) | Whistle: the other Link comes back and follows you |
| Select (tap) | Show where the other Link is |
| Select (hold) | Map |
| R | Grab, push, pull, lift, throw |
| A | Use your item |
| B | Sword |
| Start, then L or R | Change the partner's colour: red, blue or purple |

## Tips

- **Puzzles for two:** stay together and act as usual. Your partner takes the other side of blocks, heavy rocks, Hikkuns and rail carts.
- **Floor buttons:** separate, stand on one, then switch. The Link who waits keeps the button pressed.
- **Gaps:** separate, walk up to the sitting Link, press R to lift him and R again to throw him across.
- **Rail carts:** push against the cart to get on, then press A to pump. Don't hold a direction once seated, or you get thrown off.
- **Coloured floors:** you only see the path of the Link you control. Switch to see the other one.

## Problems

| Problem | What to do |
|---|---|
| The patcher says the checksum is wrong | Your ROM isn't a clean Europe or USA copy, or it is already patched |
| The game asks you to connect other systems | You chose LINK CABLE. Turn the console off and on, then choose SOLO |
| Two consoles don't link | All players must choose LINK CABLE, and all cartridges must be from the same region |
| You are stuck in a room | Whistle to bring the partner back. If it still blocks you, open an issue with your version (Europe or USA), the stage and a screenshot |

---

Unofficial fan project, not affiliated with or endorsed by Nintendo or Anthropic. The Legend of Zelda is a trademark of Nintendo.
