# Original block art: square type blocks (16x16) with black glyphs.
# Colour scheme follows assets/type-symbols.png (fill + darker rim), glyphs are original.

TYPES = ['grass', 'fire', 'water', 'lightning', 'psychic', 'fighting',
         'darkness', 'metal', 'fairy', 'dragon', 'colorless']

# (rim, fill) sampled from the reference sheet.
TYPE_COLORS = {
    'fire':      ((0xb7, 0x1c, 0x1c), (0xf4, 0x43, 0x36)),
    'water':     ((0x3f, 0x51, 0xb5), (0x21, 0x96, 0xf3)),
    'lightning': ((0xe0, 0xa0, 0x00), (0xff, 0xff, 0x00)),
    'grass':     ((0x2e, 0x8b, 0x3e), (0x8b, 0xc3, 0x4a)),
    'colorless': ((0x9e, 0x9e, 0x9e), (0xff, 0xff, 0xff)),
    'fighting':  ((0xbf, 0x40, 0x00), (0xf5, 0x7f, 0x17)),
    'psychic':   ((0x7b, 0x1f, 0xa2), (0xd5, 0x00, 0xf9)),
    'darkness':  ((0x21, 0x21, 0x21), (0x61, 0x61, 0x61)),
    'metal':     ((0x75, 0x75, 0x75), (0xbd, 0xbd, 0xbd)),
    'dragon':    ((0x4e, 0x34, 0x2e), (0xc6, 0x86, 0x42)),
    'fairy':     ((0xad, 0x14, 0x57), (0xec, 0x40, 0x7a)),
}

GLYPHS = {
    'fire': """
....#.....
....##....
...###..#.
..####.##.
..#######.
.###.####.
.##..#.##.
.##.....#.
..##...##.
...#####..
""",
    'water': """
....#.....
....##....
...###....
...####...
..######..
.########.
.#.######.
.#.######.
..#.####..
...####...
""",
    'lightning': """
......###.
.....###..
....###...
...###....
..#######.
.......##.
......##..
.....##...
....##....
...#......
""",
    'grass': """
.......###
.....#####
...###.###
..###.####
.###.#####
.##.#####.
.#.#####..
..#####...
.#........
#.........
""",
    'psychic': """
............
............
....####....
..##....##..
.#...##...#.
#...#.##...#
#...####...#
.#...##...#.
..##....##..
....####....
............
............
""",
    'fighting': """
..........
.##.##.##.
.##.##.##.
.##.##.##.
#########.
#..######.
##.######.
.########.
..######..
..######..
""",
    'darkness': """
...####...
.####.....
.###......
###.......
###.......
###.......
###.......
.###......
.####.....
...####...
""",
    'metal': """
....##....
.#.####.#.
..######..
.###..###.
####..####
####..####
.###..###.
..######..
.#.####.#.
....##....
""",
    'fairy': """
.........#..
........###.
....#..#####
....#...###.
...###...#..
..#####.....
.#######....
..#####..#..
...###..###.
....#..#####
....#...###.
.........#..
""",
    'dragon': """
....#.......
....#.......
....####....
....##.##...
...#######..
..#########.
..#########.
..##........
..###.......
##.###...##.
.##.###.##..
............
""",
    'colorless': """
...####...
.########.
.##....##.
##......##
##......##
##......##
##......##
.##....##.
.########.
...####...
""",
}


def glyph_mask(name):
    """16x16 mask of the glyph inside a block. Glyphs are drawn either 10x10 (placed at 3,3) or
    12x12, filling the block's whole interior (placed at 2,2)."""
    rows = [r for r in GLYPHS[name].strip('\n').split('\n')]
    n = len(rows)
    assert n in (10, 12), name
    for r in rows:
        assert len(r) == n, (name, r)
    off = (16 - n) // 2
    out = [[False] * 16 for _ in range(16)]
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            out[y + off][x + off] = c == '#'
    return out


def lerp(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def block_roles(name, variant='normal'):
    """16x16 grid of colour roles: None transparent, 'rim','fill','light','glyph'."""
    g = glyph_mask(name)
    out = [[None] * 16 for _ in range(16)]
    for y in range(16):
        for x in range(16):
            edge = x in (0, 15) or y in (0, 15)
            corner = (x in (0, 15)) and (y in (0, 15))
            if corner:
                out[y][x] = None
            elif edge:
                out[y][x] = 'rim'
            elif (y == 1 and 1 <= x <= 13) or (x == 1 and 1 <= y <= 13):
                out[y][x] = 'light'
            elif y == 14 or x == 14:
                out[y][x] = 'shade'
            else:
                out[y][x] = 'fill'
    for gy in range(16):
        for gx in range(16):
            if g[gy][gx]:
                out[gy][gx] = 'glyph'
    return out


def block_colors(name):
    rim, fill = TYPE_COLORS[name]
    light = lerp(fill, (255, 255, 255), 0.55)
    shade = lerp(fill, rim, 0.55)
    glyph = (0, 0, 0)
    if name == 'darkness':
        glyph = (0x10, 0x10, 0x10)
        light = lerp(fill, (255, 255, 255), 0.3)
    return {'rim': rim, 'fill': fill, 'light': light, 'shade': shade, 'glyph': glyph}
