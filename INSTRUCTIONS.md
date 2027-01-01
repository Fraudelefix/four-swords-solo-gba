# Instructions

## 1. Check that your ROM is supported

You need a clean, unpatched dump of your own cartridge.

| Version | Game code | CRC32 | SHA-1 |
|---|---|---|---|
| Europe | AZLP | `5A164321` | `3bb7f97ada7d60d8d334b271084effd1db853b32` |
| USA | AZLE | `8E91CD13` | `a272055abbbf6c26b0cd54c87395d01699589161` |

The Japanese version is not supported.

## 2. Download the patch

- Europe: [four_swords_solo_EU.bps](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_EU.bps)
- USA: [four_swords_solo_USA.bps](https://github.com/Fraudelefix/four-swords-solo-gba/raw/main/patches/four_swords_solo_USA.bps)

The `.ips` versions are in the [patches folder](patches), and dated versions are on the [releases page](https://github.com/Fraudelefix/four-swords-solo-gba/releases).

Prefer the **`.bps`** file. It refuses to apply to the wrong ROM. The **`.ips`** file doesn't check anything, and gives you a broken game if the ROM is wrong.

## 3. Apply it

**On a phone, or without installing anything**

1. Open [Rom Patcher JS](https://www.marcrobledo.com/RomPatcher.js/) in your browser.
2. Select your clean ROM, then the `.bps` file.
3. Apply the patch and save the new ROM.

**On Windows**

- `.bps`: use Floating IPS (Flips).
- `.ips`: use Lunar IPS or Flips.

Keep your clean ROM. To update, apply the new patch to the **clean** ROM again, never to one that is already patched.

CRC32 of a correctly patched ROM: Europe `B3F193BB`, USA `7879DBE0`.

## 4. Play

Choose **Four Swords** on the game selection screen and start as you would for multiplayer. The game believes a second console is connected, and you control both Links.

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
| Real link cable multiplayer doesn't work | Expected. Use an unpatched copy for that |
| You are stuck in a room | Whistle to bring the partner back. If it still blocks you, open an issue with your version (Europe or USA), the stage and a screenshot |
