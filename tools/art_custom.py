# Hand-written creature designs (plan='custom' in tools/roster.py).
#
# Each function draws one species on the 32x32 canvas with palette roles (body, belly, accent,
# accent2, accent3, black, white, mouth, shadow); art_creatures then shades and outlines it.
# Creatures face left. Feet rest on GROUND (y = 30). See docs/sprite_style_guide.md.

import math

from art_creatures import GROUND, eyes, flame, leaf, mouth, sparkle

CUSTOM = {}


def design(key):
    def reg(fn):
        CUSTOM[key] = fn
        return fn
    return reg


# ---------------------------------------------------------------- helpers

def oval(c, cx, cy, rx, ry, angle, role):
    """Ellipse rotated by angle (radians)."""
    ca, sa = math.cos(angle), math.sin(angle)
    r = int(max(rx, ry)) + 2
    for y in range(int(cy) - r, int(cy) + r + 1):
        for x in range(int(cx) - r, int(cx) + r + 1):
            dx = x + 0.5 - cx; dy = y + 0.5 - cy
            u = (dx * ca + dy * sa) / max(rx, 0.1)
            v = (-dx * sa + dy * ca) / max(ry, 0.1)
            if u * u + v * v <= 1.0:
                c.set(x, y, role)


def ring(c, cx, cy, rx, ry, role, thick=1.0):
    for y in range(int(cy - ry) - 2, int(cy + ry) + 3):
        for x in range(int(cx - rx) - 2, int(cx + rx) + 3):
            dx = (x + 0.5 - cx); dy = (y + 0.5 - cy)
            d_out = (dx / (rx + thick / 2)) ** 2 + (dy / (ry + thick / 2)) ** 2
            d_in = (dx / max(rx - thick / 2, 0.1)) ** 2 + (dy / max(ry - thick / 2, 0.1)) ** 2
            if d_out <= 1.0 and d_in > 1.0:
                c.set(x, y, role)


def feather_wing(c, x, y, angle, length, feathers=3, spread=0.35, width=0.5, role='accent', inner=None):
    """A fan of leaf-shaped feathers from (x, y), centred on angle (radians, 0 = right, -pi/2 = up)."""
    for i in range(feathers):
        t = (i - (feathers - 1) / 2) if feathers > 1 else 0
        a = angle + t * spread
        l = length * (1 - abs(t) * 0.18)
        leaf(c, x, y, math.cos(a), math.sin(a), l, role)
        if inner:
            leaf(c, x, y, math.cos(a), math.sin(a), l * 0.55, inner)


def blade(c, x, y, angle, length, half_width, role, rachis=None, tip_width=0.0):
    """A tapered feather / blade from (x, y) along angle; widest at 40% of its length."""
    ux, uy = math.cos(angle), math.sin(angle)
    px, py = -uy, ux
    pts_l, pts_r = [], []
    for i in range(11):
        t = i / 10
        w = half_width * (math.sin(min(t / 0.4, 1) * math.pi / 2) if t < 0.4 else (1 - (t - 0.4) / 0.6) * (1 - tip_width) + tip_width)
        cx, cy = x + ux * length * t, y + uy * length * t
        pts_l.append((cx + px * w, cy + py * w))
        pts_r.append((cx - px * w, cy - py * w))
    c.poly(pts_l + pts_r[::-1], role)
    if rachis:
        c.line(x + ux * 2, y + uy * 2, x + ux * length * 0.75, y + uy * length * 0.75, rachis)


def floor_shadow(c, cx, w):
    c.ellipse(cx, GROUND - 0.5, w, 1.2, 'shadow')


def dot_eyes(c, xs, y, role='black'):
    for x in xs:
        c.set(x, y, role)
        c.set(x, y - 1, role)


def closed_eyes(c, xs, y):
    for x in xs:
        c.set(x - 1, y, 'black'); c.set(x, y + 1, 'black'); c.set(x + 1, y, 'black')


# ================================================================ FAIRY

@design('puffkin')
def puffkin(c, f):
    """A thistledown seed: a downy parachute carrying a tiny face, wing buds just starting."""
    floor_shadow(c, 16, 4)
    # the parachute of down: a soft scalloped dome
    c.ellipse(16, 11, 8.5, 6, 'body')
    for x in (8, 12, 16, 20, 24):
        c.ellipse(x, 6.5 if x in (12, 16, 20) else 9, 2.4, 2.4, 'body')
    c.rect(5, 13, 27, 18, None)   # flat underside
    for x in (9, 13, 16, 19, 23):
        c.set(x, 13, 'body')
    for (x, y) in ((11, 7), (15, 5), (20, 6)):
        c.set(x, y, 'white')
    # the stalk
    c.rect(16, 13, 16, 16, 'belly')
    # wing buds
    oval(c, 10.5, 20, 2.8, 1.5, -0.5, 'white')
    oval(c, 21.5, 20, 2.8, 1.5, 0.5, 'white')
    # the seed with its face
    c.ellipse(16, 21, 4.5, 4, 'belly')
    dot_eyes(c, (14, 18), 21)
    c.set(13, 23, 'accent2'); c.set(19, 23, 'accent2')   # warm cheeks: the glow to come
    c.set(16, 23, 'black')


@design('seraphluff')
def seraphluff(c, f):
    """A seraph of down and light: three pairs of wings around a small radiant face, a halo above."""
    floor_shadow(c, 16, 5)
    cx = 16
    # three pairs of wings (drawn first: the robe covers their roots)
    for s_, ang_u, ang_m, ang_l in ((-1, 232, 186, 140), (1, -52, -6, 40)):
        ox = cx + s_ * 2
        blade(c, ox, 11, math.radians(ang_u), 13, 3.2, 'accent', 'accent3', 0.3)
        blade(c, ox, 14, math.radians(ang_m), 14, 3.4, 'accent', 'accent3', 0.3)
        blade(c, ox, 18, math.radians(ang_l), 11, 3.0, 'accent', 'accent3', 0.3)
    # the robe of down
    c.poly([(13, 10), (19, 10), (22, 25), (10, 25)], 'body')
    for x in (11, 14, 17, 20):
        c.ellipse(x + 0.5, 25, 1.8, 1.5, 'body')
    c.line(16, 15, 16, 24, 'accent3')
    for x in range(10, 23, 2):
        c.set(x, 26, 'accent2')          # gold trim on the hem
    c.rect(15, 13, 16, 14, 'accent2')   # the glow at its heart
    # head: a serene face in a hood of down
    c.ellipse(cx, 8, 3.8, 3.6, 'body')
    c.ellipse(cx, 8.8, 2.6, 2.6, 'belly')
    closed_eyes(c, (cx - 1, cx + 2), 8)
    # the halo
    ring(c, cx + 0.5, 2.5, 4.5, 1.4, 'accent2', 1.2)


@design('pixibell')
def pixibell(c, f):
    """A bellflower fae: the bloom is its dress, the clapper swings beneath, dragonfly wings behind."""
    floor_shadow(c, 16, 4)
    # dragonfly wings
    oval(c, 22, 9, 6.5, 2.2, -0.55, 'belly')
    oval(c, 22, 14, 5.5, 1.8, 0.35, 'belly')
    oval(c, 10, 9, 6.5, 2.2, 0.55, 'belly')
    oval(c, 10, 14, 5.5, 1.8, -0.35, 'belly')
    # the bell dress: narrow at the waist, flared scalloped hem
    c.poly([(13, 13), (19, 13), (21, 18), (24, 23), (8, 23), (11, 18)], 'accent')
    for x in (9, 13, 17, 21):
        c.ellipse(x + 1, 23, 2.2, 1.6, 'accent')
    c.rect(14, 14, 15, 21, 'accent3')    # the bloom's folds
    c.rect(18, 15, 18, 21, 'accent3')
    # legs and the clapper
    c.rect(13, 25, 13, 27, 'body'); c.rect(18, 25, 18, 27, 'body')
    c.ellipse(15.5, 27, 1.8, 1.8, 'accent2')
    # head with long pointed ears and a petal cap
    c.ellipse(16, 9, 4, 3.8, 'body')
    c.poly([(12, 8), (7, 4), (13, 6)], 'body')
    c.poly([(20, 8), (25, 4), (19, 6)], 'body')
    c.poly([(12, 7), (16, 2), (20, 7), (16, 6)], 'accent')   # petal cap
    eyes(c, 14, 17, 9, 2)
    c.set(16, 11, 'black'); c.set(17, 11, 'black'); c.set(18, 10, 'black')   # a sly half-grin
    sparkle(c, 4, 20, 'accent2')
    sparkle(c, 28, 19, 'accent2')


# ================================================================ FIRE: the candle line

def tall_flame(c, x, y, w, h, role, inner=None, lean=0.0):
    """A flame standing on (x, y): w wide, h tall, licking up to a point (lean shifts the tip)."""
    pts = []
    for i in range(13):
        t = i / 12
        a = math.pi * t
        r = w * math.sin(a) ** 0.8
        yy = y - h * (1 - math.cos(a)) / 2
        pts.append((x - r + lean * (1 - math.cos(a)) / 2, yy))
    for i in range(12, -1, -1):
        t = i / 12
        a = math.pi * t
        r = w * math.sin(a) ** 0.8
        yy = y - h * (1 - math.cos(a)) / 2
        pts.append((x + r * 0.9 + lean * (1 - math.cos(a)) / 2, yy))
    # wavy tongues on the upper half
    c.poly(pts, role)
    c.poly([(x - w * 0.9, y - h * 0.35), (x - w * 1.25, y - h * 0.75), (x - w * 0.35, y - h * 0.5)], role)
    c.poly([(x + w * 0.8, y - h * 0.4), (x + w * 1.15, y - h * 0.8), (x + w * 0.3, y - h * 0.55)], role)
    if inner:
        c.ellipse(x + lean * 0.2, y - h * 0.28, w * 0.5, h * 0.25, inner)


@design('wickit')
def wickit(c, f):
    """A little flame living on a candle stub, peeking out of it."""
    # the candle
    c.rect(11, 19, 20, 28, 'belly')
    c.rect(10, 28, 21, 29, 'belly')
    c.ellipse(15.5, 19, 5, 1.6, 'belly')
    for (x, y0, y1) in ((11, 20, 24), (15, 20, 22), (19, 20, 26)):   # wax drips
        c.rect(x, y0, x, y1, 'white')
    c.rect(15, 16, 16, 18, 'black')   # the wick
    # the flame (it is the creature)
    c.poly([(10, 18.5), (9.5, 14), (11.5, 11), (12.5, 13), (13.5, 8), (16, 3), (17.5, 8), (19.5, 10), (21.5, 14), (21, 18.5)],
           'accent')
    c.ellipse(15.8, 14.5, 3.4, 3.2, 'accent2')
    dot_eyes(c, (14, 17), 14)
    c.set(15, 16, 'black'); c.set(16, 16, 'black')


@design('lanternix')
def lanternix(c, f):
    """A lantern with a flame for a soul: eyes glow through its panes, it swings from its own hook."""
    floor_shadow(c, 15, 5)
    # the hook it hangs from (and swings by)
    c.line(16, 6, 16, 3, 'body', 2)
    c.line(16, 3, 19, 1, 'body', 1)
    c.set(20, 2, 'body'); c.set(20, 3, 'body')
    # cap and base
    c.poly([(10, 9), (22, 9), (19, 5), (13, 5)], 'body')
    c.rect(10, 23, 22, 25, 'body')
    c.poly([(12, 25), (20, 25), (18, 27), (14, 27)], 'body')
    # the glowing panes and their iron frame
    c.rect(11, 10, 21, 22, 'accent2')
    c.rect(11, 10, 11, 22, 'body'); c.rect(21, 10, 21, 22, 'body')
    c.rect(16, 10, 16, 13, 'body'); c.rect(16, 20, 16, 22, 'body')
    # the flame inside, and its face
    tall_flame(c, 16, 22, 3.6, 11, 'accent', None)
    c.ellipse(16, 18, 2.6, 2.4, 'accent2')
    eyes(c, 14, 17, 16, 2, fierce=True)
    c.set(15, 19, 'black'); c.set(16, 19, 'black'); c.set(17, 18, 'black')   # a sly grin
    # stray sparks
    c.set(7, 14, 'accent2'); c.set(25, 18, 'accent2'); c.set(24, 8, 'accent')


@design('pyrowisp')
def pyrowisp(c, f):
    """The wisp king: a towering flame with a smouldering face, a burning crown and stolen lights in orbit."""
    floor_shadow(c, 16, 6)
    # the body of fire: three tongues, the middle one tallest
    c.poly([(9, 29), (5, 23), (5, 17), (8, 12), (6, 5), (11, 9), (13, 4), (15.5, -0.5), (18, 6), (20, 9), (25.5, 2.5),
            (24, 11), (27, 17), (26.5, 23), (23, 29)], 'body')
    c.poly([(11, 29), (8.5, 23), (9, 18), (11, 14), (10.5, 10), (13, 12.5), (15.5, 6), (17.5, 11.5), (20.5, 9.5),
            (20.5, 15), (23, 19), (22.5, 24), (20.5, 29)], 'accent')
    # the smouldering face: a hollow of embers and two burning eyes
    c.ellipse(15.5, 21, 4.6, 1.9, 'accent3')
    c.rect(12, 21, 14, 21, 'accent2'); c.rect(17, 21, 19, 21, 'accent2')
    c.set(12, 20, 'accent2'); c.set(19, 20, 'accent2')
    # the crown, dark-rimmed so it stands out of the fire
    c.rect(10, 14, 21, 17, 'accent3')
    for x in (11, 15.5, 20):
        c.poly([(x - 2.2, 15), (x + 2.2, 15), (x, 9.5)], 'accent3')
    c.rect(11, 15, 20, 16, 'belly')
    for x in (11, 15.5, 20):
        c.poly([(x - 1.3, 15.2), (x + 1.3, 15.2), (x, 11.2)], 'belly')
    c.set(15, 15, 'mouth'); c.set(16, 15, 'mouth')
    # wisps in orbit: the lights that lead travellers astray
    for (x, y) in ((3, 13), (28, 9), (28, 24), (3, 26)):
        c.poly([(x - 1.6, y), (x - 1.4, y - 2), (x, y - 4.5), (x + 1.4, y - 2), (x + 1.6, y), (x, y + 1.2)], 'accent2')


# ================================================================ FIRE: the sighthound line

@design('ashpup')
def ashpup(c, f):
    """A sighthound pup that rolls in warm ash: sitting up, folded ears, an ember on its tail."""
    # tail: curls up behind, ember at the tip
    c.line(23, 26, 26, 22, 'body', 2)
    c.line(26, 22, 26, 19, 'body', 1)
    c.poly([(24.5, 19), (26, 14.5), (27.5, 19), (26, 20.5)], 'accent')
    c.set(26, 18, 'accent2')
    # haunch, chest, front legs
    c.ellipse(19.5, 25, 5, 4.5, 'body')
    c.ellipse(14, 21, 4, 5.5, 'body')
    c.ellipse(13.5, 22.5, 2.4, 3.5, 'belly')
    c.rect(11, 24, 12, 29, 'body'); c.rect(15, 25, 16, 29, 'body')
    c.rect(10, 29, 12, 29, 'body'); c.rect(14, 29, 16, 29, 'body')
    # head with a long snout and folded ears
    c.ellipse(12.5, 14, 4.8, 4.2, 'body')
    c.ellipse(7.5, 16, 3.4, 2, 'body')
    c.ellipse(8, 17, 2.4, 1.2, 'belly')
    c.poly([(14, 10), (18.5, 9), (17, 13)], 'accent3')
    c.set(4, 15, 'black'); c.set(5, 15, 'black')
    eyes(c, 11, 14, 13, 2)
    # embers in its coat
    for (x, y) in ((18, 22), (21, 24), (15, 17), (20, 27)):
        c.set(x, y, 'accent')


@design('blazehound')
def blazehound(c, f):
    """A greyhound at full gallop, faster than wildfire: a mane of flame streams back from its neck."""
    # far legs (behind the body)
    c.line(13, 20, 6, 27, 'body_d', 2)
    c.line(23, 19, 30, 23, 'body_d', 2)
    # tail with a flaming tip
    c.line(25, 15, 30, 14, 'body', 1)
    c.poly([(29, 15.5), (31.5, 11), (31.5, 15.5)], 'accent')
    # deep chest, tucked waist, hips
    c.ellipse(13, 17, 6, 4.8, 'body')
    c.poly([(14, 13), (24, 13.5), (24, 18), (16, 21)], 'body')
    c.ellipse(23, 16, 3.8, 3.4, 'body')
    c.ellipse(12, 19.5, 4, 2.2, 'belly')
    # near legs, stretched fore and aft
    c.line(11, 20, 3, 25, 'body', 2)
    c.rect(1, 25, 3, 26, 'body')
    c.line(24, 18, 28, 27, 'body', 2)
    c.rect(27, 27, 30, 28, 'body')
    # neck and a long narrow head
    c.poly([(9, 15), (13, 13), (9, 7), (5, 8)], 'body')
    c.ellipse(6, 8, 3.6, 2.6, 'body')
    c.poly([(4, 7), (-1, 9), (4, 10.5)], 'body')
    c.set(0, 8, 'black'); c.set(-0, 9, 'black')
    c.poly([(7, 6), (11, 4.5), (9.5, 8)], 'body')         # ear pinned back
    eyes(c, 5, 6, 8, 2, fierce=True)
    c.rect(1, 10, 4, 10, 'black')                          # grim mouth line
    # the mane of flame, streaming back along the spine
    for (x, y, h) in ((9, 8, 6), (12, 11, 6), (16, 12, 5), (20, 12, 4)):
        c.poly([(x - 2, y + 1), (x + 5, y - h), (x + 2, y + 1)], 'accent')
        c.poly([(x - 0.5, y + 1), (x + 3, y - h * 0.5), (x + 1.5, y + 1)], 'accent2')


# ================================================================ DARKNESS: the wolf line

@design('shadepup')
def shadepup(c, f):
    """A fluffy wolf pup crouched to pounce: huge ears, a plume of a tail, braver than it looks."""
    # plume tail, raised
    c.ellipse(26, 17, 2.6, 4.5, 'body')
    c.set(26, 13, 'belly'); c.set(27, 14, 'belly')
    # body and short legs
    c.ellipse(19, 23, 6.5, 4.2, 'body')
    c.ellipse(18, 25, 4.5, 2, 'belly')
    for x in (13, 16, 21, 24):
        c.rect(x, 25, x + 1, 29, 'body')
    # big head, short muzzle, tall ears
    c.poly([(7, 13), (8.5, 6), (12, 11)], 'body')
    c.poly([(12, 11), (15, 5), (16, 12)], 'body')
    c.poly([(8.5, 11.5), (9, 8), (10.5, 11)], 'accent')
    c.poly([(13.5, 11), (15, 8), (15.2, 11.5)], 'accent')
    c.ellipse(12, 16, 5.5, 4.8, 'body')
    c.ellipse(7, 18.5, 2.8, 2, 'belly')
    c.set(4, 18, 'black'); c.set(5, 18, 'black')
    c.set(11, 21, 'belly'); c.set(14, 21, 'belly')          # chest fluff
    eyes(c, 10, 14, 15, 3)
    c.set(7, 20, 'black'); c.set(8, 20, 'black')


@design('nightfang')
def nightfang(c, f):
    """A wolf on the prowl under a moonless sky: head low, hackles up, eyes like embers."""
    # bushy tail, low
    c.poly([(25, 18), (30.5, 20), (31, 25), (27, 23)], 'body')
    # body
    c.ellipse(18, 19, 8.5, 4.8, 'body')
    c.ellipse(17, 22, 5.5, 1.8, 'belly')
    for (x, lean) in ((11, -1), (14, 0), (21, 0), (25, 1)):
        c.line(x, 21, x + lean, 29, 'body', 2)
        c.rect(x + lean - 1, 29, x + lean + 1, 29, 'body')
    # hackles: spiked fur along the neck and back
    for (x, y, h) in ((9, 15, 4), (12, 14, 5), (15, 14, 5), (18, 14, 4), (21, 14.5, 3)):
        c.poly([(x - 1.6, y + 1), (x + 1.2, y - h), (x + 1.6, y + 1)], 'body')
    # head held low
    c.ellipse(7, 20, 4.6, 3.8, 'body')
    c.poly([(4, 19), (-0.5, 21), (0, 23), (5, 23)], 'body')
    c.set(0, 21, 'black')
    c.poly([(8, 17), (12, 13), (11, 18)], 'body')          # ear laid back
    c.rect(5, 19, 7, 19, 'accent'); c.set(4, 18, 'black'); c.set(8, 18, 'black')   # ember eyes
    c.set(2, 23, 'white'); c.set(4, 23, 'white')            # fangs
    # a crescent moon on its shoulder
    for (x, y) in ((16, 17), (16, 18), (17, 19), (18, 19), (15, 16)):
        c.set(x, y, 'accent2')


@design('eclipsor')
def eclipsor(c, f):
    """When it howls the moon dims: a great wolf sits beneath an eclipsed moon, muzzle raised to it."""
    # the eclipse: a black disc in a violet corona, behind the wolf
    c.ellipse(23, 9, 7, 7, 'accent')
    for a in range(8):
        ang = a * math.pi / 4 + 0.39
        c.line(23 + math.cos(ang) * 6, 9 + math.sin(ang) * 6, 23 + math.cos(ang) * 8.6, 9 + math.sin(ang) * 8.6, 'accent2')
    c.ellipse(23, 9, 5.2, 5.2, 'black')
    # sitting: big haunch behind, tail sweeping along the ground
    c.poly([(22, 27), (30.5, 25), (31, 29), (22, 29.5)], 'body')
    c.ellipse(20, 23, 6, 6.5, 'body')
    c.rect(17, 28, 24, 29, 'body')
    # upright chest and straight front legs
    c.poly([(9, 14), (16, 12), (19, 22), (16, 27), (10, 27)], 'body')
    c.rect(10, 22, 12, 29, 'body'); c.rect(14, 22, 16, 29, 'body')
    c.rect(9, 29, 12, 29, 'body'); c.rect(13, 29, 16, 29, 'body')
    # shaggy ruff: spikes of fur around the neck
    for (x, y, dx, dy) in ((8, 18, -3.5, 1.5), (8, 14, -3.5, -1), (16, 12, 3, -2), (17.5, 16, 3.5, 0)):
        c.poly([(x, y - 1.5), (x, y + 1.5), (x + dx, y + dy)], 'body')
    c.ellipse(11.5, 19, 2.6, 4, 'belly')                      # pale chest ruff
    # head raised at an angle, muzzle to the moon, jaws open in the howl
    c.ellipse(12, 9.5, 3.8, 3.6, 'body')
    oval(c, 8.5, 9.5, 4.2, 1.6, -2.75, 'belly')                        # pale lower jaw, dropped open
    oval(c, 8, 6.5, 5, 2.1, -2.45, 'body')                             # long upper muzzle to the sky
    c.set(4, 3, 'black')                                               # nose
    c.poly([(12.5, 7), (15, 1), (16, 7.5)], 'body')                   # tall ear
    c.set(14.5, 5, 'accent')
    c.rect(10, 8, 11, 8, 'accent2')                                   # a glowing eye
    c.line(13, 23, 13, 29, 'body_d')                                  # gap between the forelegs
    # crescent mark on the haunch
    for (x, y) in ((21, 20), (21, 21), (22, 22), (23, 22), (21, 19)):
        c.set(x, y, 'accent2')


# ================================================================ METAL: the mastiff line

def rivets(c, pts, role='accent'):
    for (x, y) in pts:
        c.set(x, y, role)


@design('rivetpup')
def rivetpup(c, f):
    """A bulldog pup bolted together from scrap: square jaw, a riveted collar, a hex-nut tail."""
    c.ellipse(26, 21, 2, 2, 'accent')                          # hex-nut tail
    c.set(26, 21, 'black')
    c.ellipse(19, 23, 6.5, 4.5, 'body')
    c.ellipse(18, 26, 4.5, 1.5, 'belly')
    c.rect(12, 25, 14, 29, 'body'); c.rect(22, 25, 24, 29, 'body')
    c.rect(11, 29, 14, 29, 'body'); c.rect(21, 29, 24, 29, 'body')
    # big square head with jowls
    c.rect(5, 13, 15, 22, 'body')
    c.ellipse(10, 13, 5, 2, 'body')
    c.poly([(5, 13), (7, 9), (9, 13)], 'body'); c.poly([(12, 13), (14, 9), (15, 13)], 'body')   # small ears
    c.rect(4, 18, 11, 22, 'belly')                             # jowls
    c.set(4, 17, 'black'); c.set(5, 17, 'black')               # nose
    c.set(6, 18, 'white'); c.set(9, 18, 'white')               # underbite
    eyes(c, 7, 11, 15, 2)
    # collar with rivets
    c.rect(13, 19, 16, 24, 'accent3')
    rivets(c, ((14, 20), (14, 23), (15, 21.5)))
    rivets(c, ((18, 21), (22, 22)), 'belly')                   # rivets in its hide


@design('bolthound')
def bolthound(c, f):
    """A scrapyard guard: a plated bulldog with steel spines that bristle at strangers."""
    c.line(26, 20, 29, 16, 'body', 2)                          # bolt tail
    c.rect(28, 14, 30, 16, 'accent')
    # back spines
    for x in (13, 16.5, 20, 23.5):
        c.poly([(x - 1.6, 17), (x + 1.6, 17), (x + 0.8, 11)], 'belly')
    c.ellipse(19, 21, 8, 5.5, 'body')
    c.ellipse(18, 25, 5.5, 1.6, 'belly')
    c.line(15, 16, 16, 26, 'accent3'); c.line(21, 16, 22, 26, 'accent3')   # plate seams
    for x in (11, 15, 22, 25):
        c.rect(x, 24, x + 2, 29, 'body')
        c.rect(x - 1, 29, x + 2, 29, 'body')
    # head: broad, low, jowly
    c.rect(3, 13, 13, 22, 'body')
    c.ellipse(8, 13, 5, 2, 'body')
    c.poly([(4, 13), (5, 9), (8, 13)], 'body'); c.poly([(10, 13), (12, 9), (13, 13)], 'body')
    c.rect(2, 18, 9, 22, 'belly')
    c.set(2, 17, 'black'); c.set(3, 17, 'black')
    c.set(3, 18, 'white'); c.set(7, 18, 'white')
    eyes(c, 5, 9, 15, 2, fierce=True)
    # spiked collar
    c.rect(11, 17, 14, 24, 'accent3')
    for y in (17, 20.5, 24):
        c.poly([(13.5, y - 1), (13.5, y + 1), (16, y)], 'accent')


@design('titanhound')
def titanhound(c, f):
    """A war mastiff in full armour: massive plated shoulders, a helm with a visor, never leaves its post."""
    # hindquarters, smaller, behind
    c.ellipse(25, 21, 5, 5, 'body')
    c.rect(24, 24, 27, 29, 'body'); c.rect(23, 29, 27, 29, 'body')
    c.line(29, 19, 31, 15, 'body', 2)
    # massive armoured shoulders
    c.ellipse(15, 18, 9.5, 8.5, 'body')
    for (cx_, cy_, r) in ((15, 13, 8), (15, 17, 8.5), (15, 21, 8)):  # overlapping plate seams
        for a in range(-60, 61, 6):
            ang = math.radians(a)
            c.set(cx_ + math.sin(ang) * r * 0.9, cy_ - math.cos(ang) * 2 + 3, 'accent3')
    for x in (10, 15, 20):                                    # crest spikes
        c.poly([(x - 2, 11), (x + 2, 11), (x + 0.5, 4.5)], 'belly')
    c.rect(9, 24, 13, 29, 'body'); c.rect(17, 24, 21, 29, 'body')   # pillar legs
    c.rect(8, 29, 13, 29, 'body'); c.rect(16, 29, 21, 29, 'body')
    # head low in a helm
    c.rect(1, 15, 9, 24, 'body')
    c.ellipse(5, 15, 4, 2, 'body')
    c.rect(1, 18, 8, 19, 'black')                              # visor slit
    c.rect(2, 18, 3, 18, 'accent2')                            # an eye behind it
    c.rect(1, 22, 6, 24, 'belly')                              # jaw guard
    c.set(2, 21, 'white'); c.set(5, 21, 'white')
    c.poly([(5, 14), (8, 9), (8, 15)], 'belly')                # helm crest
    rivets(c, ((12, 15), (18, 15), (22, 18), (11, 20), (19, 21), (7, 16)), 'accent')


# ================================================================ GRASS: the vine-snake line

def tube(c, pts, r0, r1, role, step=0.25):
    """A body of circles swept along a polyline, radius tapering from r0 to r1."""
    segs = [(pts[i], pts[i + 1]) for i in range(len(pts) - 1)]
    total = sum(math.hypot(b[0] - a[0], b[1] - a[1]) for a, b in segs)
    run = 0.0
    for (a, b) in segs:
        L = math.hypot(b[0] - a[0], b[1] - a[1])
        n = max(1, int(L / step))
        for i in range(n + 1):
            t = i / n
            r = r0 + (r1 - r0) * (run + L * t) / total
            c.ellipse(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, r, r, role)
        run += L


@design('vinelet')
def vinelet(c, f):
    """A young vine that slithers: an S of a body, leaf buds down its back, a sprout it turns to the sun."""
    tube(c, [(29, 28), (24, 28), (20, 26.5), (19, 23.5), (21, 21), (22, 18), (19, 15.5), (14, 15)], 1.0, 3.0, 'body')
    tube(c, [(26, 28.6), (21, 27.6), (20.2, 25)], 0.5, 0.9, 'belly')
    for (x, y, dx, dy) in ((24, 26.5, 1, -1.2), (21.5, 20.5, 1.5, -0.4), (18, 13.5, 0.5, -1.4)):
        leaf(c, x, y, dx, dy, 2.5, 'accent')
    # head
    c.ellipse(10, 15, 4.2, 3.4, 'body')
    c.ellipse(9, 17, 3, 1.3, 'belly')
    eyes(c, 8, 11, 14, 2)
    c.line(5, 17, 3, 17, 'mouth'); c.set(2, 16, 'mouth'); c.set(2, 18, 'mouth')   # little forked tongue
    # the sprout, leaning toward the light
    c.line(10, 12, 8, 8, 'accent')
    leaf(c, 8, 8, -1.2, -0.6, 3, 'accent'); leaf(c, 8, 8, 1, -1, 2.6, 'body')


@design('creepvine')
def creepvine(c, f):
    """A thorned vine that wraps fence posts and garden stakes, blooming wherever it has a good grip."""
    floor_shadow(c, 19, 6)
    c.rect(17, 5, 21, 29, 'accent2')                              # the stake it has claimed
    c.line(18, 7, 18, 28, 'accent3')
    c.rect(16, 4, 22, 5, 'accent2')
    # coils around the stake: front bands crossing over it
    for y in (26, 19.5, 13):
        tube(c, [(13, y + 2.5), (25, y - 2.5)], 1.8, 1.8, 'body')
        for (tx, ty) in ((16, y + 2.2), (21, y - 1.4)):
            c.poly([(tx - 0.8, ty - 1), (tx + 0.8, ty - 1), (tx, ty - 3)], 'accent3')
    tube(c, [(25, 29), (28, 29)], 1.2, 0.6, 'body')
    # flowers where it grips
    for (x, y) in ((25, 21), (13, 15), (24, 9)):
        for a in range(5):
            ang = a * 2 * math.pi / 5
            c.set(x + round(math.cos(ang) * 1.3), y + round(math.sin(ang) * 1.3), 'accent')
        c.set(x, y, 'belly')
    # head leaning out from the top of the stake
    tube(c, [(16, 11), (12, 8)], 1.8, 1.8, 'body')
    c.ellipse(8.5, 8, 4.2, 3.2, 'body')
    c.ellipse(7.5, 10, 3, 1.2, 'belly')
    eyes(c, 6, 9, 7, 2, fierce=True)
    c.line(4, 10, 1, 11, 'mouth'); c.set(0, 10, 'mouth'); c.set(0, 12, 'mouth')
    c.poly([(9, 5), (12, 1), (12.5, 5.5)], 'accent3')              # a thorn crest


@design('verdanaga')
def verdanaga(c, f):
    """The jungle's guardian serpent rears up and spreads a hood of great leaves set with blossoms."""
    # roots and the coils on the ground
    for (x0, x1) in ((6, 2), (26, 31)):
        c.line(x0 + (4 if x0 < 16 else -4), 28, x1, 29, 'accent3')
    c.ellipse(16, 26.5, 11, 3.6, 'body')
    c.ellipse(19, 23, 7.5, 2.8, 'body')
    c.line(8, 27, 24, 27, 'body_d')
    # the hood: a fan of broad leaves around the raised neck
    for ang in (-165, -132, -98, -64, -30):
        a = math.radians(ang)
        leaf(c, 13 + math.cos(a) * 3, 12 + math.sin(a) * 3, math.cos(a), math.sin(a), 8, 'accent')
        c.line(13 + math.cos(a) * 4, 12 + math.sin(a) * 4, 13 + math.cos(a) * 9, 12 + math.sin(a) * 9, 'accent_d')
    for (x, y) in ((6, 8), (20, 8), (10, 4), (17, 4)):                # blossoms set in the hood
        c.set(x, y, 'accent2'); c.set(x - 1, y, 'accent2'); c.set(x + 1, y, 'accent2')
        c.set(x, y - 1, 'accent2'); c.set(x, y + 1, 'accent2'); c.set(x, y, 'white')
    # the reared neck with its pale banded front
    tube(c, [(18, 22), (15, 17), (13, 12)], 3.4, 2.8, 'body')
    tube(c, [(17, 21), (14, 16), (12.5, 13)], 1.7, 1.4, 'belly')
    for y in (15, 18):
        c.line(12, y, 17, y + 1, 'body_d')
    # head
    c.ellipse(11, 10, 3.8, 3, 'body')
    c.poly([(9, 9), (5, 11), (9, 12.5)], 'body')
    eyes(c, 9, 12, 9, 2, fierce=True)
    c.line(5, 12, 3, 13, 'mouth'); c.set(2, 12, 'mouth'); c.set(2, 14, 'mouth')


# ================================================================ GRASS: the sloth line

@design('sproutle')
def sproutle(c, f):
    """A baby sloth so slow that a seed took root in its fur. It hugs its own sprout to sleep."""
    c.ellipse(17, 23, 7, 6, 'body')
    c.rect(11, 28, 14, 29, 'body'); c.rect(20, 28, 23, 29, 'body')
    # long arms hugging the tummy, little hook claws
    c.ellipse(17, 23.5, 4, 3.5, 'belly')
    c.line(10, 21, 16, 25, 'body', 2); c.line(24, 21, 18, 25, 'body', 2)
    for x in (16, 18):
        c.set(x, 26, 'accent3')
    # round head with the pale face and the dark eye-mask of a sloth
    c.ellipse(16, 13, 7, 6, 'body')
    c.ellipse(15.5, 14, 5.5, 4, 'belly')
    c.line(11, 13, 13, 14, 'accent3', 2); c.line(20, 13, 18, 14, 'accent3', 2)
    c.set(12, 13, 'black'); c.set(19, 13, 'black')
    c.set(12, 12, 'white'); c.set(19, 12, 'white')
    c.rect(15, 15, 16, 15, 'black')
    c.set(14, 17, 'mouth'); c.set(17, 17, 'mouth'); c.rect(15, 18, 16, 18, 'mouth')
    # the sprout
    c.line(17, 7, 18, 3, 'accent')
    leaf(c, 18, 3, -1, -0.4, 3.2, 'accent'); leaf(c, 18, 3, 1.2, -0.5, 3, 'accent2')


@design('bloomback')
def bloomback(c, f):
    """It hangs still for so long that a garden grows on its back, and blooms whenever it is happy."""
    # long arms and legs on the ground, a slow walk
    c.ellipse(18, 19, 9, 5.5, 'body')
    c.line(11, 21, 6, 28, 'body', 3); c.line(25, 21, 27, 28, 'body', 3)
    c.line(15, 22, 13, 28, 'body', 2); c.line(21, 22, 21, 28, 'body', 2)
    for (x, d) in ((6, -1), (13, -1), (27, -1), (21, -1)):        # hooked claws
        c.line(x - 1, 29, x + 2 * d, 29, 'accent3')
    c.ellipse(17, 22, 6, 1.8, 'belly')
    # a garden on its back: moss and flowers
    c.ellipse(18, 14.5, 7.5, 2.4, 'accent2')
    for (x, y) in ((13, 12), (18, 11), (23, 12.5)):
        for (dx, dy) in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            c.set(x + dx, y + dy, 'accent')
        c.set(x, y, 'white')
    # head, low and dozy
    c.ellipse(8, 17, 5, 4.4, 'body')
    c.ellipse(7, 18, 3.6, 3, 'belly')
    c.line(4, 17, 6, 18, 'accent3', 2); c.line(10, 17, 9, 18, 'accent3', 1)
    c.set(5, 17, 'black'); c.set(9, 17, 'black')
    c.rect(6, 19, 7, 19, 'black')
    c.rect(5, 21, 7, 21, 'mouth')


@design('thornoak')
def thornoak(c, f):
    """An ancient ground sloth that stands like a tree. Branches grow from its shoulders, and birds nest in them."""
    # branches rising from the shoulders, crowned with leaves
    for (x0, y0, x1, y1) in ((10, 13, 4, 5), (20, 13, 27, 5), (16, 11, 18, 3)):
        c.line(x0, y0, x1, y1, 'accent3', 2)
    for (x, y, r) in ((4, 4, 3.6), (27, 4, 3.8), (17.5, 2.5, 3.4), (23, 2, 2.4)):
        c.ellipse(x, y, r, r * 0.8, 'accent')
    for (x, y) in ((3, 3), (26, 3), (17, 1)):
        c.set(x, y, 'accent_l'); c.set(x + 1, y, 'accent_l')
    c.rect(25, 7, 29, 8, 'accent3')                               # a nest in the fork
    c.ellipse(27, 6, 1.6, 1.2, 'accent2'); c.set(25, 6, 'mouth')  # and a bird in the nest
    # tail as a third foot
    c.poly([(22, 24), (30, 28), (30, 29.5), (21, 29.5)], 'body')
    # tall standing body with a pale chest
    c.ellipse(16, 20, 7.5, 9.5, 'body')
    c.ellipse(15, 22, 4, 6, 'belly')
    c.rect(10, 26, 14, 29, 'body'); c.rect(18, 26, 22, 29, 'body')
    # moss mantle across the shoulders, hanging in strands
    c.ellipse(16, 13.5, 9, 2.6, 'accent')
    for x in (8, 11, 21, 24):
        c.line(x, 14, x, 16 + (x % 2), 'accent')
    # arms hanging, with long curved claws
    c.line(8, 14, 6, 22, 'body', 3)
    c.line(24, 14, 26, 22, 'body', 3)
    for (x, d) in ((6, -1), (26, 1)):
        for k in (-1, 1):
            c.line(x + k, 23, x + k, 25, 'white'); c.set(x + k + d, 26, 'white')
    # head: small, pale-faced, wise, in front of the mantle
    c.ellipse(15, 9.5, 4.4, 3.8, 'body')
    c.ellipse(14, 10.5, 3.4, 2.6, 'belly')
    c.line(11, 9, 13, 10, 'accent3', 2); c.line(17, 9, 16, 10, 'accent3', 1)
    c.set(12, 9, 'black'); c.set(16, 9, 'black')
    c.rect(13, 11, 14, 11, 'black')


# ================================================================ WATER: the storm-bird line

@design('drizzlet')
def drizzlet(c, f):
    """A duckling that only comes out in the rain, wearing a little cloud like a cap."""
    floor_shadow(c, 16, 6)
    c.ellipse(18, 22, 7, 5.5, 'body')                         # round body
    c.poly([(24, 19), (28.5, 16), (27, 21)], 'body')          # tail flick
    c.ellipse(19, 21.5, 4, 2.6, 'accent')                     # wing
    c.ellipse(16, 24.5, 4.5, 2, 'belly')
    c.rect(13, 27, 15, 29, 'accent2'); c.rect(19, 27, 21, 29, 'accent2')
    c.rect(12, 29, 16, 29, 'accent2'); c.rect(18, 29, 22, 29, 'accent2')
    c.ellipse(12, 14, 5.5, 5, 'body')                         # head
    c.poly([(8, 14.5), (2.5, 15), (2.5, 17), (8, 17.5)], 'accent2')    # flat bill
    eyes(c, 10, 13, 13, 2)
    # the rain cap: a small cloud with drops falling from it
    for (x, y, r) in ((10, 7, 2.4), (13.5, 6, 3), (17, 7.5, 2.2)):
        c.ellipse(x, y, r, r * 0.8, 'accent3')
    for (x, y) in ((19, 11), (21, 14)):
        c.set(x, y, 'accent'); c.set(x, y + 1, 'accent')


@design('rainwing')
def rainwing(c, f):
    """A storm petrel that walks on the waves: wings swept high, feet pattering across the crest."""
    # the wave it skims
    c.poly([(-1, 30), (3, 24), (9, 22.5), (13, 25), (17, 29), (27, 30)], 'accent')
    c.poly([(4, 24), (9, 22.5), (12, 24.5), (8, 24)], 'belly')
    c.ellipse(15, 16, 6.5, 3.4, 'body')                       # sleek body, angled
    c.ellipse(14, 17.5, 4.5, 1.6, 'belly')
    c.poly([(19, 15), (29, 13), (31, 15), (21, 18)], 'body')  # forked tail
    c.poly([(26, 15.5), (31, 18), (25, 17)], 'body')
    # wings raised in a V
    c.poly([(12, 14), (5, 3), (9, 2.5), (17, 13)], 'body')
    c.line(13, 13.5, 18, 13.5, 'body_d')
    c.poly([(16, 14), (22, 1), (25, 2), (20, 14)], 'body')
    c.line(7, 4, 12, 12, 'belly')
    # head and hooked bill
    c.ellipse(9, 15, 3.6, 3, 'body')
    c.poly([(6, 14.5), (2, 15.5), (2, 17), (6, 16.5)], 'accent2')
    c.set(2, 17, 'accent2')
    eyes(c, 8, 8, 14, 1, single=True)
    # feet pattering on the water
    c.line(12, 19, 10, 22, 'accent2'); c.line(15, 19, 14, 22, 'accent2')


@design('monsoar')
def monsoar(c, f):
    """A storm albatross whose wingspan darkens the sea. Where it glides, the monsoon follows."""
    # the storm behind it: a cloud bank with rain
    for (x, y, r) in ((5, 26, 3.5), (11, 24, 4.5), (18, 25, 4), (25, 23.5, 4.5), (29, 27, 3)):
        c.ellipse(x, y, r, r * 0.8, 'accent')
    c.rect(3, 27, 30, 29, 'accent')
    # immense wings, spread wall to wall
    c.poly([(13, 13), (0, 9), (-1, 12), (4, 13), (1, 15), (8, 15), (6, 17), (14, 17)], 'body')
    c.poly([(18, 13), (31, 6), (32, 9), (28, 11), (31, 13), (25, 14), (27, 16), (18, 17)], 'body')
    c.line(1, 11, 12, 14, 'belly'); c.line(30, 8, 19, 14, 'belly')       # leading-edge highlight
    c.poly([(-1, 12), (4, 13), (1, 15)], 'accent_d'); c.poly([(31, 13), (25, 14), (27, 16)], 'accent_d')
    # body and tail
    c.ellipse(16, 15.5, 5, 3.4, 'belly')
    c.poly([(19, 16), (24, 19), (19, 19)], 'belly')
    # head and the long hooked bill
    c.ellipse(12, 12, 3.4, 3, 'belly')
    c.poly([(10, 11.5), (3, 13), (3, 15), (10, 13.5)], 'accent2')
    c.set(3, 15, 'accent2'); c.set(3, 16, 'accent2')
    c.rect(11, 11, 12, 11, 'black')
    c.set(13, 10, 'body')                                      # a dark brow over a calm eye
    # lightning in the cloud
    c.poly([(23, 20), (21, 23), (23, 23), (21, 27), (25, 22), (23, 22), (25, 20)], 'accent2')


# ================================================================ LIGHTNING: the sheep line

def fleece(c, cx, cy, rx, ry, role, bump=1.6):
    """A woolly mass: an ellipse with a ring of bumps around its edge."""
    c.ellipse(cx, cy, rx, ry, role)
    n = max(6, int(math.pi * (rx + ry) / (bump * 1.7)))
    for i in range(n):
        a = i * 2 * math.pi / n
        c.ellipse(cx + math.cos(a) * rx, cy + math.sin(a) * ry, bump, bump, role)


@design('sparkfuzz')
def sparkfuzz(c, f):
    """A lamb whose wool builds static as it bounces. A hug from it will stand your hair on end."""
    fleece(c, 18, 19, 7.5, 5, 'body')
    for (x, y) in ((14, 18), (20, 16), (23, 21)):             # static crackling in the wool
        c.set(x, y, 'accent'); c.set(x + 1, y - 1, 'accent')
    c.rect(13, 24, 14, 29, 'accent3'); c.rect(22, 24, 23, 29, 'accent3')
    c.rect(16, 25, 17, 29, 'accent3'); c.rect(19, 25, 20, 29, 'accent3')
    # head: dark face poking out of the wool, floppy ears
    c.ellipse(9, 16, 4, 4.4, 'accent3')
    c.poly([(11, 13), (15, 15), (12, 16.5)], 'accent3')
    fleece(c, 10, 11, 3, 1.6, 'body', 1.2)                   # a woolly forelock
    eyes(c, 7, 10, 16, 2)
    c.set(6, 19, 'mouth'); c.set(7, 19, 'mouth')
    # a spark leaping off
    c.poly([(27, 9), (25, 12), (27, 12), (25.5, 15), (29, 11), (27, 11), (28.5, 9)], 'accent')


@design('stormwool')
def stormwool(c, f):
    """A ram that grazes on hilltops in a storm. Its fleece is a thundercloud, and its horns call the bolts down."""
    fleece(c, 19, 15, 8, 5, 'body', 2.8)
    for (x, y) in ((14, 13), (19, 11), (24, 13), (17, 17), (22, 17)):
        c.line(x - 1, y, x + 1, y, 'body_d')                    # thundercloud fleece
    for (x, y) in ((15, 11), (22, 9), (26, 14)):
        c.set(x, y, 'body_l'); c.set(x + 1, y, 'body_l')
    # bolts dropping out of the fleece
    c.poly([(16, 21), (14, 25), (16, 25), (14.5, 29), (18.5, 24), (16.5, 24), (18, 21)], 'accent')
    c.poly([(26, 21), (24.5, 24), (26, 24), (25, 27), (28, 23.5), (26.5, 23.5), (27.5, 21)], 'accent')
    # legs
    for x in (11, 21):
        c.rect(x, 22, x + 1, 29, 'accent3')
        c.rect(x - 1, 29, x + 1, 29, 'accent3')
    # head with curled horns
    c.ellipse(7, 15, 4.2, 4.8, 'accent3')
    c.poly([(5, 17), (2, 20), (6, 21)], 'accent3')
    ring(c, 10, 12, 3.2, 3.2, 'accent2', 1.4)
    c.set(10, 12, 'accent2'); c.set(10, 13, 'accent2')
    eyes(c, 5, 5, 14, 2, fierce=True, single=True)
    c.rect(3, 19, 4, 19, 'mouth')


# ================================================================ FIGHTING: the stone line

@design('pebbit')
def pebbit(c, f):
    """A pebble that won't be kicked: it bounces on its toes, gloves up, and tells boulders to try it."""
    floor_shadow(c, 16, 5)
    c.rect(13, 26, 14, 29, 'body'); c.rect(18, 26, 19, 29, 'body')   # stubby legs, mid-bounce
    c.ellipse(16, 20, 6, 6.5, 'body')                          # the pebble body
    c.line(19, 15, 21, 18, 'accent'); c.line(21, 18, 20, 20, 'accent')   # a chip and a crack
    c.rect(10, 13, 22, 14, 'accent2')                          # sweatband
    c.line(22, 14, 25, 16, 'accent2'); c.line(22, 14, 25, 12, 'accent2')
    eyes(c, 13, 17, 17, 2, fierce=True)
    c.rect(14, 22, 16, 22, 'mouth')
    # oversized gloves up in guard
    c.ellipse(7, 18, 3.4, 3.2, 'accent2'); c.rect(8, 21, 10, 22, 'belly')
    c.ellipse(11, 23, 3.4, 3.2, 'accent2'); c.rect(12, 26, 14, 26, 'belly')


@design('boulderon')
def boulderon(c, f):
    """A hunched boulder that has learned to walk on its knuckles. Its fists alone weigh a tonne each."""
    floor_shadow(c, 16, 12)
    # back, hunched: a big rounded boulder with moss on top
    c.ellipse(18, 15, 11, 9, 'body')
    c.ellipse(19, 7.5, 6, 2, 'accent2')
    for (a, b) in (((14, 9), (17, 13)), ((24, 10), (22, 15)), ((25, 18), (28, 20))):
        c.line(a[0], a[1], b[0], b[1], 'accent')
    # short legs
    c.rect(20, 23, 24, 29, 'body'); c.rect(25, 22, 28, 29, 'body')
    # massive arms and fists, knuckles on the ground
    c.line(9, 14, 6, 23, 'body', 4)
    c.ellipse(6, 25.5, 5, 4, 'body')
    c.line(3, 27, 3, 29, 'accent'); c.line(6, 27, 6, 29, 'accent'); c.line(9, 26, 9, 28, 'accent')
    c.line(19, 19, 16, 24, 'body', 3)
    c.ellipse(16, 26, 4, 3.5, 'body')
    c.line(14, 27, 14, 29, 'accent'); c.line(17, 27, 17, 29, 'accent')
    # head sunk into the shoulders
    c.ellipse(12, 13, 4.4, 3.6, 'body')
    c.rect(9, 11, 15, 11, 'accent')                            # heavy brow
    eyes(c, 10, 13, 12, 2, fierce=True)
    c.rect(10, 15, 13, 15, 'mouth')


# ================================================================ PSYCHIC: the orb

@design('phantorb')
def phantorb(c, f):
    """A wisp that crept inside a seer's crystal ball. Look in, and it looks back with your future."""
    floor_shadow(c, 16, 6)
    # the stand: three curled claws of dark metal
    c.poly([(9, 27), (23, 27), (21, 29.5), (11, 29.5)], 'accent3')
    for x in (10, 16, 22):
        c.line(x, 26, x + (0 if x == 16 else (-1 if x < 16 else 1)), 22, 'accent3', 1)
    # the crystal ball
    c.ellipse(16, 15, 10, 10, 'belly')
    ring(c, 16, 15, 10, 10, 'accent', 1.2)
    # the ghost swirling inside it
    c.ellipse(15, 13, 5, 4.6, 'body')
    tube(c, [(17, 16), (21, 19), (20, 22), (16, 21.5)], 3, 1, 'body')
    eyes(c, 13, 16, 12, 2, fierce=True)
    c.rect(13, 15, 16, 15, 'mouth')
    c.set(13, 16, 'white'); c.set(16, 16, 'white')
    # glass glints and a third-eye shimmer
    c.line(9, 9, 11, 7, 'white'); c.set(9, 11, 'white')
    sparkle(c, 25, 4, 'accent2'); sparkle(c, 4, 22, 'accent2')


# ================================================================ WATER: the hermit-crab line

def crab_legs(c, xs, y0, role):
    for x in xs:
        c.line(x, y0, x - 1, y0 + 3, role)
        c.set(x - 1, y0 + 4 if y0 + 4 <= 29 else 29, role)


@design('shellby')
def shellby(c, f):
    """A shy hermit crab that peeks out of a spiral shell. It trades up whenever it finds a prettier one."""
    floor_shadow(c, 17, 8)
    # the spiral shell, striped, sitting behind
    c.ellipse(20, 19, 8, 8, 'body')
    c.poly([(26, 14), (31, 8), (28, 16)], 'body')             # spire
    for r in (6.5, 4, 1.8):
        ring(c, 21 - (6.5 - r) * 0.3, 19 + (6.5 - r) * 0.2, r, r, 'belly', 0.9)
    c.rect(12, 25, 28, 26, 'body')                             # the shell's lip
    # the crab peeking out of the mouth of the shell
    c.ellipse(11, 22, 4.5, 3.6, 'accent')
    c.line(8, 19, 7, 14, 'accent'); c.line(11, 19, 11, 14, 'accent')    # eye stalks
    c.ellipse(7, 13.5, 1.4, 1.4, 'black'); c.ellipse(11, 13.5, 1.4, 1.4, 'black')
    c.set(7, 13, 'white'); c.set(11, 13, 'white')
    c.ellipse(4.5, 24, 2.4, 2, 'accent'); c.line(2, 23, 4, 24, 'accent_d')   # a small claw
    crab_legs(c, (8, 11, 14), 25, 'accent')
    c.rect(9, 23, 10, 23, 'mouth')


@design('krakshell')
def krakshell(c, f):
    """A giant crab that wears a whole reef for a shell. Fish shelter in its coral and it crushes stone in its claw."""
    floor_shadow(c, 17, 13)
    # the reef shell: a rock dome with coral, an anemone and a starfish
    c.ellipse(19, 17, 11, 8, 'body')
    c.rect(9, 21, 30, 24, 'body')
    for (x, h) in ((14, 7), (18, 9), (23, 8), (27, 6)):          # branching coral
        c.line(x, 11, x, 11 - h, 'accent2')
        c.line(x, 11 - h * 0.5, x + 2, 11 - h * 0.8, 'accent2')
        c.line(x, 11 - h * 0.3, x - 2, 11 - h * 0.6, 'accent2')
    for a in range(5):                                         # starfish
        ang = a * 2 * math.pi / 5 - math.pi / 2
        c.line(24, 17, 24 + math.cos(ang) * 2.4, 17 + math.sin(ang) * 2.4, 'white')
    c.ellipse(16, 15, 2, 1.4, 'belly')                         # anemone
    for x in (14, 15.5, 17, 18.5):
        c.line(x, 14, x - 0.5, 12, 'belly')
    # the crab beneath
    c.ellipse(13, 23, 8, 4, 'accent')
    crab_legs(c, (13, 17, 21, 25, 28), 25, 'accent')
    c.line(10, 20, 10, 15, 'accent'); c.line(13, 20, 14, 16, 'accent')
    c.ellipse(10, 14, 1.5, 1.5, 'black'); c.ellipse(14, 15, 1.5, 1.5, 'black')
    c.set(10, 13, 'white'); c.set(14, 14, 'white')
    c.rect(8, 24, 11, 24, 'mouth')
    # the big crushing claw, raised, pincers open
    c.line(7, 24, 5, 15, 'accent', 2)
    oval(c, 4.5, 10.5, 5, 3.6, -0.5, 'accent')
    c.poly([(-0.5, 8), (4, 10.5), (0.5, 12)], 'accent3')              # the pincer gap
    # small claw
    c.ellipse(9.5, 27.5, 2.6, 1.8, 'accent')


# ================================================================ METAL: the chime beetle

@design('clinkbug')
def clinkbug(c, f):
    """A beetle with a hooked horn that hangs its chimes in the wind and listens to what they say."""
    floor_shadow(c, 17, 9)
    # legs
    for x in (12, 17, 22):
        c.line(x, 24, x - 2, 29, 'accent3')
    # the domed shell with its seam
    c.ellipse(19, 20, 9, 6.5, 'body')
    c.line(19, 14, 21, 26, 'accent3')
    c.ellipse(19, 25, 8, 1.5, 'accent')
    # head and the hooked horn that carries the chimes
    c.ellipse(9, 21, 3.8, 3.4, 'accent')
    c.line(8, 18, 6, 10, 'body', 2)
    c.line(6, 10, 9, 6, 'body', 2)
    c.line(9, 6, 17, 6, 'body', 1)
    c.set(18, 7, 'body')
    for (x, ln) in ((9, 5), (12.5, 3), (16, 4)):
        c.set(x, 7, 'accent3')
        c.rect(x, 8, x + 1, 8 + ln, 'accent2')
        c.rect(x, 9 + ln, x + 1, 9 + ln, 'accent3')
    eyes(c, 7, 7, 20, 2, single=True)
    c.line(6, 23, 5, 25, 'accent3')                            # mandible
    # the sound: two little notes in the air
    for (x, y) in ((25, 7), (28, 11)):
        c.set(x, y, 'accent2'); c.set(x + 1, y - 1, 'accent2'); c.set(x + 1, y - 2, 'accent2')


# the third wave of species lives in its own module (it registers into CUSTOM)
import art_wave3  # noqa: E402,F401
