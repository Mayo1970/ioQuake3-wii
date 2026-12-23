# ioQuake3-Wii

Play *Quake III Arena* on your Wii, against bots or online. This is a port of
[ioQuake3](https://github.com/ioquake/ioq3) that starts from the Homebrew
Channel. It also plays Open Arena, Team Arena and the Dreamcast version of
Quake III Arena, each as its own app.

It works with the Wiimote and Nunchuk, Classic Controller, GameCube controller,
Wii U GamePad, wired PlayStation and Switch Pro pads, and a USB keyboard and mouse.

## Install

You need:

- a Wii, a Wii Mini, or a Wii U in vWii mode, with the Homebrew Channel
- a FAT-formatted SD card or USB drive (a Wii Mini has no SD slot, so use USB)
- the game data, which is not included. If you don't own Quake III Arena, start
  with Open Arena: it's free.

On a Wii U, there is also a [native port](https://github.com/Mayo1970/ioQuake3-U).

**1. Choose an app** and download its zip from the
[latest release](https://github.com/Mayo1970/ioQuake3-wii/releases/latest).

| App | Download | Game data it needs in `quake3/` |
|---|---|---|
| **ioQuake3**: Quake III Arena | `ioQuake3-Wii.zip` | `baseq3/pak0.pk3` to `pak8.pk3`, from your copy of the game ([buy it on GOG](https://www.gog.com/en/game/quake_iii_arena)) |
| **Open Arena**: a free game like Quake III | `OpenArena-Wii.zip` | every `.pk3` in the `baseoa` folder of [Open Arena](https://openarena.ws/) 0.8.8 |
| **Team Arena**: the Quake III expansion | `ioQuake3-TeamArena.zip` | the `baseq3` files, and `missionpack/pak0.pk3` to `pak3.pk3` (included in the GOG version) |
| **Mod Selector**: Quake III with a mod menu at boot | `ioQuake3-ModSel.zip` | the `baseq3` files, and [a folder for each mod](#mods) |
| **CLASSIC**: the Dreamcast version, with split screen for up to four players | [build it](#build-from-source) | `dcq3`, [made from your US Dreamcast disc](INSTALLATION.md#classic-dreamcast-version) |

`ioQuake3-Classic.zip` in release 1.4 is an older, different app. It doesn't
play the Dreamcast version.

**2. Unzip it** and copy the folder that holds `boot.dol` into `apps/` at the top
level of the card or drive. Create `apps/` if it isn't there.

**3. Copy the game data.** Install or unpack the game on your computer and find the
folder with its `.pk3` files. Create `quake3/` at the top level of the card or drive.
Inside it, create the folder named in the table, such as `baseq3/`, and copy the
`.pk3` files into that folder. For ioQuake3, you now have:

```text
apps/
`-- ioQuake3-Wii/
    |-- boot.dol
    |-- ICON.PNG
    `-- meta.xml
quake3/
`-- baseq3/
    |-- pak0.pk3
    |-- ...
    `-- pak8.pk3
```

**4. Start the app** from the Homebrew Channel. It asks for a video mode. Press
Up on the D-pad for the default, or wait 10 seconds. The other two, 240p (NTSC)
and 264p (PAL), are for CRTs and retro scalers; many flat panels can't show them.

All the apps share `quake3/`, so you copy each game's data once.
[INSTALLATION.md](INSTALLATION.md) shows the layout for every app.

## If something goes wrong

- **"FATAL: could not mount SD."** The app found no `quake3` folder on the SD
  card or USB drive. Check that it's at the top level and that the card
  or drive is FAT-formatted.
- **The app ignores the data on your USB drive.** If the SD card has a `quake3`
  folder, the app reads only that one. Rename it, or take the card out.
- **The top of the picture is cut off.** Some TVs do this with the default video
  mode. If your TV can show it, choose 240p or 264p at the next start. Both have about
  half the lines.
- **The game misbehaves after an update or a change of settings.** Delete that
  app's [saved config](INSTALLATION.md#troubleshooting). The game makes a new one
  with the default settings.
- **"Memory is low. Using deferred model."** Browsing many player models before a
  match fills the memory. Loading a map frees it.
- **The game crashes when you change mods.** The in-game Mods menu can do this
  after you switch to a mod and back once or twice. Use Mod Selector instead.
- **The console crashes with an Xbox USB pad.** [They don't work](#usb-pads).
- **The game crashes at start after you turn off Dynamic Lights** (`r_dynamiclight 0`).
  Delete the [saved config](INSTALLATION.md#troubleshooting), and leave them on.

## Controls

These are the defaults in every app except CLASSIC. USB pads are shown with
PlayStation names. On a Switch Pro, Cross, Circle, Square and Triangle are A, B, X
and Y, and Share and Options are Minus and Plus.

| In game | Wiimote + Nunchuk | Classic / Classic Pro | GameCube | Wii U GamePad | USB pad |
|---|---|---|---|---|---|
| Move | Nunchuk stick | Left stick, D-pad | Left stick | Left stick | Left stick, D-pad |
| Strafe only | | | D-pad left/right | | |
| Look | Pointer | Right stick | C-stick | Right stick | Right stick |
| Fire | B | ZR | R | ZR | R2 |
| Zoom | Nunchuk Z | ZL | L | ZL | L2 |
| Jump | A | A | A | A | Cross |
| Crouch | Nunchuk C | B | B | B | Circle |
| Next weapon | D-pad right | X | X | Y, D-pad up/right | Square |
| Previous weapon | D-pad left | Y | Y | X, D-pad down/left | Triangle |
| Use item | | R | Z | R | R1 |
| Walk | 1 | L | | L | L1 |
| Scoreboard | Minus | Minus | D-pad up | Minus | Share |
| Menu | Plus | Plus | Start | Plus | Options |
| Exit to Homebrew Channel | HOME | HOME on the Wiimote | | HOME | |

| In menus | Wiimote + Nunchuk | Classic / Classic Pro | GameCube | Wii U GamePad | USB pad |
|---|---|---|---|---|---|
| Move the cursor | Pointer, Nunchuk stick | Left stick | Left stick, C-stick | Left stick | Left stick |
| Confirm | A | A | A | A | Cross |
| Back | B, Plus | B | B | B, Plus | Circle, Options |
| Click | 1, Nunchuk Z | ZR | X, R | ZR | R1 |
| Arrow keys | D-pad | D-pad | D-pad | D-pad | D-pad |
| Console | | | Y | | |

With a GameCube controller or a USB pad, quit from the menu, or press Reset on the
Wii.

**Which controller is used:** the first of these that is connected: USB pad, Wii U
GamePad, Classic Controller, Wiimote, GameCube controller. To play with a GameCube
controller, turn the Wiimote off.

**Keyboard and mouse:** connect them before you start the app. They work alongside
any controller. `` ` `` or F1 opens the console.

**Aim assist** is on by default. To turn it on or off during a game, press L and R
together on a GameCube controller, or ZL and ZR on a Classic Controller. It never acts
on the Wiimote pointer, while a USB mouse is connected, or on servers that don't allow
it.

### Change the buttons

1. In **Setup → Controls**, activate the action you want to change.
2. Hold the modifier and press the new button. The modifier is **Minus** on a
   Wiimote, Classic Controller or GamePad, **Z** on a GameCube controller, and
   **Share** (or Back) on a USB pad.
3. To assign the modifier itself, tap it alone.

Each type of controller keeps its own buttons between starts.

### USB pads

These wired pads work: PS3 (Sixaxis, DualShock 3), PS4 (DualShock 4 v1 and v2), PS5
(DualSense) and Switch Pro. You can plug one in or remove it during a game.

**Don't use an Xbox 360, Xbox One or Xbox Series pad.** It crashes the console as
soon as it sends data. The crash is inside the Wii's USB code (libogc or IOS).

## Mods

Put each mod in its own folder beside `baseq3`, such as
`quake3/excessive/pak0.pk3`. Start **Mod Selector** and choose the mod with the
D-pad and A, or choose "baseq3 only" for the normal game. The menu lists every folder
with a `.pk3` file, except `baseq3`, `baseoa`, `missionpack` and
`dcq3`.

## Build from source

You don't need this to play, except for CLASSIC. The steps are for Windows.

1. Install [devkitPro](https://github.com/devkitPro/installer/releases/latest) with
   `devkitPPC` and the Wii libraries (`wii-dev`).
2. Open the **devkitPro MSYS2** shell from the Start menu. Git Bash doesn't set the
   paths that the build needs.
3. Download or clone this repository. In its top folder, run these commands. `make dol`
   builds ioQuake3; the table below has the commands for the other apps.

   ```bash
   pacman -S ppc-zlib ppc-libjpeg-turbo
   make dol
   ```

4. Copy the new `boot.dol` over the one in the app's folder on your card or
   drive. For an app you didn't download, [make the folder and its `meta.xml`](INSTALLATION.md#common-layout).

| App | Release build | Debug build | Output |
|---|---|---|---|
| ioQuake3 | `make dol` | `make debug` | `build/boot.dol` |
| Open Arena | `make oa` | `make oa-debug` | `build_oa/boot.dol` |
| Team Arena | `make ta` | `make ta-debug` | `build_ta/boot.dol` |
| CLASSIC | `make classic` | `make classic-debug` | `build_classic/boot.dol` |
| Mod Selector | `make modsel` | `make modsel-debug` | `build_modsel/boot.dol` |

`make all-flavors` makes every release build except Mod Selector. `make clean`
removes all build output.

Debug builds write `boot.txt`, `diag.txt` and `crash.txt` to `quake3/`. If the app
stops during boot, the failure comes after the last line of `boot.txt`.

These flags go on the command, as in `make WII_MAXFPS=30 dol`. CLASSIC doesn't use
them.

| Flag | Effect |
|---|---|
| `WII_MAXFPS=30` | Caps the game at 30 fps instead of 60. Menus and loading stay at 60. A saved config overrides it, so delete the old one. |
| `WII_FSGAME=modname` | Always starts that mod. |
| `WII_VM_NATIVE=0` | Runs mods, and all game code in Mod Selector, in the interpreter instead of the JIT compiler. Large maps can run out of memory. Open Arena and Team Arena mods always run this way. |
| `WII_OPENGX=1` | Uses the older OpenGX renderer instead of native GX. Run `make clean` before you switch either way. |
| `WII_GX_PROFILE=1` | Writes graphics counters to `diag.txt`. Needs a debug build. |

[AGENTS.MD](AGENTS.MD) covers the code layout, memory, renderer and open issues.

## Credits

- **[ioQuake3](https://github.com/ioquake/ioq3)** — the upstream engine this port is based on.
- **[OpenArena gamecode](https://github.com/OpenArena/gamecode)** — the 0.8.8 game code linked into the Open Arena build.
- **[devkitPro](https://devkitpro.org/)** — the devkitPPC toolchain and libogc runtime library this port builds and runs against.
- **[OpenGX](https://github.com/devkitPro/opengx)** — the GL-to-GX translation layer used by the `WII_OPENGX=1` fallback renderer (a patched, prebuilt copy is in `libs/opengx/`).
- **[libwiidrc](https://github.com/FIX94/libwiidrc)** — Wii U GamePad (DRC) input support on vWii (`libs/wiidrc/`).
- **[Lilium Arena Classic](https://github.com/clover-moe/lilium-arena-classic)** (clover-moe / clover-leaf) — reverse-engineered Quake III Arena protocol-43 / Dreamcast compatibility reference used while building the CLASSIC build's crossplay layer.

## AI disclosure

Parts of this port were developed with the assistance of **Claude** (Anthropic). AI was used for code generation, debugging, porting guidance, and documentation. All AI-generated code was reviewed and tested on hardware before inclusion.

## License

ioQuake3 is GPLv2. This port layer is also GPLv2. See [LICENSE.txt](LICENSE.txt).
