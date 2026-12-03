# Procedural pixel-art renderer for the trainers met in battle.
# Each trainer is a small chibi figure built from primitives on a 32x32 canvas (later scaled 2x,
# like the creatures), then outlined and shaded. Specs live in TRAINERS below.

from art_creatures import Canvas, lerp

W = H = 32


def C(h):
    h = h.lstrip('#')
    return (int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16))


SKIN = {'light': C('f8d0a8'), 'tan': C('e0a878'), 'brown': C('a86c48'), 'dark': C('74462c')}

# Trainer classes. kind: 'battle' (one creature), 'elite' (two), 'boss' (three, one per act).
# The order here is the trainer id used by the game (gen_trainers.h).
TRAINERS = [
    dict(key='rookie', cls='Rookie', kind='battle', skin='light', hair=C('6a4028'), hair_style='short',
         hat='cap', hat_color=C('e04040'), top=C('3c78d8'), legs=C('5a5a70'), legs_style='shorts',
         names=['Tam', 'Pip', 'Jory', 'Benn']),
    dict(key='scout', cls='Scout', kind='battle', skin='tan', hair=C('8a4a2a'), hair_style='ponytail',
         top=C('4aa860'), legs=C('d07050'), legs_style='skirt', scarf=C('f0d040'),
         names=['Pia', 'Wren', 'Suki', 'Lark']),
    dict(key='hiker', cls='Hiker', kind='battle', skin='brown', hair=C('3a2a20'), hair_style='short', beard=True,
         hat='beanie', hat_color=C('c04830'), top=C('e08a30'), legs=C('5a6a48'), backpack=C('7a5a3a'),
         names=['Bram', 'Odo', 'Gus', 'Tor']),
    dict(key='ranger', cls='Ranger', kind='battle', skin='light', hair=C('e8c060'), hair_style='long',
         hat='brim', hat_color=C('a08048'), top=C('8a9a58'), legs=C('6a5a40'), scarf=C('e05050'),
         names=['Oda', 'Fen', 'Mira', 'Cass']),
    dict(key='ace', cls='Ace', kind='elite', skin='tan', hair=C('2a2a3a'), hair_style='spiky',
         top=C('303048'), legs=C('202030'), scarf=C('e83838'), glasses=True,
         names=['Vex', 'Rio', 'Kade', 'Nyx']),
    dict(key='mystic', cls='Mystic', kind='elite', skin='light', hair=C('d0d0f0'), hair_style='long',
         hood=C('6a3aa0'), top=C('6a3aa0'), legs=C('4a2a70'), legs_style='robe', accent=C('f0d060'),
         names=['Lune', 'Ise', 'Orla', 'Zev']),
    dict(key='warden_moss', cls='Warden', kind='boss', skin='brown', hair=C('2e5a2e'), hair_style='long',
         hat='brim', hat_color=C('3e7a3e'), top=C('2e6a40'), legs=C('3a3a2a'), cape=C('4aa050'),
         accent=C('e8d070'), names=['Moss']),
    dict(key='warden_flint', cls='Warden', kind='boss', skin='light', hair=C('c03020'), hair_style='spiky',
         top=C('8a8a98'), legs=C('4a4a58'), cape=C('c83828'), armor=True, accent=C('f0c040'),
         names=['Flint']),
    dict(key='warden_sol', cls='High Warden', kind='boss', skin='tan', hair=C('f8f0d0'), hair_style='long',
         hat='crown', hat_color=C('f0c030'), top=C('f0f0f8'), legs=C('d0d0e0'), legs_style='robe',
         cape=C('3a50c0'), accent=C('f0c030'), names=['Sol']),
]


def _figure(c, t, bob):
    y0 = bob   # the breathing frame lowers everything above the feet by a pixel
    # cape behind everything
    if t.get('cape'):
        c.poly([(9, 15 + y0), (23, 15 + y0), (26, 29), (6, 29)], 'cape')
    if t.get('backpack'):
        c.rect(6, 15 + y0, 10, 24 + y0, 'pack')
        c.rect(7, 14 + y0, 9, 14 + y0, 'pack')
    # long hair falls behind the shoulders
    if t['hair_style'] == 'long' and not t.get('hood'):
        c.rect(10, 8 + y0, 22, 19 + y0, 'hair')
    if t.get('hood'):
        c.ellipse(16, 10 + y0, 7.5, 7.5, 'hood')
        c.rect(9, 10 + y0, 23, 19 + y0, 'hood')

    # legs
    style = t.get('legs_style', 'pants')
    if style == 'robe':
        c.poly([(11, 21), (21, 21), (23, 29), (9, 29)], 'legs')
    else:
        c.rect(12, 23, 15, 28, 'legs' if style != 'shorts' else 'skin')
        c.rect(17, 23, 20, 28, 'legs' if style != 'shorts' else 'skin')
        if style == 'shorts':
            c.rect(12, 23, 20, 25, 'legs')
        if style == 'skirt':
            c.poly([(11, 21), (21, 21), (23, 26), (9, 26)], 'legs')
            c.rect(12, 27, 15, 28, 'skin')
            c.rect(17, 27, 20, 28, 'skin')
    c.rect(11, 29, 15, 30, 'shoes')
    c.rect(17, 29, 21, 30, 'shoes')

    # torso and arms
    c.poly([(11, 15 + y0), (21, 15 + y0), (22, 23 + y0), (10, 23 + y0)], 'top')
    c.rect(8, 16 + y0, 10, 22 + y0, 'top')
    c.rect(22, 16 + y0, 24, 22 + y0, 'top')
    c.rect(8, 23 + y0, 10, 24 + y0, 'skin')
    c.rect(22, 23 + y0, 24, 24 + y0, 'skin')
    if t.get('armor'):
        c.rect(10, 15 + y0, 22, 16 + y0, 'accent')
        c.rect(8, 15 + y0, 10, 17 + y0, 'accent')
        c.rect(22, 15 + y0, 24, 17 + y0, 'accent')
    if t.get('accent') and not t.get('armor'):
        c.rect(15, 17 + y0, 17, 19 + y0, 'accent')   # badge / clasp
    if t.get('scarf'):
        c.rect(11, 14 + y0, 21, 16 + y0, 'scarf')
        c.rect(18, 16 + y0, 20, 19 + y0, 'scarf')

    # head
    c.ellipse(16, 9.5 + y0, 5.6, 5.4, 'skin')
    hs = t['hair_style']
    if t.get('hood'):
        c.rect(10, 4 + y0, 22, 6 + y0, 'hood')
    elif hs == 'spiky':
        c.poly([(9, 9 + y0), (10, 2 + y0), (13, 4 + y0), (15, 0 + y0), (17, 3 + y0), (20, 0 + y0), (21, 4 + y0),
                (24, 3 + y0), (23, 9 + y0), (20, 6 + y0), (12, 6 + y0)], 'hair')
    else:
        c.ellipse(16, 6 + y0, 6.4, 3.4, 'hair')
        c.rect(10, 6 + y0, 11, 10 + y0, 'hair')
        c.rect(21, 6 + y0, 22, 10 + y0, 'hair')
    if hs == 'ponytail':
        c.ellipse(24, 9 + y0, 2.2, 3.4, 'hair')
        c.rect(22, 6 + y0, 23, 8 + y0, 'hair')
    if t.get('beard'):
        c.ellipse(16, 14 + y0, 3.8, 1.9, 'hair')
        c.rect(13, 12 + y0, 13, 13 + y0, 'hair')
        c.rect(19, 12 + y0, 19, 13 + y0, 'hair')

    # face
    c.rect(13, 10 + y0, 13, 11 + y0, 'eye')
    c.rect(19, 10 + y0, 19, 11 + y0, 'eye')
    if t.get('glasses'):
        c.rect(12, 10 + y0, 14, 10 + y0, 'eye')
        c.rect(18, 10 + y0, 20, 10 + y0, 'eye')
        c.rect(15, 10 + y0, 17, 10 + y0, 'eye')
    if not t.get('beard'):
        c.rect(15, 13 + y0, 17, 13 + y0, 'mouth')

    # hats
    hat = t.get('hat')
    if hat == 'cap':
        c.ellipse(16, 6 + y0, 6.2, 3.4, 'hat')
        c.rect(10, 6 + y0, 25, 7 + y0, 'hat')
    elif hat == 'beanie':
        c.ellipse(16, 6 + y0, 6.4, 4.4, 'hat')
        c.rect(10, 6 + y0, 22, 7 + y0, 'hat_l')
        c.ellipse(16, 1.5 + y0, 1.6, 1.6, 'hat_l')
    elif hat == 'brim':
        c.ellipse(16, 5 + y0, 5, 3.4, 'hat')
        c.rect(7, 6 + y0, 25, 7 + y0, 'hat')
    elif hat == 'crown':
        c.poly([(10, 6 + y0), (10, 1 + y0), (13, 4 + y0), (16, 0 + y0), (19, 4 + y0), (22, 1 + y0),
                (22, 6 + y0)], 'hat')
        c.rect(15, 3 + y0, 17, 3 + y0, 'gem')


SHADED = ('top', 'legs', 'hair', 'hat', 'cape', 'hood', 'pack', 'skin')


def _finish(px):
    out = [row[:] for row in px]
    for y in range(H):
        for x in range(W):
            r = px[y][x]
            if r in SHADED:
                up = px[y - 1][x] if y > 0 else None
                left = px[y][x - 1] if x > 0 else None
                down = px[y + 1][x] if y < H - 1 else None
                right = px[y][x + 1] if x < W - 1 else None
                if r != 'skin' and (up is None or left is None):
                    out[y][x] = r + '_l'
                elif down is None or right is None:
                    out[y][x] = r + '_d'
    res = [row[:] for row in out]
    for y in range(H):
        for x in range(W):
            if out[y][x] is None:
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < W and 0 <= ny < H and px[ny][nx] is not None:
                        res[y][x] = 'outline'
                        break
    return res


def render_trainer(t):
    frames = []
    for bob in (0, 1):
        c = Canvas()
        _figure(c, t, bob)
        frames.append(_finish(c.px))
    return frames


def trainer_palette(t):
    skin = SKIN[t['skin']]
    base = {
        'outline': (24, 20, 32),
        'skin': skin, 'skin_d': lerp(skin, (60, 20, 20), 0.3),
        'eye': (16, 16, 24), 'mouth': (170, 60, 70),
        'shoes': (40, 36, 48), 'gem': (80, 200, 255),
        'accent': t.get('accent', (240, 208, 80)),
        'scarf': t.get('scarf', (220, 60, 60)),
    }
    for role in ('top', 'legs', 'hair', 'hat', 'cape', 'hood', 'pack'):
        col = {'top': t['top'], 'legs': t['legs'], 'hair': t['hair'], 'hat': t.get('hat_color', (200, 60, 60)),
               'cape': t.get('cape', (200, 60, 60)), 'hood': t.get('hood', (100, 60, 160)),
               'pack': t.get('backpack', (120, 90, 60))}[role]
        base[role] = col
        base[role + '_l'] = lerp(col, (255, 255, 255), 0.3)
        base[role + '_d'] = lerp(col, (0, 0, 0), 0.3)
    return base
