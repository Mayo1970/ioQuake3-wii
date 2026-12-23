# Installation

[README.md](README.md#install) has the install steps and says where to get the game
data. This page has the folder layout for every app, the folder to make for an app you
built, the steps for CLASSIC, and the saved config to delete when an app misbehaves.

## Common layout

Find your app's name on the right. You need only the folders marked with it.
`apps/` and `quake3/` go at the top level of your SD card or USB drive.

```text
apps/
|-- ioQuake3-Wii/          ioQuake3
|-- OpenArena-Wii/         Open Arena
|-- ioQuake3-TeamArena/    Team Arena
|-- ioQuake3-ModSel/       Mod Selector
`-- ioquake3-classic/      CLASSIC (you build this one)
quake3/
|-- baseq3/                ioQuake3, Team Arena, Mod Selector
|   |-- pak0.pk3
|   |-- ...
|   `-- pak8.pk3
|-- baseoa/                Open Arena
|   `-- *.pk3              every .pk3 from Open Arena 0.8.8's baseoa folder
|-- missionpack/           Team Arena
|   |-- pak0.pk3
|   |-- ...
|   `-- pak3.pk3
|-- dcq3/                  CLASSIC (made from your Dreamcast disc)
`-- <modname>/             Mod Selector (one folder for each mod)
    `-- *.pk3
```

Each folder in `apps/` holds the app's `boot.dol` and `meta.xml`. The release zips
add an `ICON.PNG`. You can rename the folders in `apps/`, but `quake3`, `baseq3`,
`baseoa`, `missionpack` and `dcq3` must keep these names.

Keep all the game data on one device. If the SD card has a `quake3` folder, the
apps read only that one. Otherwise they read the USB drive. A Wii Mini has no SD
slot, so use USB.

If you have both CLASSIC and Mod Selector, the mod menu in release 1.4 also lists
`dcq3`. Don't choose it: it isn't a mod.

### An app you built

Make a folder for the app in `apps/`, with the name shown above or your own. Copy
the new `boot.dol` into it ([where each build puts it](README.md#build-from-source)).
Beside it, save this text as `meta.xml`, which tells the Homebrew Channel what to show
in its menu:

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<app version="1">
  <name>Quake III Arena</name>
  <coder>Mayo</coder>
  <version>1.4</version>
  <short_description>ioQ3-Wii</short_description>
  <long_description>ioQuake3 port for the Nintendo Wii</long_description>
</app>
```

This one is from release 1.4. Change the name, version and descriptions to suit
your app.

## CLASSIC (Dreamcast version)

CLASSIC has the Dreamcast version's menus, music and movies. It doesn't use the PC
`.pk3` files. `ioQuake3-Classic.zip` in release 1.4 is an older, different app, so
for now you must build CLASSIC yourself.

You need:

- a GDI image of your own US Dreamcast disc of Quake III Arena: the `.gdi` file and
  all its track files, in one folder, with their names unchanged
- Python 3.10 or later
- a copy of this repository, and the tools in
  [Build from source](README.md#build-from-source)

1. In the devkitPro MSYS2 shell, run `make classic` in the top folder of the
   repository. Put `build_classic/boot.dol` in `apps/ioquake3-classic/` and
   [add a `meta.xml`](#an-app-you-built). This replaces the older `ioQuake3-Classic`
   app if you have it, because a FAT card treats the two names as the same folder. To
   keep both, use another name.
2. Make the game data. Run this command in the top folder of the repository. Replace
   `path/to/disc.gdi` with the path to your `.gdi` file, and `E:` with the letter of
   your SD card or USB drive. Put quotes around a path that has spaces.

   ```bash
   python dreamcast/code/dc/tools/dc_extract.py path/to/disc.gdi E:/quake3/dcq3
   ```

   The script creates `dcq3` and fills it. When it finishes, it prints how many
   disc files it wrote. If that is 0, the disc is not the right one.

3. Start the app from the Homebrew Channel.

If the script stops with an error, it usually can't read the image. Check that it is a
complete GDI image of the US disc, and that no track file is missing or cut short.

The older `ioQuake3-Classic` app leaves `quake3/baseq3/zpack-classic.pk3` on the
card or drive. Only that app uses the file, so you can delete it when you stop
using the app.

## Troubleshooting

If an app misbehaves after an update, a rebuild or a change of settings, delete its
saved config from the card or drive. The app makes a new one with the default
settings the next time it runs.

| App | Saved config |
|---|---|
| ioQuake3, and Mod Selector with "baseq3 only" | `quake3/baseq3/q3config.cfg` |
| Open Arena | `quake3/baseoa/oaconfig.cfg` |
| Team Arena | `quake3/missionpack/q3config.cfg`, and the `baseq3` one |
| Mod Selector with a mod | `quake3/<modname>/q3config.cfg`, and the `baseq3` one |
| CLASSIC | `quake3/dcq3/q3config.cfg` |

Team Arena and mods read the `baseq3` config when they have none of their own.

Some saved settings, such as the frame rate cap and the sound memory size, override
the defaults of a new version or build.
