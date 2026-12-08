#!/usr/bin/env python3
"""Generates all game graphics (BMP + JSON for Butano) and generated C++ headers.

Usage: python3 tools/gen_assets.py   (run from the project root)
"""
import json
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.dirname(HERE)
GFX = os.path.join(ROOT, 'graphics')
INC = os.path.join(ROOT, 'include')

from art_blocks import TYPES, TYPE_COLORS, block_roles, block_colors, lerp  # noqa: E402
from art_creatures import render, palette_for  # noqa: E402
from roster import ROSTER, LORE  # noqa: E402
from art_trainers import TRAINERS, render_trainer, trainer_palette  # noqa: E402


# ------------------------------------------------------------------ BMP writer

def write_bmp(path, w, h, pixels, palette):
    """pixels: list of rows of palette indices. palette: list of RGB (16 or 256 entries)."""
    ncol = 16 if len(palette) <= 16 else 256
    bpp = 4 if ncol == 16 else 8
    pal = list(palette) + [(0, 0, 0)] * (ncol - len(palette))
    row_bytes = ((w * bpp + 31) // 32) * 4
    data = bytearray()
    for y in range(h - 1, -1, -1):
        row = pixels[y]
        rb = bytearray()
        if bpp == 4:
            for x in range(0, w, 2):
                a = row[x] & 15
                b = (row[x + 1] & 15) if x + 1 < w else 0
                rb.append((a << 4) | b)
        else:
            rb.extend(bytes(v & 255 for v in row))
        rb.extend(b'\0' * (row_bytes - len(rb)))
        data.extend(rb)
    pal_bytes = b''.join(struct.pack('<BBBB', c[2], c[1], c[0], 0) for c in pal)
    off = 14 + 40 + len(pal_bytes)
    hdr = struct.pack('<2sIHHI', b'BM', off + len(data), 0, 0, off)
    dib = struct.pack('<IiiHHIIiiII', 40, w, h, 1, bpp, 0, len(data), 2835, 2835, ncol, ncol)
    with open(path, 'wb') as f:
        f.write(hdr + dib + pal_bytes + data)


def write_json(path, obj):
    with open(path, 'w') as f:
        json.dump(obj, f, indent=4)


def gba(c):
    # snap to 15-bit so previews match
    return tuple((v >> 3) << 3 for v in c)


TRANSPARENT = (255, 0, 255)

# ------------------------------------------------------------------ blocks BG

GARBAGE_COLORS = {'rim': (0x3a, 0x2c, 0x4a), 'fill': (0x8c, 0x7c, 0xa4), 'light': (0xc0, 0xb4, 0xd4),
                  'shade': (0x64, 0x54, 0x7c), 'glyph': (0, 0, 0)}

# palette bank layout (16 colours): 0 transparent, 1 black, 2..5 slot A (rim,fill,light,shade),
# 6..9 slot B, 10 white, 11/12 slot A/B "dark" (bevel of the inverted, resisted blocks).
ROLE_INDEX_A = {'rim': 2, 'fill': 3, 'light': 4, 'shade': 5, 'glyph': 1, 'dark': 11}
ROLE_INDEX_B = {'rim': 6, 'fill': 7, 'light': 8, 'shade': 9, 'glyph': 1, 'dark': 12}
FLASH_ROLE = {'rim': 'fill', 'fill': 'light', 'light': 'white', 'shade': 'fill', 'glyph': 'white'}
# resisted blocks swap the scheme: the type's colour on black instead of black on the colour
INVERT_ROLE = {'rim': 'fill', 'fill': 'black', 'light': 'dark', 'shade': 'dark', 'glyph': 'fill'}
BANKS = 6
DIM_BANK0 = 6
BLOCK_VARIANTS = 3   # normal, flash (clearing), resisted (inverted)


def dark_color(c):
    return lerp(c['rim'], (0, 0, 0), 0.55)


def bank_colors(bank, dim=False):
    a = TYPES[bank * 2]
    b = TYPES[bank * 2 + 1] if bank * 2 + 1 < len(TYPES) else None
    ca = block_colors(a)
    cb = block_colors(b) if b else GARBAGE_COLORS
    cols = [TRANSPARENT, (0, 0, 0)] + [ca[r] for r in ('rim', 'fill', 'light', 'shade')] + \
           [cb[r] for r in ('rim', 'fill', 'light', 'shade')] + [(255, 255, 255), dark_color(ca), dark_color(cb)]
    cols += [(0, 0, 0)] * (16 - len(cols))
    if dim:
        cols = [cols[0]] + [lerp(c, (14, 16, 40), 0.62) for c in cols[1:]]
    return [gba(c) for c in cols]


def gen_blocks():
    tiles = []  # list of 8x8 index grids

    def add_block(roles, index_map, flash, inverted=False):
        grid = [[0] * 16 for _ in range(16)]
        for y in range(16):
            for x in range(16):
                r = roles[y][x]
                if r is None:
                    continue
                if flash:
                    r = FLASH_ROLE[r]
                if inverted:
                    r = INVERT_ROLE[r]
                grid[y][x] = 10 if r == 'white' else 1 if r == 'black' else index_map[r]
        for ty in range(2):
            for tx in range(2):
                tiles.append([row[tx * 8:tx * 8 + 8] for row in grid[ty * 8:ty * 8 + 8]])

    tiles.append([[0] * 8 for _ in range(8)])  # tile 0: empty
    for t, name in enumerate(TYPES):
        imap = ROLE_INDEX_A if t % 2 == 0 else ROLE_INDEX_B
        roles = block_roles(name)
        add_block(roles, imap, False)
        add_block(roles, imap, True)
        add_block(roles, imap, False, inverted=True)

    # garbage 9-slice (slot B of bank 5). Garbage pieces are drawn per 8x8 tile.
    def garbage_tile(kind, flash):
        # kind: (horizontal pos, vertical pos) each in 'start','mid','end'
        hx, vy = kind
        g = [[0] * 8 for _ in range(8)]
        for y in range(8):
            for x in range(8):
                left = hx == 'start' and x == 0
                right = hx == 'end' and x == 7
                top = vy == 'start' and y == 0
                bottom = vy == 'end' and y == 7
                if (left or right) and (top or bottom):
                    role = None
                elif left or right or top or bottom:
                    role = 'rim'
                elif (hx == 'start' and x == 1) or (vy == 'start' and y == 1):
                    role = 'light'
                elif (hx == 'end' and x == 6) or (vy == 'end' and y == 6):
                    role = 'shade'
                else:
                    role = 'fill'
                    # diagonal stripe texture
                    if (x + y) % 8 == 0:
                        role = 'shade'
                if role is None:
                    continue
                if flash:
                    role = FLASH_ROLE.get(role, role)
                g[y][x] = 10 if role == 'white' else ROLE_INDEX_B[role]
        return g

    for flash in (False, True):
        for vy in ('start', 'mid', 'end'):
            for hx in ('start', 'mid', 'end'):
                tiles.append(garbage_tile((hx, vy), flash))

    # write tiles as a 8 x (8*N) image
    n = len(tiles)
    pix = []
    for t in tiles:
        pix.extend(t)
    write_bmp(os.path.join(GFX, 'block_tiles.bmp'), 8, 8 * n, pix, bank_colors(0))
    write_json(os.path.join(GFX, 'block_tiles.json'), {'type': 'regular_bg_tiles', 'bpp_mode': 'bpp_4'})

    # palette: 12 banks (6 normal + 6 dim) laid out as a 16 x 12 image
    pal = []
    for b in range(BANKS):
        pal += bank_colors(b)
    for b in range(BANKS):
        pal += bank_colors(b, dim=True)
    assert len(pal) == 192
    pal256 = pal + [(0, 0, 0)] * (256 - len(pal))
    pix = [[(y * 16 + x) for x in range(16)] for y in range(16)]
    write_bmp(os.path.join(GFX, 'block_palette.bmp'), 16, 16, pix, pal256)
    write_json(os.path.join(GFX, 'block_palette.json'),
               {'type': 'bg_palette', 'bpp_mode': 'bpp_4', 'colors_count': 192})
    return n


# ------------------------------------------------------------------ block sprites (swap anim, icons)

def gen_block_sprites():
    for t, name in enumerate(TYPES):
        cols = block_colors(name)
        pal = [TRANSPARENT, (0, 0, 0), cols['rim'], cols['fill'], cols['light'], cols['shade'], (255, 255, 255),
               dark_color(cols)]
        idx = {'glyph': 1, 'black': 1, 'rim': 2, 'fill': 3, 'light': 4, 'shade': 5, 'dark': 7}
        roles = block_roles(name)
        # frame 0: normal, frame 1: resisted (inverted, as on the board)
        pix = [[idx[r] if r else 0 for r in row] for row in roles]
        pix += [[idx[INVERT_ROLE[r]] if r else 0 for r in row] for row in roles]
        write_bmp(os.path.join(GFX, 'blk_%s.bmp' % name), 16, 32, pix, [gba(c) for c in pal])
        write_json(os.path.join(GFX, 'blk_%s.json' % name), {'type': 'sprite', 'height': 16})



ORB_SMALL = ["""
........
........
...rr...
..rlfr..
..rfsr..
...rr...
........
........
""", """
........
........
........
...rr...
...rr...
........
........
........
"""]

ORB_FRAMES = ["""
...rr...
..rllr..
.rlwwfr.
rlwwlffr
rlwlffsr
.rffssr.
..rssr..
...rr...
""", """
........
...rr...
..rlwr..
.rlwwfr.
.rwlfsr.
..rfsr..
...rr...
........
"""]


def _big_orb(halo):
    # 16x16 glowing orb (super effective)
    g = [[0] * 16 for _ in range(16)]
    c = 7.5
    for y in range(16):
        for x in range(16):
            d = ((x - c) ** 2 + (y - c) ** 2) ** 0.5
            if d <= 5.6:
                if d > 4.6:
                    v = 'r'
                elif (x - c) + (y - c) < -3:
                    v = 'l'
                elif (x - c) + (y - c) > 4:
                    v = 's'
                else:
                    v = 'f'
                if 4 <= x <= 6 and 4 <= y <= 6 and not (x == 6 and y == 6):
                    v = 'w'
                g[y][x] = v
    if halo:
        for (x, y) in ((7, 0), (8, 0), (0, 7), (0, 8), (15, 7), (15, 8), (7, 15), (8, 15),
                       (2, 2), (13, 2), (2, 13), (13, 13)):
            g[y][x] = 'w'
    else:
        for (x, y) in ((7, 1), (1, 8), (14, 7), (8, 14)):
            g[y][x] = 'w'
    return [''.join(ch if ch else '.' for ch in row) for row in g]


def gen_orbs():
    idx = {'.': 0, 'r': 2, 'f': 3, 'l': 4, 's': 5, 'w': 6}

    def pad8(fr):
        rows = fr.strip('\n').split('\n')
        assert len(rows) == 8
        out = ['.' * 16] * 4
        out += ['....' + r + '....' for r in rows]
        out += ['.' * 16] * 4
        return out

    def frames_pix():
        # frames: 0-1 normal, 2-3 small (not very effective), 4-5 big (super effective)
        frames = [pad8(f) for f in ORB_FRAMES] + [pad8(f) for f in ORB_SMALL] + [_big_orb(False), _big_orb(True)]
        pix = []
        for fr in frames:
            for r in fr:
                pix.append([idx[ch] for ch in r])
        return pix

    for t, name in enumerate(TYPES):
        cols = block_colors(name)
        # identical palette to blk_<type> so Butano shares one palette between them
        pal = [TRANSPARENT, (0, 0, 0), cols['rim'], cols['fill'], cols['light'], cols['shade'], (255, 255, 255), dark_color(cols)]
        write_bmp(os.path.join(GFX, 'orb_%s.bmp' % name), 16, 96, frames_pix(), [gba(c) for c in pal])
        write_json(os.path.join(GFX, 'orb_%s.json' % name), {'type': 'sprite', 'height': 16})

    g = GARBAGE_COLORS
    pal = [TRANSPARENT, (0, 0, 0), g['rim'], g['fill'], g['light'], g['shade'], (255, 255, 255)]
    write_bmp(os.path.join(GFX, 'orb_garbage.bmp'), 16, 96, frames_pix(), [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'orb_garbage.json'), {'type': 'sprite', 'height': 16})



def gen_emblems():
    # type glyph without the block body, drawn on garbage pieces (shares the blk_<type> palette)
    from art_blocks import glyph_mask
    for t, name in enumerate(TYPES):
        cols = block_colors(name)
        pal = [TRANSPARENT, (0, 0, 0), cols['rim'], cols['fill'], cols['light'], cols['shade'], (255, 255, 255), dark_color(cols)]
        g = glyph_mask(name)
        pix = [[0] * 16 for _ in range(16)]
        for y in range(16):
            for x in range(16):
                if g[y][x]:
                    pix[y][x] = 3
        out = [row[:] for row in pix]
        for y in range(16):
            for x in range(16):
                if pix[y][x] == 0:
                    for dx in (-1, 0, 1):
                        for dy in (-1, 0, 1):
                            nx, ny = x + dx, y + dy
                            if 0 <= nx < 16 and 0 <= ny < 16 and pix[ny][nx] == 3:
                                out[y][x] = 1
        write_bmp(os.path.join(GFX, 'emb_%s.bmp' % name), 16, 16, out, [gba(c) for c in pal])
        write_json(os.path.join(GFX, 'emb_%s.json' % name), {'type': 'sprite'})


MAP_COLORS = [TRANSPARENT, (8, 10, 24), (56, 62, 92), (112, 132, 196), (232, 232, 244), (240, 200, 64),
              (255, 120, 40), (22, 26, 54), (72, 76, 104), (112, 132, 196), (96, 232, 128), (240, 200, 64),
              (255, 120, 40), (44, 48, 74), (0, 0, 0), (0, 0, 0)]


def gen_map_palette():
    pix = [[x for x in range(16)] for _ in range(8)]
    write_bmp(os.path.join(GFX, 'map_palette.bmp'), 16, 8, pix, [gba(c) for c in MAP_COLORS])
    write_json(os.path.join(GFX, 'map_palette.json'), {'type': 'bg_palette', 'bpp_mode': 'bpp_4'})


# ------------------------------------------------------------------ creatures

def gen_creatures():
    for sp in ROSTER:
        frames = render(sp)
        pal_roles = palette_for(sp, TYPE_COLORS[sp['type']])
        roles_used = []
        for fr in frames:
            for row in fr:
                for r in row:
                    if r and r not in roles_used:
                        roles_used.append(r)
        assert len(roles_used) <= 15, (sp['key'], roles_used)
        pal = [TRANSPARENT] + [gba(pal_roles[r] if r != 'shadow' else (24, 28, 40)) for r in roles_used]
        index = {r: i + 1 for i, r in enumerate(roles_used)}
        pix = []
        for fr in frames:
            for y in range(32):
                row = []
                for x in range(32):
                    v = index[fr[y][x]] if fr[y][x] else 0
                    row += [v, v]
                pix.append(row)
                pix.append(list(row))
        write_bmp(os.path.join(GFX, 'cr_%s.bmp' % sp['key']), 64, 64 * len(frames), pix, pal)
        write_json(os.path.join(GFX, 'cr_%s.json' % sp['key']), {'type': 'sprite', 'height': 64})


# ------------------------------------------------------------------ trainers

def gen_trainers():
    for t in TRAINERS:
        frames = render_trainer(t)
        pal_roles = trainer_palette(t)

        def used():
            out = []
            for fr in frames:
                for row in fr:
                    for r in row:
                        if r and r not in out:
                            out.append(r)
            return out

        # 15 colours at most: drop the least important shades until it fits
        merge = ['mouth', 'gem', 'legs_l', 'pack_l', 'hood_l', 'hair_l', 'cape_l', 'hat_l', 'pack_d', 'legs_d',
                 'hood_d', 'hat_d', 'skin_d', 'top_l', 'hair_d']
        roles_used = used()
        for m in merge:
            if len(roles_used) <= 15:
                break
            if m in roles_used:
                to = {'mouth': 'skin_d', 'gem': 'accent', 'skin_d': 'skin'}.get(m, m[:-2])
                frames = [[[to if r == m else r for r in row] for row in fr] for fr in frames]
                roles_used = used()
        assert len(roles_used) <= 15, (t['key'], roles_used)
        pal = [TRANSPARENT] + [gba(pal_roles[r]) for r in roles_used]
        index = {r: i + 1 for i, r in enumerate(roles_used)}
        pix = []
        for fr in frames:
            for y in range(32):
                row = []
                for x in range(32):
                    v = index[fr[y][x]] if fr[y][x] else 0
                    row += [v, v]
                pix.append(row)
                pix.append(list(row))
        write_bmp(os.path.join(GFX, 'tr_%s.bmp' % t['key']), 64, 64 * len(frames), pix, pal)
        write_json(os.path.join(GFX, 'tr_%s.json' % t['key']), {'type': 'sprite', 'height': 64})


# ------------------------------------------------------------------ UI sprites

def gen_cursor():
    # 32x16, two frames: corner brackets around two cells
    pal = [TRANSPARENT, (255, 255, 255), (40, 40, 60)]
    pix = []
    for fr in range(2):
        g = [[0] * 32 for _ in range(16)]
        inset = fr
        L = 5
        for (cx, cy, dx, dy) in ((inset, inset, 1, 1), (31 - inset, inset, -1, 1),
                                 (inset, 15 - inset, 1, -1), (31 - inset, 15 - inset, -1, -1)):
            for i in range(L):
                for th in range(2):
                    g[cy + dy * th][cx + dx * i] = 1
                    g[cy + dy * i][cx + dx * th] = 1
        # middle divider ticks
        for y in (inset, inset + 1, 15 - inset, 14 - inset):
            g[y][15] = 1; g[y][16] = 1
        # dark outline
        out = [row[:] for row in g]
        for y in range(16):
            for x in range(32):
                if g[y][x] == 0:
                    for ddx, ddy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        nx, ny = x + ddx, y + ddy
                        if 0 <= nx < 32 and 0 <= ny < 16 and g[ny][nx] == 1:
                            out[y][x] = 2
        pix += out
    write_bmp(os.path.join(GFX, 'cursor.bmp'), 32, 32, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'cursor.json'), {'type': 'sprite', 'height': 16})


def gen_select_frame():
    # 32x32, two frames: corner brackets around a 32x32 portrait (the VS screen's lead picker)
    pal = [TRANSPARENT, (255, 236, 120), (40, 30, 20)]
    pix = []
    for fr in range(2):
        g = [[0] * 32 for _ in range(32)]
        inset = fr
        L = 7
        for (cx, cy, dx, dy) in ((inset, inset, 1, 1), (31 - inset, inset, -1, 1),
                                 (inset, 31 - inset, 1, -1), (31 - inset, 31 - inset, -1, -1)):
            for i in range(L):
                for th in range(2):
                    g[cy + dy * th][cx + dx * i] = 1
                    g[cy + dy * i][cx + dx * th] = 1
        out = [row[:] for row in g]
        for y in range(32):
            for x in range(32):
                if g[y][x] == 0:
                    for ddx, ddy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        nx, ny = x + ddx, y + ddy
                        if 0 <= nx < 32 and 0 <= ny < 32 and g[ny][nx] == 1:
                            out[y][x] = 2
        pix += out
    write_bmp(os.path.join(GFX, 'select_frame.bmp'), 32, 64, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'select_frame.json'), {'type': 'sprite', 'height': 32})


BAR_COLORS = [((72, 216, 96), (32, 120, 48)),    # green
              ((248, 208, 48), (160, 120, 16)),  # yellow
              ((240, 72, 56), (140, 32, 24)),    # red
              ((96, 184, 248), (40, 96, 168)),   # blue
              ((248, 140, 40), (150, 70, 16))]   # orange


def gen_bar():
    # 8x8 frames: for each colour c, fill level 0..8 -> frame c*9+level
    pal = [TRANSPARENT, (16, 16, 24), (56, 60, 72)]
    for hi, lo in BAR_COLORS:
        pal += [hi, lo]
    pix = []
    for ci in range(len(BAR_COLORS)):
        for lvl in range(9):
            g = [[0] * 8 for _ in range(8)]
            for y in range(2, 6):
                for x in range(8):
                    if y in (2, 5):
                        g[y][x] = 1
                    else:
                        if x < lvl:
                            g[y][x] = 3 + ci * 2 + (1 if y == 4 else 0)
                        else:
                            g[y][x] = 2
            pix += g
    write_bmp(os.path.join(GFX, 'bar.bmp'), 8, 8 * len(BAR_COLORS) * 9, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'bar.json'), {'type': 'sprite', 'height': 8})


ICON_ART = {
    # 16x16 icons: chars -> palette index
    'catch': """
................
......####......
.....#wwww#.....
....#wwwwww#....
...#wwyywwww#...
...#wwyyywwww#..
..#wwwwyywwww#..
..#wwwwwwwwwww#.
..#wwwwwwwyyww#.
..#wwwwwwyyyww#.
..#wwyywwwyyww#.
...#wyyywwwww#..
...#wwwwwwwww#..
....##wwwwww#...
......######....
................
""",
    'evolve': """
................
.......##.......
......#gg#......
.....#gggg#.....
....#gggggg#....
...#gggggggg#...
..#####gg#####..
......#gg#......
......#gg#......
......#gg#......
......#gg#......
......#gg#......
......####......
...y.......y....
..yyy.....yyy...
...y.......y....
""",
    'heal': """
................
.....######.....
.....#rrrr#.....
.....#rrrr#.....
.....#rrrr#.....
.#####rrrr#####.
.#rrrrrrrrrrrr#.
.#rrrrrrrrrrrr#.
.#rrrrrrrrrrrr#.
.#rrrrrrrrrrrr#.
.#####rrrr#####.
.....#rrrr#.....
.....#rrrr#.....
.....#rrrr#.....
.....######.....
................
""",
    'boss': """
................
................
..#....##....#..
.#y#..#yy#..#y#.
.#yy##yyyy##yy#.
.#yyyyyyyyyyyy#.
.#yyyyryyryyyy#.
.#yyyyyyyyyyyy#.
.#yyyyyyyyyyyy#.
.##############.
.#oooooooooooo#.
.##############.
................
................
................
................
""",
    'elite': """
................
................
................
................
................
................
................
................
........####....
.......#wwww#...
.......#w#w##...
.......#wwww#...
........#ww#....
........####....
................
................
""",
    'done': """
................
................
................
................
................
................
................
................
...........##...
..........#gg#..
.........#gg#...
.....##.#gg#....
....#gg#gg#.....
.....#ggg#......
......###.......
................
""",
    'marker': """
................
................
......####......
.....#wwww#.....
.....#wwww#.....
......#ww#......
.......##.......
................
................
................
................
................
................
................
................
................
""",
    'dot': """
................
................
................
................
................
................
.......##.......
......#ww#......
......#ww#......
.......##.......
................
................
................
................
................
................
""",
    'arrow_l': """
................
................
................
........#.......
.......#w#......
......#ww#......
.....#www#......
....#wwww#......
.....#www#......
......#ww#......
.......#w#......
........#.......
................
................
................
................
""",
    'arrow_r': """
................
................
................
.......#........
......#w#.......
......#ww#......
......#www#.....
......#wwww#....
......#www#.....
......#ww#......
......#w#.......
.......#........
................
................
................
................
""",
    'faint': """
................
................
..##........##..
..#r#......#r#..
...#r#....#r#...
....#r#..#r#....
.....#r##r#.....
......#rr#......
......#rr#......
.....#r##r#.....
....#r#..#r#....
...#r#....#r#...
..#r#......#r#..
..##........##..
................
................
""",
    'spark': """
................
.......y........
.......y........
...y...w...y....
....y..w..y.....
.....w.w.w......
......www.......
.yyywwwwwwwyyy..
......www.......
.....w.w.w......
....y..w..y.....
...y...w...y....
.......y........
.......y........
................
................
""",
    'spark2': """
................
................
................
................
.....y...y......
......w.w.......
.......w........
....yww.wwy.....
.......w........
......w.w.......
.....y...y......
................
................
................
................
................
""",
    'puff': """
................
................
................
................
................
......oo........
....oooooo......
...oo.oooooo....
..oooooo.ooo....
...oooooooo.....
.....oo.oo......
................
................
................
................
................
""",
    'warn': """
..........#.....
.........#r#....
........#rrr#...
........#rwr#...
.......#rrwrr#..
.......#rrrrr#..
......#rrrwrrr#.
......#########.
................
................
................
................
................
................
................
................
""",
    'shield': """
.........#####..
........#ggggg#.
........#gwggg#.
........#gwggg#.
.........#ggg#..
..........#g#...
...........#....
................
................
................
................
................
................
................
................
................
""",
    'you': """
................
..#....#.###.#.#
..#w#.#w#www##w#
...#w#w##w#w##w#
....#w#.#w#w##w#
....#w#.#w#w##w#
....#w#.#www#ww#
.....#...###.##.
................
................
................
................
................
................
................
................
""",
    'empty': """
................
................
................
................
................
................
......####......
.....#oooo#.....
.....#oooo#.....
......####......
................
................
................
................
................
................
""",
}
ICON_ORDER = ['catch', 'evolve', 'heal', 'boss', 'elite', 'done', 'marker', 'dot', 'arrow_l', 'arrow_r', 'faint', 'empty', 'spark', 'spark2', 'puff', 'warn', 'shield', 'you']


def gen_icons():
    pal = [TRANSPARENT, (16, 16, 24), (248, 248, 248), (248, 216, 64), (96, 208, 112), (232, 72, 72), (120, 110, 150)]
    cmap = {'.': 0, '#': 1, 'w': 2, 'y': 3, 'g': 4, 'r': 5, 'o': 6}
    pix = []
    for k in ICON_ORDER:
        rows = ICON_ART[k].strip('\n').split('\n')
        assert len(rows) == 16, k
        for r in rows:
            r = (r + '.' * 16)[:16]
            pix.append([cmap[ch] for ch in r])
    write_bmp(os.path.join(GFX, 'icons.bmp'), 16, 16 * len(ICON_ORDER), pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'icons.json'), {'type': 'sprite', 'height': 16})


# ------------------------------------------------------------------ mini type icons (8x8)

MINI_GLYPHS = {
    'grass': ["....##", "..####", ".####.", ".###..", "#.#...", "#....."],
    'fire': ["..#...", "..##..", ".###.#", ".#####", ".##.##", "..###."],
    'water': ["..#...", "..##..", ".####.", "######", "######", ".####."],
    'lightning': ["...##.", "..##..", ".####.", "...##.", "..##..", ".##..."],
    'psychic': ["......", ".####.", "#.##.#", "#.##.#", ".####.", "......"],
    'fighting': [".####.", "######", "######", "#####.", ".###..", ".###.."],
    'darkness': ["..###.", ".##...", "##....", "##....", ".##...", "..###."],
    'metal': [".####.", "##..##", "#....#", "#....#", "##..##", ".####."],
    'fairy': ["..#..#", ".###..", "#####.", ".###..", "..#...", "......"],
    'dragon': ["..#...", "..###.", ".#####", ".##...", "####.#", ".#.##."],
    'colorless': ["..##..", "..##..", "######", ".####.", ".#..#.", "#....#"],
}


def gen_mini_types():
    """8x8 type chips (one frame per type, one shared palette) for compact matchup rows:
    the type's glyph in its colour on a dark rounded tile."""
    pal = [TRANSPARENT, (10, 10, 20), (90, 94, 120)] + [TYPE_COLORS[t][1] for t in TYPES]
    pix = []
    for t, name in enumerate(TYPES):
        rows = MINI_GLYPHS[name]
        grid = [[0] * 8 for _ in range(8)]
        for y in range(8):
            for x in range(8):
                corner = x in (0, 7) and y in (0, 7)
                edge = x in (0, 7) or y in (0, 7)
                grid[y][x] = 0 if corner else 2 if edge else 1
        for gy in range(6):
            for gx in range(6):
                if rows[gy][gx] == '#':
                    grid[gy + 1][gx + 1] = 3 + t
        pix += grid
    write_bmp(os.path.join(GFX, 'mini_types.bmp'), 8, 8 * len(TYPES), pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'mini_types.json'), {'type': 'sprite', 'height': 8})


# ------------------------------------------------------------------ backdrops

def gen_backdrop():
    # 256x256 regular BG: board well on the left (x 8..104), panel on the right.
    W = H = 256
    pal = [(0, 0, 0), (14, 16, 34), (22, 26, 52), (30, 36, 70), (44, 52, 96), (70, 82, 140),
           (110, 126, 190), (8, 8, 20), (18, 20, 40), (150, 40, 60), (220, 80, 90), (28, 32, 60),
           (36, 42, 80), (200, 210, 240), (60, 66, 110), (90, 100, 160)]
    pix = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            # background diagonal pattern
            v = 2 if ((x + y) // 8) % 2 == 0 else 1
            pix[y][x] = v
    # board well
    for y in range(0, 160):
        for x in range(8, 104):
            cx = (x - 8) % 16; cy = y % 16
            pix[y][x] = 8 if (cx in (0, 15) or cy in (0, 15)) and False else 7
            if (x - 8) // 16 % 2 == 0:
                pix[y][x] = 7
            else:
                pix[y][x] = 8
    for y in range(0, 160):
        for x in (5, 6, 7, 104, 105, 106):
            pix[y][x] = 6 if x in (6, 105) else 4
    # danger strip at top of the well (row 0 zone hint)
    for x in range(8, 104):
        pix[0][x] = 9
    # right panel boxes
    def box(x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                edge = x in (x0, x1) or y in (y0, y1)
                pix[y][x] = 5 if edge else 11
        for x in range(x0 + 1, x1):
            pix[y0 + 1][x] = 12
    box(110, 2, 237, 30)     # enemy info
    box(110, 128, 237, 157)  # player info
    write_bmp(os.path.join(GFX, 'backdrop.bmp'), W, H, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'backdrop.json'), {'type': 'regular_bg', 'bpp_mode': 'bpp_4'})

    # generic menu backdrop
    pal2 = [(0, 0, 0), (16, 20, 44), (24, 30, 62), (34, 42, 84), (60, 72, 130), (100, 116, 180), (20, 24, 52),
            (12, 14, 32)]
    pix = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            v = 2 if ((x // 16) + (y // 16)) % 2 == 0 else 1
            if y >= 160:
                v = 1
            pix[y][x] = v
    write_bmp(os.path.join(GFX, 'menu_bg.bmp'), W, H, pix, [gba(c) for c in pal2])
    write_json(os.path.join(GFX, 'menu_bg.json'), {'type': 'regular_bg', 'bpp_mode': 'bpp_4'})


# ------------------------------------------------------------------ versus screen

def slash_x(y):
    """Centre of the VS slash on screen row y (shared with the C++ layout: 120 at y = 80)."""
    return 120 + (80 - y) // 10


def gen_vs_bg():
    # 256x256 regular BG: the player's half (blue) on the left, the trainer's half (red) on the
    # right, split by a slanted slash with a round badge in the middle for the "VS" text.
    W = H = 256
    pal = [(0, 0, 0),
           (20, 26, 60), (28, 36, 80), (44, 56, 112),     # 1-3 player side: checker dark/light, edge
           (60, 20, 30), (80, 28, 40), (120, 44, 56),     # 4-6 trainer side
           (248, 240, 200), (16, 12, 24), (240, 200, 64),  # 7 slash light, 8 outline, 9 badge rim
           (40, 30, 56)]                                  # 10 badge fill
    pix = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            cx = slash_x(min(y, 159))
            checker = ((x // 16) + (y // 16)) % 2
            if x < cx:
                v = 1 + checker
            else:
                v = 4 + checker
            d = x - cx
            if abs(d) <= 1:
                v = 7
            elif abs(d) <= 3:
                v = 8
            elif abs(d) <= 5:
                v = 3 if d < 0 else 6
            pix[y][x] = v
    # badge behind "VS"
    bx, by, r = 120, 80, 15
    for y in range(by - r - 1, by + r + 2):
        for x in range(bx - r - 1, bx + r + 2):
            d = ((x - bx) ** 2 + (y - by) ** 2) ** 0.5
            if d <= r - 2:
                pix[y][x] = 10
            elif d <= r:
                pix[y][x] = 9
            elif d <= r + 1.2:
                pix[y][x] = 8
    write_bmp(os.path.join(GFX, 'vs_bg.bmp'), W, H, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'vs_bg.json'), {'type': 'regular_bg', 'bpp_mode': 'bpp_4'})


# ------------------------------------------------------------------ Puzdex (retro PDA look)

DEX_SCREEN = (8, 12, 231, 147)   # LCD area (inclusive), screen pixels


def gen_dex_bg():
    # 256x256 regular BG (screen pixels map 1:1 with the BG created at 8, 48): a charcoal
    # handheld bezel around a dark green LCD with a dot grid and faint scanlines.
    W = H = 256
    pal = [(0, 0, 0),
           (44, 46, 54), (74, 78, 90), (26, 27, 32),      # 1-3 bezel, bezel light edge, bezel shadow
           (12, 34, 30), (16, 44, 38), (9, 26, 23),       # 4-6 LCD, LCD grid dots, LCD scanline
           (64, 176, 120), (30, 90, 66),                  # 7 LCD rim glow, 8 LCD inner rim
           (64, 240, 128), (20, 70, 40),                  # 9 LED on, 10 LED ring
           (58, 60, 70)]                                  # 11 bezel grip lines
    pix = [[1] * W for _ in range(H)]
    x0, y0, x1, y1 = DEX_SCREEN
    for y in range(H):
        for x in range(W):
            if x >= 240 or y >= 160:
                continue
            # bezel: light top/left edge, dark bottom/right edge
            if y == 0 or x == 0:
                pix[y][x] = 2
            elif y == 159 or x == 239:
                pix[y][x] = 3
            # LCD
            if x0 - 2 <= x <= x1 + 2 and y0 - 2 <= y <= y1 + 2:
                corner = (x in (x0 - 2, x1 + 2)) and (y in (y0 - 2, y1 + 2))
                if corner:
                    continue
                if x in (x0 - 2, x1 + 2) or y in (y0 - 2, y1 + 2):
                    pix[y][x] = 3 if (y == y0 - 2 or x == x0 - 2) else 2   # recessed
                elif x in (x0 - 1, x1 + 1) or y in (y0 - 1, y1 + 1):
                    pix[y][x] = 7
                elif x in (x0, x1) or y in (y0, y1):
                    pix[y][x] = 8
                else:
                    v = 4
                    if (y - y0) % 2 == 1:
                        v = 6
                    if (x - x0) % 8 == 4 and (y - y0) % 8 == 4:
                        v = 5
                    pix[y][x] = v
    # power LED, top right
    for y in range(1, 11):
        for x in range(222, 236):
            d = ((x - 229) ** 2 + (y - 5.5) ** 2) ** 0.5
            if d <= 2.2:
                pix[y][x] = 9
            elif d <= 3.4:
                pix[y][x] = 10
    # grip lines along the bottom bezel corners
    for i in range(4):
        for x in range(2, 9):
            pix[150 + i * 2][x] = 11
            pix[150 + i * 2][231 + x - 2] = 11
    write_bmp(os.path.join(GFX, 'dex_bg.bmp'), W, H, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'dex_bg.json'), {'type': 'regular_bg', 'bpp_mode': 'bpp_4'})


def gen_dex_icons():
    # 32x32 icons for the Puzdex grid: the creature art at its native size (the battle sprites
    # are this art doubled), two frames, same palette as the battle sprite.
    for sp in ROSTER:
        frames = render(sp)
        pal_roles = palette_for(sp, TYPE_COLORS[sp['type']])
        roles_used = []
        for fr in frames:
            for row in fr:
                for r in row:
                    if r and r not in roles_used:
                        roles_used.append(r)
        pal = [TRANSPARENT] + [gba(pal_roles[r] if r != 'shadow' else (24, 28, 40)) for r in roles_used]
        index = {r: i + 1 for i, r in enumerate(roles_used)}
        pix = []
        for fr in frames:
            for y in range(32):
                pix.append([index[fr[y][x]] if fr[y][x] else 0 for x in range(32)])
        write_bmp(os.path.join(GFX, 'dic_%s.bmp' % sp['key']), 32, 32 * len(frames), pix, pal)
        write_json(os.path.join(GFX, 'dic_%s.json' % sp['key']), {'type': 'sprite', 'height': 32})

    # "?" for species not seen yet: a dim LCD glyph
    q = ["..####..",
         ".##..##.",
         ".....##.",
         "....##..",
         "...##...",
         "...##...",
         "........",
         "...##..."]
    pal = [TRANSPARENT, (48, 120, 88), (24, 64, 48)]
    pix = [[0] * 32 for _ in range(32)]
    for y in range(32):
        for x in range(32):
            d = ((x - 15.5) ** 2 + (y - 15.5) ** 2) ** 0.5
            if 12.5 <= d <= 13.5 and (x + y) % 2 == 0:
                pix[y][x] = 2
    for gy, row in enumerate(q):
        for gx, ch in enumerate(row):
            if ch == '#':
                for dy in range(2):
                    for dx in range(2):
                        pix[8 + gy * 2 + dy][8 + gx * 2 + dx] = 1
    write_bmp(os.path.join(GFX, 'dex_unknown.bmp'), 32, 32, pix, [gba(c) for c in pal])
    write_json(os.path.join(GFX, 'dex_unknown.json'), {'type': 'sprite'})


# ------------------------------------------------------------------ C++ headers

def gen_headers(tile_count):
    tidx = {t: i for i, t in enumerate(TYPES)}
    kidx = {sp['key']: i for i, sp in enumerate(ROSTER)}
    lines = ['// Generated by tools/gen_assets.py - do not edit.', '#ifndef GEN_ROSTER_H', '#define GEN_ROSTER_H', '',
             '#include "game_types.h"', '', 'namespace gen', '{', '']
    lines.append('    constexpr int species_count = %d;' % len(ROSTER))
    lines.append('')
    lines.append('    constexpr species_info species[] = {')
    for sp in ROSTER:
        evo = [kidx[e] for e in sp['evo']] + [-1] * (2 - len(sp['evo']))
        hp, atk, df, spd = sp['stats']
        lines.append('        { "%s", ptype::%s, %d, %d, %d, %d, %d, { %d, %d }, %s,' % (
            sp['name'], sp['type'], hp, atk, df, spd, sp['stage'], evo[0], evo[1],
            'true' if sp.get('starter') else 'false'))
        lines.append('          "%s", trait::%s },' % (LORE[sp['key']].replace('"', '\\"'), sp['trait']))
    lines.append('    };')
    # Puzdex order: by type, each evolution line together (stage 1 first)
    order = []
    for t in TYPES:
        for sp in ROSTER:
            if sp['type'] == t and sp['stage'] == 1 and sp['key'] not in order:
                stack = [sp['key']]
                while stack:
                    k = stack.pop(0)
                    if k not in order:
                        order.append(k)
                    stack = [e for e in ROSTER[kidx[k]]['evo']] + stack
    for sp in ROSTER:
        if sp['key'] not in order:
            order.append(sp['key'])
    assert len(order) == len(ROSTER)
    lines.append('')
    lines.append('    // species ids in Puzdex order')
    lines.append('    constexpr int dex_order[] = {')
    for i in range(0, len(order), 12):
        lines.append('        ' + ' '.join('%d,' % kidx[k] for k in order[i:i + 12]))
    lines.append('    };')
    lines += ['', '}', '', '#endif', '']
    with open(os.path.join(INC, 'gen_roster.h'), 'w') as f:
        f.write('\n'.join(lines))

    lines = ['// Generated by tools/gen_assets.py - do not edit.', '#ifndef GEN_SPRITES_H', '#define GEN_SPRITES_H', '',
             '#include "bn_sprite_item.h"']
    for sp in ROSTER:
        lines.append('#include "bn_sprite_items_cr_%s.h"' % sp['key'])
    for t in TYPES:
        lines.append('#include "bn_sprite_items_blk_%s.h"' % t)
        lines.append('#include "bn_sprite_items_orb_%s.h"' % t)
        lines.append('#include "bn_sprite_items_emb_%s.h"' % t)
    lines.append('#include "bn_sprite_items_orb_garbage.h"')
    for t in TRAINERS:
        lines.append('#include "bn_sprite_items_tr_%s.h"' % t['key'])
    for sp in ROSTER:
        lines.append('#include "bn_sprite_items_dic_%s.h"' % sp['key'])
    lines += ['', 'namespace gen', '{', '    constexpr const bn::sprite_item* creature_sprites[] = {']
    for sp in ROSTER:
        lines.append('        &bn::sprite_items::cr_%s,' % sp['key'])
    lines += ['    };', '', '    // 32x32 Puzdex icons', '    constexpr const bn::sprite_item* dex_icons[] = {']
    for sp in ROSTER:
        lines.append('        &bn::sprite_items::dic_%s,' % sp['key'])
    lines += ['    };', '', '    constexpr const bn::sprite_item* block_sprites[] = {']
    for t in TYPES:
        lines.append('        &bn::sprite_items::blk_%s,' % t)
    lines += ['    };', '', '    constexpr const bn::sprite_item* orb_sprites[] = {']
    for t in TYPES:
        lines.append('        &bn::sprite_items::orb_%s,' % t)
    lines.append('        &bn::sprite_items::orb_garbage,')
    lines += ['    };', '', '    constexpr const bn::sprite_item* emblem_sprites[] = {']
    for t in TYPES:
        lines.append('        &bn::sprite_items::emb_%s,' % t)
    lines += ['    };', '', '    constexpr const bn::sprite_item* trainer_sprites[] = {']
    for t in TRAINERS:
        lines.append('        &bn::sprite_items::tr_%s,' % t['key'])
    lines += ['    };', '', '    constexpr int block_tile_count = %d;' % tile_count, '}', '', '#endif', '']
    with open(os.path.join(INC, 'gen_sprites.h'), 'w') as f:
        f.write('\n'.join(lines))

    kinds = {'battle': 0, 'elite': 1, 'boss': 2}
    lines = ['// Generated by tools/gen_assets.py - do not edit.', '#ifndef GEN_TRAINERS_H', '#define GEN_TRAINERS_H', '',
             'namespace gen', '{', '',
             '    struct trainer_info', '    {', '        const char* cls;',
             '        int kind;               // 0 battle (1 creature), 1 elite (2), 2 boss (3)',
             '        int name_count;', '        const char* names[4];', '    };', '',
             '    constexpr int trainer_count = %d;' % len(TRAINERS), '',
             '    constexpr trainer_info trainers[] = {']
    for t in TRAINERS:
        names = t['names'] + [t['names'][0]] * (4 - len(t['names']))
        lines.append('        { "%s", %d, %d, { %s } },' % (t['cls'], kinds[t['kind']], len(t['names']),
                                                         ', '.join('"%s"' % n for n in names)))
    lines += ['    };', '', '}', '', '#endif', '']
    with open(os.path.join(INC, 'gen_trainers.h'), 'w') as f:
        f.write('\n'.join(lines))


def main():
    os.makedirs(GFX, exist_ok=True)
    n = gen_blocks()
    gen_block_sprites()
    gen_orbs()
    gen_emblems()
    gen_map_palette()
    gen_creatures()
    gen_trainers()
    gen_cursor()
    gen_select_frame()
    gen_bar()
    gen_icons()
    gen_mini_types()
    gen_backdrop()
    gen_vs_bg()
    gen_dex_bg()
    gen_dex_icons()
    gen_headers(n)
    print('assets generated: %d block tiles, %d creatures' % (n, len(ROSTER)))


if __name__ == '__main__':
    main()
