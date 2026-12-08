#!/usr/bin/env python3
"""Contact sheet of every creature sprite, one evolution line per row, grouped by type.

Usage: python3 tools/sprite_sheet.py [out.png] [--scale N] [--only key,key,...]

Renders straight from tools/art_creatures.py (no need to rebuild the assets first) and writes a
PNG with no dependencies beyond the standard library. Rows follow the printed legend. Each sprite
is drawn at its in-game battle size (the 32x32 art doubled) and, to its right, at the half size
the party and VS screens use. Check both: a design that only reads at the big size fails.
"""

import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from art_creatures import render, palette_for   # noqa: E402
from roster import ROSTER                        # noqa: E402
import gen_assets                                # noqa: E402

TYPE_ORDER = ['grass', 'fire', 'water', 'lightning', 'psychic', 'fighting', 'darkness', 'metal', 'fairy',
              'dragon', 'colorless']
BG = (52, 54, 66)
GAP = 6


def lines_of_roster(only=None):
    by = {r['key']: r for r in ROSTER}
    parent = {e: r['key'] for r in ROSTER for e in r['evo']}
    lines = []
    for r in ROSTER:
        if r['key'] in parent:
            continue
        line = [r['key']]
        while by[line[-1]]['evo']:
            line.append(by[line[-1]]['evo'][0])
        if only and not any(k in only for k in line):
            continue
        lines.append(line)
    lines.sort(key=lambda l: TYPE_ORDER.index(by[l[0]]['type']))
    return lines, by


def sprite_pixels(spec):
    frame = render(spec)[0]
    pal = palette_for(spec, gen_assets.TYPE_COLORS[spec['type']])
    return [[(pal[r] if r != 'shadow' else (24, 28, 40)) if r else None for r in row] for row in frame]


def write_png(path, w, h, rows):
    raw = b''.join(b'\x00' + bytes(c for px in row for c in px) for row in rows)

    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data) & 0xffffffff)

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n')
        f.write(chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)))
        f.write(chunk(b'IDAT', zlib.compress(raw, 9)))
        f.write(chunk(b'IEND', b''))


def main():
    args = sys.argv[1:]
    out = 'logs/sprite_sheet.png'
    scale = 2
    only = None
    if '--scale' in args:
        scale = int(args[args.index('--scale') + 1])
    if '--only' in args:
        only = set(args[args.index('--only') + 1].split(','))
    pos = [a for i, a in enumerate(args) if not a.startswith('--') and (i == 0 or not args[i - 1].startswith('--'))]
    if pos:
        out = pos[0]

    lines, by = lines_of_roster(only)
    big = 32 * 2          # battle size
    small = 32            # party / VS size
    cell = big + small + GAP * 3
    width = max(len(l) for l in lines) * cell + GAP
    height = len(lines) * (big + GAP) + GAP
    canvas = [[BG] * width for _ in range(height)]

    for i, line in enumerate(lines):
        y0 = GAP + i * (big + GAP)
        print(f"row {i + 1:2d}  {by[line[0]]['type']:10s} " + ' > '.join(by[k]['name'] for k in line))
        for j, key in enumerate(line):
            px = sprite_pixels(by[key])
            x0 = GAP + j * cell
            for y in range(32):
                for x in range(32):
                    c = px[y][x]
                    if c is None:
                        continue
                    for dy in range(2):
                        for dx in range(2):
                            canvas[y0 + y * 2 + dy][x0 + x * 2 + dx] = c
            # half size: the party and VS screens show every other pixel of the doubled art
            xs = x0 + big + GAP
            ys = y0 + small
            for y in range(32):
                for x in range(32):
                    c = px[y][x]
                    if c is not None:
                        canvas[ys + y][xs + x] = c

    if scale > 1:
        canvas = [[c for c in row for _ in range(scale)] for row in canvas for _ in range(scale)]
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    write_png(out, len(canvas[0]), len(canvas), canvas)
    print('wrote', out)


if __name__ == '__main__':
    main()
