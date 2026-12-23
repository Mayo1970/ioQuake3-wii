#!/usr/bin/env python3
"""Copy the QUAKE3/BASEQ3 files of your own US Dreamcast disc into an ioquake3 game folder.
Usage: dc_extract.py path/to/disc.gdi path/to/ioquake3/dcq3"""
import io
import re
import shlex
import sys
import wave
import zipfile
from pathlib import Path

DATA_TRACKS = (3, 20)
MUSIC_TRACKS = range(4, 20)
PREFIX = 'QUAKE3/BASEQ3/'
MOVIES = 'QUAKE3/INTRO/'
# The title tube; the ui makes the texture coordinates of textures/sfx2/p_tube_1 itself.
TUBE = b'''
dc_tube
{
cull none
{
map textures/sfx2/bluegoal2.tga
blendfunc gl_one gl_one
}
}
'''
CONFIG = '''unbindall
bind w "+forward"
bind s "+back"
bind a "+moveleft"
bind d "+moveright"
bind SPACE "+moveup"
bind c "+movedown"
bind SHIFT "+speed"
bind MOUSE1 "+attack"
bind MOUSE2 "+zoom"
bind MWHEELDOWN "weapnext"
bind MWHEELUP "weapprev"
bind 1 "weapon 1"
bind 2 "weapon 2"
bind 3 "weapon 3"
bind 4 "weapon 4"
bind 5 "weapon 5"
bind 6 "weapon 6"
bind 7 "weapon 7"
bind 8 "weapon 8"
bind 9 "weapon 9"
bind ENTER "+button2"
bind TAB "+scores"
bind t "messagemode"
bind y "messagemode2"
bind F11 "screenshot"
bind ` "toggleconsole"
seta cl_yawspeed 140
'''


def read_tracks(gdi):
    tracks = {}
    for line in gdi.read_text(encoding='utf-8-sig').splitlines()[1:]:
        fields = shlex.split(line)
        if fields and int(fields[0]) in DATA_TRACKS:
            tracks[int(fields[1])] = (gdi.parent / fields[4], int(fields[3]))
    if len(tracks) != len(DATA_TRACKS):
        raise SystemExit(f'{gdi} does not have data tracks {DATA_TRACKS}')
    return tracks


def extent(tracks, lba, length):
    # ISO extents are absolute, and the audio tracks sit between the two data tracks.
    start = max(s for s in tracks if s <= lba)
    path, size = tracks[start]
    count = (length + 2047) // 2048
    with path.open('rb') as f:
        f.seek((lba - start) * size)
        data = f.read(count * size)
    if len(data) != count * size:
        raise SystemExit(f'{path} is truncated at LBA {lba}')
    if size == 2352:
        data = b''.join(data[i + 16:i + 2064] for i in range(0, len(data), size))
    return data[:length]


def walk(tracks):
    root = extent(tracks, 45016, 2048)
    if root[:6] != b'\x01CD001':
        raise SystemExit('No ISO volume in the high-density area')
    pending = [('', root[156:190])]
    while pending:
        prefix, row = pending.pop()
        lba, size = (int.from_bytes(row[i:i + 4], 'little') for i in (2, 10))
        data, pos = extent(tracks, lba, size), 0
        while pos < len(data):
            if not data[pos]:
                pos += 2048 - pos % 2048
                continue
            row = data[pos:pos + data[pos]]
            pos += len(row)
            raw = row[33:33 + row[32]]
            if raw in (b'\0', b'\1'):
                continue
            name = prefix + raw.split(b';')[0].decode('ascii')
            if row[25] & 2:
                pending.append((name + '/', row))
            else:
                yield name, *(int.from_bytes(row[i:i + 4], 'little') for i in (2, 10))


def write_shaders(path, data):
    # ioquake3 only loads *.shader files from scripts/.
    with zipfile.ZipFile(io.BytesIO(data)) as src, zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED) as dst:
        for item in src.infolist():
            name, body = item.filename, src.read(item)
            if name.lower() == 'scripts/shaders.txt':
                # ioquake3 rejects a shader with this keyword; its 2D drawing skips the depth test anyway.
                name, body = 'scripts/shaders.shader', re.sub(rb'(?im)^[ \t]*nodepthtest[ \t]*\r?$', b'', body) + TUBE
            dst.writestr(name, body)
            if name.lower() == 'ui/font3.pvr':
                # The engine console font; the disc only has it under the menu name.
                dst.writestr('gfx/2d/bigchars.pvr', body)


def write_music(gdi, out):
    for line in gdi.read_text(encoding='utf-8-sig').splitlines()[1:]:
        fields = shlex.split(line)
        if not fields or int(fields[0]) not in MUSIC_TRACKS:
            continue
        path = out / 'music' / f'track{int(fields[0]) - 3:02d}.wav'
        path.parent.mkdir(exist_ok=True)
        with wave.open(str(path), 'wb') as w:
            w.setparams((2, 2, 44100, 0, 'NONE', ''))
            w.writeframes((gdi.parent / fields[4]).read_bytes())


def fill_lods(out):
    # The disc keeps some models only as name_1.md3 or name_2.md3; ioquake3 crashes on the empty levels.
    models = {}
    for pak in sorted(out.glob('*.pk3')):
        with zipfile.ZipFile(pak) as z:
            for name in z.namelist():
                m = re.fullmatch(r'(.+?)(?:_([12]))?\.md3', name.lower())
                if m:
                    models.setdefault(m[1], {})[int(m[2] or 0)] = (pak, name)
    count = 0
    with zipfile.ZipFile(out / 'models_lod_fill.pk3', 'w', zipfile.ZIP_DEFLATED) as dst:
        for base, lods in sorted(models.items()):
            for lod in range(max(lods)):
                if lod in lods:
                    continue
                pak, name = lods[min(lods, key=lambda n: (abs(n - lod), n))]
                with zipfile.ZipFile(pak) as src:
                    dst.writestr(f'{base}_{lod}.md3' if lod else f'{base}.md3', src.read(name))
                count += 1
    return count


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    tracks, out = read_tracks(Path(sys.argv[1])), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    (out / 'models_lod_fill.pk3').unlink(missing_ok=True)
    (out / 'default.cfg').write_text(CONFIG, newline='\n')
    write_music(Path(sys.argv[1]), out)
    count, bots = 0, False
    for name, lba, size in walk(tracks):
        if name.startswith(MOVIES) and name.endswith('.SFD'):
            path = out / 'video' / name[len(MOVIES):].lower()
            path.parent.mkdir(exist_ok=True)
            path.write_bytes(extent(tracks, lba, size))
            count += 1
            continue
        if not name.startswith(PREFIX):
            continue
        rel, data = name[len(PREFIX):].lower(), extent(tracks, lba, size)
        if rel.endswith('.zip'):
            # Three HUD icons also exist in the level archives. The HUD copy must win.
            pak = rel[:-4].replace('/', '_') + '.pk3'
            path = out / ('z_' + pak if rel == 'cgame/gfx_main.zip' else pak)
            if rel.endswith('/aas.zip') and not bots:
                with zipfile.ZipFile(io.BytesIO(data)) as z:
                    (out / 'botfiles.pk3').write_bytes(z.read('botfiles/botfiles.zip'))
                bots = True
        else:
            path = out / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        if rel == 'system/system.zip':
            write_shaders(path, data)
        else:
            path.write_bytes(data)
        count += 1
    print(f'{count} disc files written to {out}, {fill_lods(out)} model levels filled')


if __name__ == '__main__':
    main()
