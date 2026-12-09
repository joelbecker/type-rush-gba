# Custom designs for the third wave of species (24 lines added together) and the Drakewing
# redesign. Same conventions as art_custom.py: 32x32, facing left, feet on GROUND (y = 30).

import math

from art_creatures import GROUND, eyes, flame, leaf, mouth, sparkle
from art_custom import design, oval, ring, feather_wing, blade, floor_shadow, dot_eyes, closed_eyes, tall_flame, tube


# ================================================================ DRAGON: Drakewing (redesign)

@design('drakewing')
def drakewing(c, f):
    """The wyrmlet learns to fly: a lean young wyvern riding an updraft, wings spread, tail streaming."""
    floor_shadow(c, 16, 7)
    # far wing, raised behind
    c.poly([(13, 13), (12, 4), (14, 0), (16, 5), (19, 5), (18, 9), (20, 11), (16, 14)], 'accent_d')
    # tail: a long S trailing behind and down, with the fin at its tip
    tube(c, [(20, 18), (25, 20), (28, 24), (26, 27), (22, 27)], 2.2, 0.8, 'body')
    c.poly([(22, 26), (18, 24.5), (19, 28.5)], 'accent')
    # body
    oval(c, 17, 17, 6, 3.6, -0.25, 'body')
    oval(c, 15.5, 18.8, 4.2, 1.6, -0.25, 'belly')
    # hind legs tucked, claws trailing
    c.line(18, 20, 20, 24, 'body', 2); c.line(20, 24, 18, 25, 'belly')
    # neck rising forward and the horned head
    tube(c, [(13, 16), (9, 12), (8, 8)], 2.4, 1.8, 'body')
    c.line(11, 15, 8.5, 10, 'belly')
    oval(c, 6, 7, 4, 2.4, 0.15, 'body')
    c.poly([(3, 6), (-0.5, 8), (3, 9.5)], 'body')                       # snout
    c.set(0, 7, 'black')
    c.poly([(8, 5), (13, 1), (10, 6)], 'belly'); c.poly([(6, 5), (8.5, 0.5), (8, 5.5)], 'belly')   # swept horns
    eyes(c, 5, 5, 7, 2, fierce=True, single=True)
    c.line(1, 9, 4, 9, 'black')
    # near wing: a membrane wing with finger spines, swept up and back on the updraft
    c.poly([(14, 15), (18, 4), (22, -1), (24, 4), (27, 3), (26, 8), (30, 9), (25, 12), (20, 16)], 'accent')
    for (x, y) in ((22, -1), (27, 3), (30, 9)):
        c.line(17, 13, x, y, 'body_d')
    c.line(15, 15, 21, 0, 'body', 2)                                     # the wing's arm
    # back fins, the line's mark
    for (x, y) in ((14, 13), (18, 13), (22, 15)):
        c.poly([(x - 1.5, y + 1), (x + 1, y - 2.5), (x + 1.5, y + 1)], 'accent')


# ================================================================ GRASS: the orchid mantis line

def bug_leg(c, x0, y0, kx, ky, x1, role='accent3'):
    """An insect leg: up and out to a raised knee, then down to the ground."""
    c.line(x0, y0, kx, ky, role)
    c.line(kx, ky, x1, GROUND - 1, role)


def mantis_head(c, x, y, w, role='body'):
    """A mantis's triangular head, point down, with big bulging eyes on its two upper corners
    and antennae swept back."""
    c.poly([(x - w, y - 1), (x + w, y - 1), (x + 0.5, y + w * 1.1)], role)
    c.line(x - 1, y - 2, x + 3, y - 6, 'accent3'); c.line(x + 3, y - 6, x + 8, y - 7, 'accent3')
    for ex in (x - w + 0.5, x + w):
        c.ellipse(ex, y - 1.5, 1.8, 1.8, 'belly')
        c.set(ex - 0.5, y - 1.5, 'black')


@design('petalis')
def petalis(c, f):
    """A baby orchid mantis hiding among the flowers, petal arms folded as if in prayer."""
    floor_shadow(c, 17, 9)
    # abdomen, tipped up behind, wearing a petal flap
    oval(c, 22, 21, 6, 3.6, -0.45, 'body')
    oval(c, 23, 18.5, 4.5, 2.2, -0.45, 'accent')
    # walking legs with petal lobes
    bug_leg(c, 16, 22, 12, 19, 10); bug_leg(c, 19, 23, 17, 20, 16)
    bug_leg(c, 22, 22, 26, 16, 28); bug_leg(c, 25, 21, 29, 15, 31)
    c.ellipse(11, 24, 1.4, 1, 'accent'); c.ellipse(28, 22, 1.4, 1, 'accent')
    # upright thorax and the folded, petal-lobed forelegs
    c.line(15, 22, 14, 17, 'body', 3)
    c.line(14, 18, 10, 22, 'belly', 2); c.line(10, 22, 11, 17, 'belly', 2)
    oval(c, 11.5, 20.5, 2.2, 1.4, 1.1, 'accent')
    # big head with antennae
    mantis_head(c, 13, 12, 4.6)
    c.set(13, 15, 'black')
    # a flower bud on its crown (the line's mark)
    c.ellipse(13, 9, 1.5, 1.2, 'accent2')


@design('mantibloom')
def mantibloom(c, f):
    """The bloom opens into blades: a mantis rearing up, petal scythes raised and ready."""
    floor_shadow(c, 18, 10)
    # abdomen with petal lobes along its back
    oval(c, 23, 21, 7, 3.6, -0.35, 'body')
    for (x, y) in ((20, 17.5), (24, 16.5), (28, 16)):
        oval(c, x, y, 2.6, 1.5, -0.6, 'accent')
    # four walking legs, petal lobed
    bug_leg(c, 16, 22, 11, 18, 9); bug_leg(c, 19, 23, 17, 19, 16)
    bug_leg(c, 23, 22, 27, 14, 29); bug_leg(c, 26, 21, 30, 13, 31)
    c.ellipse(10, 23, 1.6, 1, 'accent'); c.ellipse(29, 21, 1.6, 1, 'accent')
    # thorax rising forward
    tube(c, [(17, 21), (14, 15), (12, 11)], 2.2, 1.6, 'body')
    # raised scythes: upper arm forward, the petal blade folded back down in front of the chest
    c.line(13, 14, 7, 11, 'belly', 2)
    c.line(7, 11, 6, 6, 'belly', 2)
    blade(c, 6, 6, 1.35, 10, 2.4, 'accent', rachis='accent3')
    # head
    mantis_head(c, 11, 8, 4)
    c.ellipse(11, 5.5, 1.3, 1, 'accent2')


@design('orchimantis')
def orchimantis(c, f):
    """An orchid that hunts: its wings open behind it into a great flower, scythes wide in a strike."""
    floor_shadow(c, 17, 12)
    # the orchid: wing petals fanned out behind the body
    for (a, l, w) in ((-2.3, 13, 4.5), (-1.3, 13, 4.5), (-0.4, 13, 4.2), (0.5, 10, 4)):
        blade(c, 19, 14, a, l, w, 'accent')
    for a in (-2.3, -1.3, -0.4, 0.5):
        c.line(19, 14, 19 + math.cos(a) * 8, 14 + math.sin(a) * 8, 'belly')
    c.ellipse(19, 14, 3, 3, 'accent2')                                  # the orchid's golden heart
    # abdomen, curling up behind
    oval(c, 23, 22, 6, 3.2, -0.5, 'body')
    # walking legs
    bug_leg(c, 15, 23, 10, 19, 8); bug_leg(c, 18, 24, 16, 20, 15)
    bug_leg(c, 22, 23, 26, 18, 28); bug_leg(c, 25, 22, 30, 17, 31)
    for (x, y) in ((9, 24), (28, 23)):
        c.ellipse(x, y, 1.8, 1.1, 'accent')
    # thorax and head
    tube(c, [(17, 22), (13, 15), (11, 10)], 2.3, 1.6, 'body')
    c.line(15, 22, 12, 14, 'belly')
    # scythes thrown wide: one up and forward, one low
    c.line(12, 13, 4, 9, 'body', 2); blade(c, 4, 9, -1.2, 9, 2, 'belly', rachis='accent3')
    c.line(13, 16, 6, 19, 'body', 2); blade(c, 6, 19, -2.3, 7, 1.8, 'belly', rachis='accent3')
    mantis_head(c, 10, 8, 3.4)


# ================================================================ GRASS: the pitcher plant line

@design('pitchling')
def pitchling(c, f):
    """A little pitcher plant on leaf feet, its lid flipped open in hope of something sweet."""
    floor_shadow(c, 16, 7)
    # leaf feet, and a curling tendril it holds things with
    leaf(c, 14, 28, -5, 1, 6, 'accent3'); leaf(c, 18, 28, 5, 1, 6, 'accent3')
    tube(c, [(21, 19), (25, 17), (26, 13), (24, 12)], 1, 0.7, 'body')
    # the pitcher: round bulb, narrow waist, flared rim
    c.ellipse(16, 23, 5.5, 4.8, 'body')
    c.poly([(13, 13), (19, 13), (19, 19), (13, 19)], 'body')
    c.poly([(11, 11), (21, 11), (19, 14), (13, 14)], 'body')
    for (x, y) in ((12, 22), (19, 25), (14, 26), (20, 21), (17, 16)):
        c.set(x, y, 'accent')                                        # red speckles
    # the rim (peristome) and the dark mouth
    c.ellipse(16, 10.5, 5.5, 2, 'accent')
    c.ellipse(16, 10.5, 3.6, 1, 'accent3')
    # the lid, flipped up behind
    oval(c, 19.5, 5, 4, 1.8, -0.5, 'accent')
    c.line(19, 9, 20, 7, 'body')
    # face on the bulb, a nectar drop on the lip
    eyes(c, 13, 18, 22, 2)
    c.rect(15, 25, 16, 25, 'black')
    c.set(11, 12, 'accent2'); c.set(11, 13, 'accent2')


@design('nepentrap')
def nepentrap(c, f):
    """A pitcher grown into a maw: its great lid opens like a jaw, and smaller pitchers hang from its vines."""
    floor_shadow(c, 16, 13)
    # root feet
    for (x0, x1) in ((11, 7), (15, 14), (20, 22), (23, 28)):
        c.line(x0, 25, x1, 29, 'accent3', 2)
    # vine arms, each holding a small pitcher
    tube(c, [(22, 15), (27, 12), (29, 16)], 1.2, 0.8, 'body')
    c.ellipse(29, 20, 2.2, 3, 'accent'); c.rect(27, 16, 31, 17, 'accent3')
    tube(c, [(9, 18), (4, 19), (3, 23)], 1.2, 0.8, 'body')
    c.ellipse(3, 26, 2, 2.6, 'accent'); c.rect(1, 23, 5, 23, 'accent3')
    # the great pitcher, tilted forward so its mouth faces the foe
    oval(c, 16, 18, 8.5, 8, -0.2, 'body')
    for x in (12, 16, 20):
        c.line(x, 12, x + 1, 26, 'body_d')
    for (x, y) in ((12, 22), (19, 24), (15, 26), (21, 18), (10, 17), (17, 20)):
        c.set(x, y, 'accent')
    # the mouth: a red ribbed rim with teeth, and the lid raised like an upper jaw
    oval(c, 10, 10, 7, 3.4, -0.6, 'accent')
    oval(c, 10, 10, 5, 2, -0.6, 'accent3')
    for (x, y) in ((6, 13), (8, 14), (11, 12.5), (14, 10)):
        c.set(x, y, 'white')
    oval(c, 15, 3, 6, 2.6, -0.25, 'accent')
    c.line(16, 6, 17, 9, 'body', 2)
    # eyes beneath the lid, nectar dripping from the lip
    eyes(c, 18, 21, 9, 2, fierce=True)
    c.line(4, 13, 4, 16, 'accent2')


# ================================================================ FIRE: the kiln mole line

@design('kilnmole')
def kilnmole(c, f):
    """A mole that carries its own little kiln on its back, digging warm tunnels under volcanoes."""
    floor_shadow(c, 16, 11)
    # body low to the ground, stubby tail
    c.ellipse(18, 23, 9, 5.5, 'body')
    c.line(27, 25, 30, 26, 'body')
    # the brick kiln on its back, with a glowing arched mouth and a chimney
    c.poly([(13, 19), (14, 12), (22, 11), (24, 19)], 'accent3')
    c.ellipse(18, 12, 4.5, 2.5, 'accent3')
    for y in (14, 17):
        c.line(14, y, 23, y, 'body_d')
    c.ellipse(18.5, 17.5, 2.2, 2.5, 'accent'); c.rect(17, 18, 20, 19, 'accent2')
    c.rect(20, 6, 22, 10, 'accent3')
    c.set(21, 4, 'belly'); c.set(22, 3, 'belly'); c.set(20, 2, 'belly')   # smoke
    # head and pointed snout
    c.ellipse(9, 23, 5, 4, 'body')
    c.poly([(6, 22), (1, 24), (6, 26)], 'belly')
    c.set(1, 24, 'mouth'); c.set(2, 24, 'mouth')
    dot_eyes(c, (8,), 22)
    # the big digging claws, glowing at the tips
    oval(c, 7, 28, 3, 1.6, 0, 'belly')
    for x in (4, 6, 8):
        c.set(x, 29, 'accent')
    oval(c, 21, 28.5, 2.6, 1.3, 0, 'belly')


@design('forgemaw')
def forgemaw(c, f):
    """A great badger-mole with a furnace in its belly: it eats scrap and its jaws glow like a forge."""
    floor_shadow(c, 16, 14)
    # body, hunched and massive
    c.ellipse(18, 19, 11, 9, 'body')
    # twin chimneys on the shoulders, each with a flame
    for x in (17, 23):
        c.rect(x, 6, x + 2, 11, 'accent3')
        flame(c, x + 1, 6, 1.6)
    # the furnace belly: a grate of bars over the fire
    c.ellipse(16, 21, 6.5, 5.5, 'accent')
    c.ellipse(16, 22, 4, 3.5, 'accent2')
    for x in (12, 14.5, 17, 19.5):
        c.line(x, 16, x, 26, 'accent3')
    # head forward and low, jaws open with a glow inside
    c.ellipse(7, 15, 5.5, 4.5, 'body')
    c.poly([(4, 13), (-0.5, 15), (4, 17)], 'belly')
    c.rect(0, 16, 6, 18, 'accent2'); c.line(0, 16, 6, 16, 'black'); c.line(1, 19, 6, 19, 'belly')
    c.line(5, 12, 10, 12, 'belly')                                      # pale stripe
    eyes(c, 7, 7, 14, 2, fierce=True, single=True)
    # forearms and huge claws
    c.line(9, 22, 6, 27, 'body', 3)
    for x in (2, 4, 6):
        c.line(x + 2, 28, x, 29, 'accent2')
    c.rect(20, 26, 26, 28, 'body')
    for x in (20, 22, 24):
        c.set(x, 29, 'belly')


# ================================================================ FIRE: the ember moth line

@design('coalpillar')
def coalpillar(c, f):
    """A caterpillar made of lumps of coal, embers glowing between its segments as it inches along."""
    floor_shadow(c, 16, 13)
    # segments, arched in the middle of a step; each a coal lump with a glowing seam
    segs = ((27, 26, 2.8), (23, 23.5, 3.2), (18.5, 21.5, 3.5), (13.5, 22.5, 3.4))
    for (x, y, r) in segs:
        c.rect(x - 0.5, y + r - 1, x + 0.5, GROUND - 1, 'body_d')          # stubby legs
    for (x, y, r) in segs:
        c.ellipse(x, y, r + 0.8, r + 0.6, 'accent')                       # glowing seams between lumps
    for (x, y, r) in segs:
        c.ellipse(x - 0.3, y - 0.3, r, r * 0.95, 'body')
        c.set(x + 0.5, y - r * 0.4, 'accent2')
    for (a, b) in zip(segs, segs[1:]):                                   # glowing seams between lumps
        mx = (a[0] + b[0]) / 2 + 0.5
        c.line(mx, min(a[1], b[1]) - 2.5, mx, max(a[1], b[1]) + 2, 'accent')
    # head raised at the front
    c.ellipse(7, 20, 4.4, 4.2, 'body')
    c.ellipse(6, 22, 2.5, 1.5, 'belly')
    eyes(c, 5, 8, 19, 2)
    c.rect(4, 23, 6, 23, 'black')
    c.line(6, 16, 4, 13, 'body_d'); c.line(9, 16, 10, 13, 'body_d')        # feelers
    c.set(4, 12, 'accent2'); c.set(10, 12, 'accent2')
    # embers drifting up from its back
    for (x, y) in ((19, 13), (23, 15), (15, 11), (26, 18)):
        c.set(x, y, 'accent2' if x % 2 else 'accent')


@design('ashcoon')
def ashcoon(c, f):
    """A cocoon crusted in hardened ash, hanging from a charred branch; fire glows through its cracks."""
    floor_shadow(c, 16, 6)
    # the charred branch and silk thread
    c.line(4, 3, 28, 2, 'accent3', 2)
    c.line(10, 4, 8, 1, 'accent3'); c.line(23, 3, 25, 0, 'accent3')
    c.line(16, 4, 16, 6, 'belly')
    # the cocoon: a long teardrop, wrapped in bands of ash
    c.poly([(16, 6), (21, 10), (22, 18), (19, 26), (16, 28), (13, 26), (10, 18), (11, 10)], 'body')
    for y in (11, 16, 21):
        c.line(11, y + 1, 21, y - 1, 'belly')
    # cracks glowing with the fire inside
    c.poly([(18, 13), (20, 17), (17, 19), (19, 24), (16, 20), (17, 17)], 'accent')
    c.line(18, 15, 18, 21, 'accent2')
    # a face peeking out of a gap in the crust
    c.ellipse(14, 16, 2.6, 2, 'accent3')
    c.set(13, 16, 'accent2'); c.set(15, 16, 'accent2')


@design('cindermoth')
def cindermoth(c, f):
    """A great moth whose wing-beats scatter glowing dust: its wings carry ember eyes to scare off foes."""
    floor_shadow(c, 16, 8)
    # hindwings, then forewings, swept wide
    for sx in (-1, 1):
        c.poly([(16, 15), (16 + sx * 13, 18), (16 + sx * 12, 25), (16 + sx * 6, 26), (16, 19)], 'body')
        c.poly([(16, 13), (16 + sx * 9, 2), (16 + sx * 15.5, 3), (16 + sx * 15, 12), (16 + sx * 10, 17), (16, 16)], 'body')
        # pale fringe and ember eye-spots
        c.line(16 + sx * 9, 2, 16 + sx * 15.5, 3, 'belly')
        c.line(16 + sx * 15.5, 4, 16 + sx * 15, 11, 'belly')
        c.ellipse(16 + sx * 10.5, 8.5, 3, 3, 'accent')
        c.ellipse(16 + sx * 10.5, 8.5, 1.6, 1.6, 'accent2')
        c.set(16 + sx * 10.5 - 0.5, 8, 'black')
        c.ellipse(16 + sx * 9, 21.5, 2, 1.8, 'accent')
        c.line(16 + sx * 2, 15, 16 + sx * 12, 18, 'accent3')                   # the wing seam
    # furry body
    c.ellipse(16, 15, 3, 4, 'belly')
    c.ellipse(16, 22, 2.2, 4, 'body_l')
    for y in (21, 23, 25):
        c.line(14.5, y, 17.5, y, 'body_d')
    # head, feathery antennae
    c.ellipse(16, 10.5, 2.5, 2.2, 'belly')
    for sx in (-1, 1):
        c.line(16 + sx, 9, 16 + sx * 5, 3, 'accent3')
        for t in (0.4, 0.7):
            c.set(16 + sx * (1 + 4 * t) + sx, 9 - 6 * t, 'accent3')
    c.set(15, 10, 'black'); c.set(17, 10, 'black')
    # glowing dust
    for (x, y) in ((3, 27), (29, 28), (8, 29), (25, 30)):
        c.set(x, y, 'accent2')


# ================================================================ WATER: the sea horse line

@design('ripplet')
def ripplet(c, f):
    """A baby sea horse bobbing upright in a ripple, its tail curled round a sprig of kelp."""
    # the ripple it floats in
    c.ellipse(16, 28, 11, 2.2, 'accent2')
    c.ellipse(16, 28, 8, 1.1, 'belly')
    # a sprig of kelp
    c.line(23, 27, 25, 20, 'accent3'); c.line(25, 20, 24, 15, 'accent3')
    c.set(26, 18, 'accent3'); c.set(23, 17, 'accent3')
    # curled tail and a round belly
    ring(c, 21, 24, 2.6, 2.6, 'body', 2)
    c.ellipse(16, 19, 4.5, 5.5, 'body')
    c.ellipse(15, 20, 2.6, 4, 'belly')
    for y in (17, 19, 21, 23):
        c.line(13.5, y, 17, y, 'body')
    # head, bent forward, with a short snout and crest
    c.ellipse(15, 10, 4.2, 3.8, 'body')
    c.poly([(12, 10), (6, 11), (6, 13), (12, 13)], 'body')
    c.poly([(16, 6), (19, 3), (19, 7)], 'accent')
    c.poly([(19, 9), (22, 8), (20, 12)], 'accent')
    eyes(c, 14, 14, 10, 3, single=True)
    # back fin
    c.poly([(20, 14), (23, 16), (20, 20)], 'accent')


@design('seahorne')
def seahorne(c, f):
    """A sea horse that charges through the waves with a narwhal's spiral horn on its brow."""
    c.ellipse(16, 28, 12, 2, 'accent3')
    # tail coiled under
    ring(c, 22, 25, 3, 2.5, 'body', 2)
    c.line(19, 22, 21, 23, 'body', 2)
    # leaning body, chest out
    oval(c, 16, 17, 5, 7.5, 0.2, 'body')
    oval(c, 14, 18, 2.6, 5.6, 0.2, 'belly')
    for y in (14, 17, 20, 23):
        c.line(12, y, 16, y - 0.5, 'body')
    # back fins like a mane
    for (x, y) in ((20, 9), (21.5, 13), (22, 17)):
        c.poly([(x - 1, y), (x + 4, y - 1), (x, y + 3)], 'accent')
    # head and long snout
    c.ellipse(13, 8, 4, 3.6, 'body')
    c.poly([(10, 8), (3, 9), (3, 11.5), (10, 11)], 'body')
    # the spiral horn
    c.poly([(10, 4), (2, -1), (3, 0.5), (12, 7)], 'accent2')
    for (x, y) in ((4, 0.5), (6, 1.5), (8, 3), (10, 4.5)):
        c.set(x, y, 'accent3')
    eyes(c, 12, 12, 8, 2, fierce=True, single=True)


@design('hippocampa')
def hippocampa(c, f):
    """The sea's own steed: forelegs of a horse, a fish tail behind, a mane of surf on the crest of a wave."""
    # the wave it rides
    c.poly([(0, 31), (3, 25), (9, 23), (14, 24), (20, 26), (26, 23), (31, 25), (31, 31)], 'accent')
    c.line(3, 25, 9, 23, 'belly'); c.line(26, 23, 31, 25, 'belly')
    # fish tail sweeping up and back, a fin at the end
    tube(c, [(20, 20), (25, 20), (28, 16), (28, 11)], 3.2, 1.4, 'body')
    c.poly([(28, 12), (24, 5), (28, 8), (31, 4), (30, 12)], 'accent2')
    # body, rearing
    oval(c, 16, 17, 7, 5.5, -0.5, 'body')
    oval(c, 13.5, 19, 4, 3, -0.5, 'belly')
    # forelegs pawing the air, finned hooves
    c.line(12, 20, 7, 17, 'body', 2); c.line(7, 17, 6, 21, 'body', 2)
    c.line(15, 21, 11, 24, 'body', 2); c.line(11, 24, 8, 23, 'body', 2)
    c.poly([(5, 21), (3, 23), (7, 23)], 'accent2')
    # arched neck and a horse's head
    tube(c, [(15, 14), (11, 9), (8, 6)], 3, 2.4, 'body')
    oval(c, 5.5, 6.5, 4, 2.4, 0.5, 'body')
    c.set(2, 8, 'black')
    eyes(c, 7, 7, 5, 2, fierce=True, single=True)
    c.poly([(9, 3), (12, 0), (11, 4)], 'body')                                     # ear
    # mane of surf, foaming down the neck
    for (x, y) in ((11, 3), (14, 6), (16, 10), (18, 13)):
        c.poly([(x - 1, y + 1), (x + 4, y - 2.5), (x + 2, y + 2)], 'belly')
        c.set(x + 2, y - 1, 'accent2')


# ================================================================ WATER: the axolotl line

def gill_fronds(c, x, y, n, length, role='accent', spread=0.55, base=-2.3):
    """Feathery axolotl gills fanning back from (x, y)."""
    for i in range(n):
        a = base + (i - (n - 1) / 2) * spread
        x1, y1 = x + math.cos(a) * length, y + math.sin(a) * length
        c.line(x, y, x1, y1, role, 2 if length > 5 else 1)
        c.set(x1 + math.cos(a + 1.3), y1 + math.sin(a + 1.3), role)


@design('axolittle')
def axolittle(c, f):
    """A smiling baby axolotl, fronds of pink gills fluttering, lounging on the riverbed."""
    floor_shadow(c, 16, 12)
    # tail with a fin along it
    oval(c, 25, 24, 6, 2.6, -0.3, 'body')
    c.poly([(21, 22), (31, 18), (30, 23)], 'accent2')
    # long low body, four splayed legs
    c.ellipse(17, 25, 7, 3.6, 'body')
    c.ellipse(16, 27, 5, 1.3, 'belly')
    for (x, d) in ((12, -2), (21, 2)):
        c.line(x, 27, x + d, 29, 'body', 2)
    # broad flat head
    c.ellipse(9, 21, 6.5, 4.6, 'body')
    # gill fronds, three on the near side
    for a in (-1.3, -0.75, -0.2):
        x1, y1 = 13 + math.cos(a) * 6, 19 + math.sin(a) * 6
        c.line(13, 19, x1, y1, 'accent')
        c.set(x1 - 1, y1, 'accent'); c.set(x1, y1 - 1, 'accent')
        c.set((13 + x1) / 2 - 1, (19 + y1) / 2 - 1, 'accent')
    eyes(c, 6, 11, 20, 2)
    c.line(4, 23, 6, 24, 'black'); c.line(7, 24, 9, 23, 'black')               # the smile


@design('frillotl')
def frillotl(c, f):
    """Its gills have grown into a frilled ruff it flares when happy, which is always."""
    floor_shadow(c, 16, 13)
    # tail and dorsal fin
    oval(c, 25, 21, 7, 2.8, -0.5, 'body')
    c.poly([(18, 18), (24, 14), (31, 11), (30, 18), (22, 21)], 'accent2')
    # body, standing a little up on its front legs
    oval(c, 17, 22, 7.5, 4.4, -0.2, 'body')
    c.ellipse(15, 25, 5, 1.6, 'belly')
    c.line(11, 24, 10, 29, 'body', 2); c.line(21, 25, 23, 29, 'body', 2)
    for x in (8, 10, 12):
        c.set(x, 29, 'body_d')
    # head with a full frilled ruff
    c.ellipse(9, 15, 6, 4.6, 'body')
    for a in (-1.5, -0.95, -0.4, 0.15, 0.7):
        blade(c, 12, 14, a, 11, 1.8, 'accent', rachis='accent3')
    c.ellipse(9, 15, 6, 4.6, 'body')
    eyes(c, 6, 11, 14, 2)
    c.line(4, 17, 6, 18, 'black'); c.line(7, 18, 9, 17, 'black')


@design('gillamander')
def gillamander(c, f):
    """The lake's guardian: a great salamander risen on its forelegs, crowned with branching coral-like gills."""
    floor_shadow(c, 16, 14)
    # heavy tail curled along the ground, with a fin
    tube(c, [(22, 24), (28, 26), (30, 21), (28, 18)], 3.5, 1.5, 'body')
    c.poly([(25, 22), (30, 14), (31, 20)], 'accent2')
    # body: a big barrel, risen on the forelegs
    oval(c, 18, 21, 8, 5.5, -0.35, 'body')
    oval(c, 15, 23.5, 5, 2.6, -0.35, 'belly')
    # spots
    for (x, y) in ((19, 17), (23, 19), (21, 22), (17, 19)):
        c.set(x, y, 'accent3')
    # strong forelegs and hind legs with splayed toes
    c.line(12, 21, 10, 29, 'body', 3)
    c.line(22, 25, 24, 29, 'body', 3)
    for x in (7, 9, 11):
        c.set(x, 29, 'belly')
    # wide head, raised
    c.ellipse(9, 13, 7, 5, 'body')
    c.ellipse(7, 15.5, 4.5, 1.8, 'belly')
    # the branching gill crown: three tall fronds on each side, like coral
    for (x, y, a) in ((10, 9, -2.0), (14, 9, -1.4), (16, 12, -0.8)):
        x1, y1 = x + math.cos(a) * 8, y + math.sin(a) * 8
        c.line(x, y, x1, y1, 'accent', 2)
        c.line((x + x1) / 2, (y + y1) / 2, (x + x1) / 2 + 3, (y + y1) / 2 - 1, 'accent')
        c.set(x1, y1, 'accent2')
    eyes(c, 6, 11, 12, 2, fierce=True)
    c.line(2, 15, 10, 16, 'black')


# ================================================================ LIGHTNING: the kite line

@design('kiteling')
def kiteling(c, f):
    """A little diamond kite come alive, riding storm winds at the end of its own bow-tied tail."""
    # tail: a wavy string with bows, down to the ground
    pts = [(17, 20), (19, 23), (16, 26), (18, 29)]
    for (a, b) in zip(pts, pts[1:]):
        c.line(a[0], a[1], b[0], b[1], 'accent3')
    for (x, y) in ((19, 23), (16, 26)):
        c.poly([(x - 2.5, y - 1.5), (x + 2.5, y + 1.5), (x + 2.5, y - 1.5), (x - 2.5, y + 1.5)], 'accent2')
    # the diamond sail, tilted, in two panels
    c.poly([(14, 2), (24, 10), (17, 21), (6, 12)], 'body')
    c.poly([(14, 2), (24, 10), (15, 11.5)], 'accent')
    c.poly([(6, 12), (15, 11.5), (17, 21)], 'belly')
    # the spars
    c.line(14, 2, 17, 21, 'accent3'); c.line(6, 12, 24, 10, 'accent3')
    # face on the sail, a spark at its nose
    eyes(c, 11, 16, 13, 2)
    c.rect(12, 16, 14, 16, 'black')
    c.line(4, 4, 6, 7, 'accent2'); c.line(6, 7, 4, 8, 'accent2'); c.line(4, 8, 6, 11, 'accent2')


@design('stormkite')
def stormkite(c, f):
    """A great kite-bird that soars in the eye of the storm, its lightning-rod crest drawing every bolt."""
    # long tail streaming behind and down, with lightning-bolt ribbons
    pts = [(18, 21), (22, 24), (26, 23), (29, 27), (27, 30)]
    for (a, b) in zip(pts, pts[1:]):
        c.line(a[0], a[1], b[0], b[1], 'accent3')
    for (x, y) in ((22, 24), (29, 27)):
        c.poly([(x - 2, y - 2), (x + 1, y - 0.5), (x - 1, y + 0.5), (x + 2, y + 2.5), (x - 1, y + 0.5), (x + 1, y - 0.5)], 'accent2')
    # swept delta wings, the kite's sail
    c.poly([(13, 7), (31, 3), (25, 12), (18, 20), (11, 17)], 'body')
    c.poly([(13, 7), (1, 14), (8, 17), (13, 16)], 'body')
    c.poly([(16, 9), (31, 3), (26, 10)], 'accent'); c.poly([(10, 11), (1, 14), (6, 14.5)], 'accent')
    c.line(13, 7, 18, 20, 'accent3'); c.line(1, 14, 31, 3, 'accent3')          # spars
    # the head: a beaked kite nose with a storm-blue mask
    c.ellipse(11, 9, 3.6, 3.2, 'accent')
    c.poly([(8, 8), (3, 10), (8, 11)], 'accent2')
    eyes(c, 10, 10, 8, 2, fierce=True, single=True)
    # the lightning-rod crest, with a bolt striking it
    c.line(13, 6, 15, 0, 'belly')
    c.poly([(21, -1), (17, 2.5), (19, 2.5), (15.5, 6), (21, 1.5), (19, 1.5), (22, -1)], 'accent2')
    floor_shadow(c, 16, 6)


# ================================================================ LIGHTNING: the pangolin line

def scale_rows(c, cx, cy, rx, ry, rows, role='accent3', tip=None):
    """Overlapping pangolin scales: curved rows of scale edges across an oval body."""
    for i in range(rows):
        t = (i + 1) / (rows + 1)
        x = cx - rx + 2 * rx * t
        h = ry * math.sqrt(max(0.0, 1 - ((x - cx) / rx) ** 2))
        for k in range(-int(h), int(h) + 1, 2):
            c.set(x, cy + k, role)
            c.set(x + 1, cy + k + 1, role)
        if tip:
            c.set(x, cy - h + 0.5, tip)


def spring(c, x0, y0, x1, y1, turns, r, role):
    """A coiled wire seen from the side: a zigzag between two parallel lines."""
    dx, dy = x1 - x0, y1 - y0
    L = math.hypot(dx, dy); ux, uy = dx / L, dy / L; px, py = -uy, ux
    pts = []
    for i in range(turns * 2 + 1):
        t = i / (turns * 2)
        side = r if i % 2 else -r
        pts.append((x0 + dx * t + px * side, y0 + dy * t + py * side))
    for (a, b) in zip(pts, pts[1:]):
        c.line(a[0], a[1], b[0], b[1], role)


@design('coilin')
def coilin(c, f):
    """A pangolin pup with copper scales; sparks jump between them, and its tail is a coiled wire."""
    floor_shadow(c, 16, 11)
    # coiled tail: a spring of wire
    spring(c, 24, 23, 31, 17, 3, 2, 'accent')
    # scaly body, arched
    c.ellipse(17, 22, 8, 6, 'body')
    scale_rows(c, 17, 21, 8, 5.5, 5, tip='accent')
    # short legs
    for x in (12, 20):
        c.rect(x, 26, x + 2, 29, 'belly')
    # small head with a long snout, pale face
    c.ellipse(9, 22, 4, 3.6, 'belly')
    c.poly([(7, 21), (2, 23.5), (7, 25)], 'belly')
    c.set(2, 23, 'black')
    eyes(c, 8, 8, 21, 2, single=True)
    # sparks between the scales
    sparkle(c, 21, 13, 'accent')


@design('sparkolin')
def sparkolin(c, f):
    """Up on its hind legs to look bigger: copper scales bristling, each tipped with a crackle of current."""
    floor_shadow(c, 16, 10)
    # wire-spring tail, coiled on the ground behind
    spring(c, 21, 27, 31, 26, 4, 2, 'accent')
    # upright scaly body
    oval(c, 17, 18, 6.5, 9.5, 0.15, 'body')
    oval(c, 14, 19, 3, 7, 0.15, 'belly')
    for (y, w) in ((11, 4), (15, 5.5), (19, 6), (23, 5.5)):
        c.line(15, y, 15 + w, y + 2, 'accent3')
        c.set(15 + w, y + 2, 'accent')
    # bristling scale tips along the back, crackling
    for (x, y) in ((21, 10), (23, 14), (24, 18), (23, 22)):
        c.poly([(x - 2, y), (x + 3, y - 1), (x - 1, y + 2.5)], 'body')
        c.set(x + 3, y - 2, 'accent')
    # legs and raised paws
    c.rect(14, 26, 16, 29, 'belly'); c.rect(18, 26, 20, 29, 'belly')
    c.line(12, 15, 8, 13, 'belly', 2); c.line(12, 18, 8, 19, 'belly', 2)
    # head and snout
    c.ellipse(13, 7, 3.6, 3.2, 'belly')
    c.poly([(11, 6), (5, 8), (11, 9.5)], 'belly')
    c.set(5, 8, 'black')
    eyes(c, 12, 12, 6, 2, fierce=True, single=True)
    c.line(2, 12, 4, 14, 'accent'); c.line(4, 14, 3, 15, 'accent'); c.line(3, 15, 5, 17, 'accent')


@design('dynamangle')
def dynamangle(c, f):
    """It rolls itself into a living dynamo: a wheel of copper blades spinning up a storm of current."""
    floor_shadow(c, 16, 12)
    # arcs of lightning around the wheel
    for (x0, y0, x1, y1) in ((2, 6, 6, 10), (27, 3, 30, 8), (1, 22, 4, 19)):
        c.line(x0, y0, (x0 + x1) / 2 + 1.5, (y0 + y1) / 2, 'accent2')
        c.line((x0 + x1) / 2 + 1.5, (y0 + y1) / 2, x1, y1, 'accent2')
    # the wheel: a ring of overlapping blade scales around a rolled body
    c.ellipse(16, 16, 11, 11, 'body')
    for i in range(12):
        a = i * math.pi / 6
        x, y = 16 + math.cos(a) * 11, 16 + math.sin(a) * 11
        c.poly([(x, y), (16 + math.cos(a + 0.42) * 14, 16 + math.sin(a + 0.42) * 14),
                (16 + math.cos(a + 0.5) * 10, 16 + math.sin(a + 0.5) * 10)], 'body')
    for i in range(12):
        a = i * math.pi / 6 + 0.25
        c.line(16 + math.cos(a) * 6, 16 + math.sin(a) * 6, 16 + math.cos(a) * 10.5, 16 + math.sin(a) * 10.5, 'accent3')
    # the hub: the dynamo's charged core
    c.ellipse(16, 16, 5, 5, 'belly')
    c.ellipse(16, 16, 3, 3, 'accent')
    c.poly([(17, 13), (14.5, 16.5), (16.5, 16.5), (15, 19.5), (18, 15.5), (16, 15.5)], 'accent2')
    # head peeking round the rim, the tail tip opposite
    c.ellipse(8, 25, 3.4, 3, 'belly')
    c.poly([(6, 25), (1, 27), (6, 28)], 'belly')
    c.set(1, 27, 'black')
    eyes(c, 8, 8, 24, 2, fierce=True, single=True)
    c.line(24, 6, 28, 3, 'accent2', 2)


# ================================================================ PSYCHIC: the clock tortoise line

def clock_face(c, cx, cy, r, hands=(-1.57, 0.0)):
    c.ellipse(cx, cy, r, r, 'belly')
    for i in range(4):
        a = i * math.pi / 2
        c.set(cx + math.cos(a) * (r - 1), cy + math.sin(a) * (r - 1), 'accent3')
    c.line(cx, cy, cx + math.cos(hands[0]) * (r - 1.5), cy + math.sin(hands[0]) * (r - 1.5), 'black')
    c.line(cx, cy, cx + math.cos(hands[1]) * (r - 2.5), cy + math.sin(hands[1]) * (r - 2.5), 'black')
    c.set(cx, cy, 'accent')


@design('tempurtle')
def tempurtle(c, f):
    """A sleepy tortoise with a clock on its shell. Time slows down a little to keep it company."""
    floor_shadow(c, 16, 12)
    # stubby legs
    for x in (10, 21):
        c.rect(x, 25, x + 3, 29, 'body')
    # domed shell, the clock face set in its top
    c.ellipse(17, 20, 10, 7.5, 'accent')
    c.rect(7, 22, 27, 25, 'accent')
    c.line(7, 25, 27, 25, 'accent3')
    clock_face(c, 17, 18, 5, (-1.57, -0.3))
    # head poking out, sleepy
    c.ellipse(6, 21, 4, 3.4, 'body')
    eyes(c, 5, 5, 20, 2, sleepy=True, single=True)
    c.set(2, 23, 'black'); c.set(3, 23, 'black')
    # a little floating "z" of time: a tick mark ring
    for (x, y) in ((4, 13), (7, 12), (6, 15)):
        c.set(x, y, 'accent2')


@design('clocktoise')
def clocktoise(c, f):
    """Its shell has grown into a clock tower, bell on top and pendulum swinging beneath. It is never late."""
    floor_shadow(c, 16, 13)
    # thick legs
    for x in (8, 22):
        c.rect(x, 24, x + 4, 29, 'body')
    # the shell: a tower with a pointed roof and a bell
    c.ellipse(17, 21, 11, 6, 'accent')
    c.rect(11, 8, 23, 20, 'accent')
    c.poly([(10, 9), (17, 1), (24, 9)], 'accent3')
    c.ellipse(17, 5.5, 1.6, 1.6, 'accent2')
    c.line(11, 20, 23, 20, 'accent3'); c.line(6, 24, 28, 24, 'accent3')
    clock_face(c, 17, 14, 4.6, (-1.57, 0.6))
    # pendulum beneath the face
    c.line(17, 19, 15, 23, 'accent2'); c.ellipse(15, 23.5, 1.4, 1.4, 'accent2')
    # head, calm and wise
    c.ellipse(5, 19, 4.2, 3.6, 'body')
    c.poly([(2, 19), (-0.5, 21), (3, 22)], 'body')
    eyes(c, 4, 4, 18, 2, single=True)
    c.line(3, 16, 6, 16, 'black')


@design('chronoise')
def chronoise(c, f):
    """An ancient tortoise carrying a sundial on its back, wrapped in a ring of hours that turns slower near it."""
    floor_shadow(c, 17, 14)
    # the ring of hours, behind
    ring(c, 17, 13, 14, 5, 'accent2')
    for i in range(12):
        a = i * math.pi / 6
        c.set(17 + math.cos(a) * 14, 13 + math.sin(a) * 5, 'accent')
    # massive legs like pillars
    for x in (8, 15, 23):
        c.rect(x, 23, x + 4, 29, 'body')
        c.line(x, 29, x + 4, 29, 'belly')
    # the great shell, with plates
    c.ellipse(18, 18, 12, 8, 'accent')
    c.rect(6, 19, 30, 24, 'accent')
    for (x0, x1) in ((11, 9), (18, 18), (25, 27)):
        c.line(x0, 11, x1, 24, 'accent3')
    c.line(6, 24, 30, 24, 'accent3')
    # the sundial: a disc on top with its gnomon casting a shadow
    c.ellipse(18, 10, 6, 2, 'belly')
    c.poly([(18, 10), (18, 2), (22, 10)], 'accent2')
    c.line(18, 10, 13, 11, 'accent3')
    # head, heavy and wise, with a beard of moss
    c.ellipse(5, 17, 4.6, 4, 'body')
    c.poly([(2, 17), (-0.5, 19), (3, 20.5)], 'body')
    eyes(c, 4, 4, 16, 2, sleepy=True, single=True)
    c.line(2, 14, 6, 13, 'black')
    c.poly([(3, 20), (6, 25), (8, 20)], 'belly')


# ================================================================ PSYCHIC: the crystal line

@design('prismite')
def prismite(c, f):
    """A living crystal no bigger than a fist; it hums and splits the light into little rainbows."""
    floor_shadow(c, 15, 6)
    # rainbow it casts
    for (i, r) in enumerate(('accent2', 'accent', 'body')):
        c.line(19, 18 + i, 31, 24 + i, r)
    # the crystal: a long octahedron, faceted
    c.poly([(15, 4), (21, 14), (15, 25), (9, 14)], 'body')
    c.poly([(15, 4), (15, 25), (9, 14)], 'belly')
    c.poly([(15, 4), (21, 14), (17, 14)], 'accent')
    c.line(9, 14, 21, 14, 'accent3')
    # floating shard companions
    c.poly([(5, 7), (7, 4), (8, 8)], 'accent'); c.poly([(24, 6), (26, 3), (26.5, 8)], 'body')
    eyes(c, 12, 17, 17, 2)
    sparkle(c, 15, 1, 'white')


@design('facetar')
def facetar(c, f):
    """A crystal grown into a mirror: one great polished facet faces the foe and shows it its own moves."""
    floor_shadow(c, 16, 9)
    # crystal shards hovering around like limbs
    for (x, y, a) in ((4, 8, -2.4), (28, 8, -0.7), (5, 23, 2.5), (27, 23, 0.6)):
        blade(c, x, y, a, 5, 1.6, 'body')
    # the body: a hexagonal crystal with a mirror face
    hexpts = [(16, 2), (25, 8), (25, 20), (16, 27), (7, 20), (7, 8)]
    c.poly(hexpts, 'body')
    c.poly([(16, 5), (22, 9.5), (22, 18.5), (16, 23.5), (10, 18.5), (10, 9.5)], 'belly')
    c.poly([(16, 5), (22, 9.5), (16, 12)], 'accent')
    c.line(10, 18, 15, 9, 'white'); c.line(12, 20, 17, 11, 'white')        # mirror glints
    # its eyes sit in the mirror's surface
    eyes(c, 13, 19, 15, 2, fierce=True)
    c.ellipse(16, 21, 1.4, 1, 'accent2')


@design('kaleidra')
def kaleidra(c, f):
    """A five-pointed star of living stained glass, panes held in dark lead, and a rose-window eye at its heart."""
    floor_shadow(c, 16, 10)
    cx, cy = 16, 14
    tilt = -math.pi / 2 + 0.12
    outer, inner = 15, 6.2
    pts = []
    for i in range(10):
        a = tilt + i * math.pi / 5
        r = outer if i % 2 == 0 else inner
        pts.append((cx + math.cos(a) * r, cy + math.sin(a) * r))
    # a halo of glass beads orbiting behind it
    for i in range(14):
        t = i * 2 * math.pi / 14
        c.set(cx + math.cos(t) * 15, cy + 3 + math.sin(t) * 4.5, 'accent2' if i % 2 else 'belly')
    c.poly(pts, 'body')
    # each arm is two panes of glass, split down its spine; alternate colours around the star
    panes = ('belly', 'body', 'accent', 'body', 'accent2', 'body', 'accent2', 'body', 'accent', 'body')
    for i in range(5):
        tip = pts[2 * i]
        left, right = pts[(2 * i - 1) % 10], pts[2 * i + 1]
        c.poly([(cx, cy), left, tip], panes[2 * i])
        c.poly([(cx, cy), tip, right], panes[2 * i + 1])
    # lead lines: the spines and the edges between arms
    for i in range(10):
        c.line(cx, cy, pts[i][0], pts[i][1], 'accent3')
    # the rose-window eye: rings of glass petals around a pupil
    c.ellipse(cx, cy, 6.4, 6.4, 'accent3')
    c.ellipse(cx, cy, 5.2, 5.2, 'body')
    for i in range(8):
        a0, a1 = i * math.pi / 4 + 0.1, (i + 1) * math.pi / 4 - 0.1
        c.poly([(cx + math.cos(a0) * 1.5, cy + math.sin(a0) * 1.5), (cx + math.cos(a0) * 4.6, cy + math.sin(a0) * 4.6),
                (cx + math.cos(a1) * 4.6, cy + math.sin(a1) * 4.6), (cx + math.cos(a1) * 1.5, cy + math.sin(a1) * 1.5)],
               'accent2' if i % 2 else 'accent')
    c.ellipse(cx, cy, 2.4, 2.4, 'belly')
    c.rect(cx - 0.5, cy - 1, cx + 0.5, cy + 1, 'black')
    c.set(cx - 1, cy - 1, 'white')
    # light glinting off the tips
    for i in (0, 4):
        c.set(pts[2 * i][0], pts[2 * i][1], 'white')


# ================================================================ FIGHTING: the crane line

@design('stiltling')
def stiltling(c, f):
    """A heron chick practising its one-legged stance in the shallows, a red headband far too big for it."""
    c.ellipse(16, 29, 10, 1.6, 'accent3')                                 # the shallows
    # the one standing leg, taped at the knee; the other tucked up
    c.line(17, 20, 17, 29, 'accent2'); c.rect(16, 24, 18, 25, 'belly')
    c.line(20, 21, 22, 19, 'accent2')
    # round fluffy body, wing tips
    c.ellipse(17, 16, 6, 5.5, 'body')
    c.poly([(20, 14), (26, 17), (22, 20)], 'body_d')
    # big head and a short beak
    c.ellipse(12, 9, 4.6, 4.2, 'body')
    c.poly([(8, 8), (2, 10), (8, 11)], 'accent2')
    eyes(c, 11, 11, 8, 3, single=True)
    # the oversized headband and its tails
    c.rect(9, 5, 16, 6, 'accent')
    c.line(16, 5, 21, 3, 'accent'); c.line(16, 6, 20, 8, 'accent')
    c.set(13, 3, 'body'); c.set(14, 2, 'body')                             # a tuft of down


@design('herondo')
def herondo(c, f):
    """A heron in a fighting stance on one leg, wings raised in guard, waiting perfectly still for an opening."""
    c.ellipse(16, 29, 12, 1.4, 'accent3')
    # standing leg and the raised kicking leg
    c.line(18, 21, 18, 29, 'accent2')
    c.line(19, 21, 23, 19, 'accent2'); c.line(23, 19, 21, 24, 'accent2')
    # slim body, leaning forward
    oval(c, 18, 17, 7, 4, -0.4, 'body')
    c.poly([(22, 15), (30, 19), (24, 21)], 'body_d')                       # tail plumes
    # wings raised in a guard: one high, one low and forward
    c.poly([(16, 14), (21, 4), (25, 2), (22, 10), (19, 16)], 'body')
    c.line(21, 5, 24, 3, 'accent3')
    c.poly([(14, 17), (6, 19), (4, 22), (12, 21)], 'body')
    c.line(5, 21, 8, 20, 'accent3')
    # long S neck and dagger beak
    tube(c, [(14, 15), (11, 11), (12, 7)], 1.5, 1.4, 'body')
    c.ellipse(11, 6, 2.8, 2.4, 'body')
    c.poly([(9, 5.5), (1, 7), (9, 7.5)], 'accent2')
    eyes(c, 11, 11, 5, 2, fierce=True, single=True)
    # headband, tails streaming back
    c.rect(10, 3, 14, 3, 'accent')
    c.line(14, 3, 19, 1, 'accent'); c.line(14, 4, 18, 6, 'accent')


@design('kranemaster')
def kranemaster(c, f):
    """The master's crane stance: on one leg atop a stone, wings flung high, the other leg cocked to strike."""
    # the training stone
    c.poly([(9, 26), (23, 26), (25, 30), (7, 30)], 'accent3')
    c.line(8, 28, 24, 28, 'body_d')
    # standing leg; the other cocked forward for the kick
    c.line(16, 20, 16, 26, 'accent2')
    c.line(15, 20, 10, 19, 'accent2'); c.line(10, 19, 11, 23, 'accent2')
    # the far wing, raised high behind
    c.poly([(17, 14), (21, 1), (26, 0), (25, 5), (28, 4), (27, 9), (24, 14), (21, 17)], 'body_d')
    # body and tail plumes
    oval(c, 17, 17, 6.5, 4, -0.2, 'body')
    c.poly([(21, 17), (29, 21), (28, 23), (21, 20)], 'accent3')
    # the near wing flung up and back: a great fan with dark primaries
    c.poly([(15, 15), (17, 4), (22, 2), (31, 6), (31, 10), (27, 12), (29, 15), (20, 18)], 'body')
    for (x0, y0, x1, y1) in ((24, 3, 31, 6), (27, 8, 31, 10), (26, 12, 29, 15)):
        c.line(x0, y0, x1, y1, 'accent3')
    c.line(17, 6, 24, 15, 'belly')
    # the red sash
    c.line(12, 17, 20, 20, 'accent', 2)
    c.line(19, 21, 21, 25, 'accent')
    # neck reaching forward, head poised, a golden crest
    tube(c, [(13, 15), (9, 10), (7, 6)], 1.6, 1.4, 'body')
    c.ellipse(6, 5, 2.6, 2.2, 'body')
    c.poly([(4, 4.5), (-1, 6), (4, 6.5)], 'accent2')
    c.poly([(6, 3), (9, 0), (9, 3.5)], 'accent')
    eyes(c, 6, 6, 4, 2, fierce=True, single=True)


# ================================================================ FIGHTING: the walrus line

@design('tuskle')
def tuskle(c, f):
    """A walrus pup with a wrestler's spirit: flippers taped up, tiny tusks, mid belly-flop."""
    floor_shadow(c, 16, 12)
    # body, low and long, tail flippers up behind
    c.ellipse(18, 23, 10, 5.5, 'body')
    c.poly([(26, 21), (31, 17), (30, 23)], 'body')
    c.ellipse(16, 26, 7, 2.4, 'belly')
    # taped front flipper
    oval(c, 12, 28, 3.5, 1.4, 0.2, 'body')
    c.line(11, 27, 13, 29, 'accent2')
    # round head with whisker pads and tiny tusks
    c.ellipse(8, 19, 5.5, 5, 'body')
    c.ellipse(5, 22, 2.4, 1.8, 'belly'); c.ellipse(8.5, 22, 2.4, 1.8, 'belly')
    c.line(5.5, 24, 5.5, 26, 'accent2'); c.line(8, 24, 8, 26, 'accent2')
    eyes(c, 6, 10, 18, 2)
    c.set(6.5, 21, 'black')
    # a red headband
    c.rect(4, 15, 12, 15, 'accent')
    c.line(12, 15, 15, 13, 'accent')


@design('walrumo')
def walrumo(c, f):
    """A sumo walrus in its ring stance: knees bent, one great flipper raised, belt cinched, tusks gleaming."""
    floor_shadow(c, 16, 15)
    # the great bulk
    c.ellipse(17, 18, 12, 10, 'body')
    c.ellipse(16, 21, 8, 6.5, 'belly')
    # the belt (mawashi) with its hanging tassels
    c.rect(6, 22, 28, 24, 'accent')
    for x in (13, 16, 19):
        c.line(x, 25, x, 28, 'accent')
    # thick bent legs
    c.rect(6, 25, 11, 29, 'body'); c.rect(23, 25, 28, 29, 'body')
    c.line(4, 29, 11, 29, 'body'); c.line(23, 29, 30, 29, 'body')
    # one flipper raised high, one braced on the knee
    oval(c, 27, 9, 2.6, 5, 0.5, 'body')
    oval(c, 5, 19, 2.4, 4, -0.4, 'body')
    # the head with a bristling moustache and long tusks
    c.ellipse(13, 8, 6.5, 5.5, 'body')
    c.ellipse(9.5, 11.5, 3.2, 2.2, 'belly'); c.ellipse(14.5, 11.5, 3.2, 2.2, 'belly')
    for x in (8, 10, 13, 15):
        c.set(x, 12, 'body_d')
    c.line(10, 13, 10, 19, 'accent2'); c.line(14, 13, 14, 19, 'accent2')
    eyes(c, 10, 15, 7, 2, fierce=True)
    c.set(12, 10, 'black')
    # a topknot
    c.ellipse(14, 2.5, 2, 1.4, 'accent3')


# ================================================================ DARKNESS: the raven line

@design('gloomcaw')
def gloomcaw(c, f):
    """A crow chick that collects scraps from ruined towers; it never lets go of its latest shiny find."""
    floor_shadow(c, 15, 9)
    # legs
    c.line(14, 24, 13, 29, 'accent3'); c.line(18, 24, 18, 29, 'accent3')
    c.line(11, 29, 15, 29, 'accent3'); c.line(17, 29, 20, 29, 'accent3')
    # plump body, tail fanned behind, folded wing
    c.ellipse(16, 19, 6.5, 6, 'body')
    c.poly([(21, 18), (29, 20), (28, 24), (21, 23)], 'body')
    c.line(22, 20, 28, 22, 'belly')
    oval(c, 18, 19, 4.4, 3.2, 0.4, 'body_d')
    c.line(15, 17, 21, 21, 'accent2')                                     # violet sheen
    # big head with a scruffy crest
    c.ellipse(11, 12, 5, 4.6, 'body')
    for (x, y) in ((10, 7), (12, 6.5), (14, 7.5)):
        c.poly([(x - 1, y + 1.5), (x + 1, y - 2), (x + 1.5, y + 1.5)], 'body')
    c.poly([(7, 12), (1, 13), (7, 14.5)], 'belly')
    eyes(c, 10, 10, 11, 3, single=True)
    # the shiny find: a gold coin in its beak
    c.ellipse(3, 15, 1.8, 1.8, 'accent')
    c.set(2.5, 14.5, 'white')


@design('ravenshroud')
def ravenshroud(c, f):
    """A raven wrapped in a cloak of its own feathers, hood drawn up, gold eyes glinting from the dark."""
    floor_shadow(c, 16, 11)
    # the cloak: wings wrapped around a tall body, ragged hem of feathers
    c.poly([(9, 9), (23, 9), (27, 20), (28, 29), (4, 29), (5, 20)], 'body')
    for x in range(5, 28, 3):
        c.poly([(x, 28), (x + 1.5, 31), (x + 3, 28)], 'body')
    c.line(16, 12, 16, 29, 'body_d')                                       # where the wings meet
    for (x0, y0, x1, y1) in ((10, 14, 7, 26), (22, 14, 25, 26)):
        c.line(x0, y0, x1, y1, 'accent3')
    c.line(13, 13, 19, 18, 'accent2'); c.line(14, 20, 21, 25, 'accent2')     # violet sheen
    # feet beneath the hem
    c.line(13, 29, 11, 31, 'accent'); c.line(19, 29, 21, 31, 'accent')
    # the hood, peaked, and the beak and eyes within
    c.poly([(8, 11), (14, 0), (24, 9), (22, 14), (10, 14)], 'body')
    c.ellipse(14, 9, 4.6, 3.6, 'accent3')
    c.poly([(11, 9), (4, 12), (11, 11)], 'belly')
    c.rect(12, 7, 13, 7, 'accent'); c.rect(16, 7, 17, 7, 'accent')
    # a clasp of gold at the throat
    c.ellipse(16, 15, 1.6, 1.6, 'accent')


# ================================================================ DARKNESS: the mask line

def mask(c, cx, cy, w, h, role, mood='smile', tilt=0.0):
    """A theatre mask: an oval face with eye holes and a mouth."""
    oval(c, cx, cy, w, h, tilt, role)
    ex = w * 0.45
    c.set(cx - ex, cy - h * 0.2, 'black'); c.set(cx + ex - 1, cy - h * 0.2, 'black')
    c.set(cx - ex, cy - h * 0.2 + 1, 'black'); c.set(cx + ex - 1, cy - h * 0.2 + 1, 'black')
    my = cy + h * 0.45
    if mood == 'smile':
        c.line(cx - ex, my - 1, cx - 1, my, 'black'); c.line(cx, my, cx + ex - 1, my - 1, 'black')
    elif mood == 'frown':
        c.line(cx - ex, my, cx - 1, my - 1, 'black'); c.line(cx, my - 1, cx + ex - 1, my, 'black')
    else:
        c.line(cx - ex + 1, my, cx + ex - 2, my, 'black')


@design('maskling')
def maskling(c, f):
    """A little shadow imp that never shows its face, only one of its many masks."""
    floor_shadow(c, 16, 8)
    # the shadowy body and stubby legs, a pointed tail
    c.ellipse(17, 23, 6, 5, 'body')
    c.rect(13, 26, 15, 29, 'body'); c.rect(19, 26, 21, 29, 'body')
    c.poly([(22, 22), (30, 17), (27, 23)], 'body')
    c.poly([(29, 15), (31, 17), (28, 18)], 'accent')
    # hood with two points like a jester's cap, bells on the tips
    c.poly([(9, 12), (4, 3), (13, 8), (20, 2), (22, 12), (21, 20), (11, 20)], 'body')
    c.ellipse(4, 3, 1.4, 1.4, 'accent2'); c.ellipse(20, 2, 1.4, 1.4, 'accent2')
    # the big white mask
    mask(c, 14, 14, 6, 5.5, 'belly', 'smile')
    c.set(10, 16, 'accent'); c.set(17, 16, 'accent')                       # painted cheeks
    # little hands holding the mask up
    c.ellipse(8, 18, 1.6, 1.4, 'body'); c.ellipse(20, 18, 1.6, 1.4, 'body')


@design('mimeshade')
def mimeshade(c, f):
    """A slender shadow performer: one mask worn, another held out, mirroring its foe's every move."""
    floor_shadow(c, 16, 9)
    # long legs mid-step, pointed shoes
    c.line(15, 21, 12, 29, 'body', 2); c.line(18, 21, 22, 29, 'body', 2)
    c.line(10, 29, 13, 29, 'accent'); c.line(21, 29, 24, 29, 'accent')
    # slim body in a diamond-patterned tunic
    c.poly([(12, 11), (21, 11), (20, 22), (13, 22)], 'body')
    for (x, y) in ((14, 14), (18, 14), (16, 18), (14, 21), (18, 21)):
        c.poly([(x, y - 1.5), (x + 1.5, y), (x, y + 1.5), (x - 1.5, y)], 'accent3')
    c.line(13, 11, 20, 11, 'accent')                                      # collar
    # arm thrust out holding a second mask (tragedy)
    c.line(13, 13, 5, 16, 'body', 2)
    mask(c, 4, 19, 3.6, 3.6, 'belly', 'frown', 0.3)
    # other arm on the hip
    c.line(20, 13, 24, 17, 'body', 2); c.line(24, 17, 21, 20, 'body', 2)
    # head: the worn mask, a hood with a single long point flopping back
    c.poly([(12, 6), (23, 0), (28, 4), (21, 5), (21, 11), (12, 11)], 'body')
    c.ellipse(28, 4, 1.4, 1.4, 'accent2')
    mask(c, 15, 6, 4, 4.4, 'belly', 'smile')
    c.set(12, 8, 'accent')


@design('mummerdusk')
def mummerdusk(c, f):
    """The leader of a silent twilight troupe: a tall cloaked figure, its hidden faces circling it in a ring of masks."""
    floor_shadow(c, 16, 12)
    # the ring of floating masks behind and around
    for (x, y, mood) in ((4, 8, 'frown'), (27, 6, 'smile'), (4, 21, 'smile'), (28, 20, 'frown')):
        mask(c, x, y, 3.6, 4, 'belly', mood)
    # tall cloak, flaring to the ground, with a ragged hem
    c.poly([(11, 8), (21, 8), (27, 29), (5, 29)], 'body')
    for x in range(5, 27, 3):
        c.poly([(x, 28), (x + 1.5, 31), (x + 3, 28)], 'body')
    c.poly([(13, 12), (19, 12), (22, 28), (10, 28)], 'accent3')            # the lining
    c.line(16, 12, 16, 28, 'body_d')
    # a crescent-moon crown over a hood
    c.poly([(10, 9), (16, 1), (22, 9)], 'body')
    for (x, y) in ((12, 2), (11, 0), (20, 2), (21, 0), (13, 3), (19, 3)):
        c.set(x, y, 'accent2')
    # the main mask: half smile, half frown, split down the middle
    mask(c, 16, 8, 4.4, 4.6, 'belly', 'flat')
    c.poly([(16, 3.5), (20.5, 6), (20.5, 10), (16, 12.6)], 'accent')
    c.set(18, 7, 'black'); c.set(18, 8, 'black')
    # a scarf trailing
    c.line(20, 12, 25, 15, 'accent'); c.line(25, 15, 28, 14, 'accent')


# ================================================================ DARKNESS: Nightgrotte

@design('nightgrotte')
def nightgrotte(c, f):
    """A stone gargoyle crouched atop its pillar, wings half open; by night the stone stirs and its eyes burn."""
    # the pillar capital it perches on
    c.rect(7, 25, 26, 30, 'belly')
    c.rect(5, 23, 28, 25, 'belly')
    for x in (10, 15, 20, 25):
        c.line(x, 26, x, 30, 'accent3')
    # stone wings, half open, membrane in deep violet
    for sx in (-1, 1):
        c.poly([(16 + sx * 3, 10), (16 + sx * 9, 2), (16 + sx * 15, 4), (16 + sx * 13, 9), (16 + sx * 15, 13),
                (16 + sx * 10, 14), (16 + sx * 11, 18), (16 + sx * 4, 16)], 'body')
        c.poly([(16 + sx * 5, 11), (16 + sx * 13, 6), (16 + sx * 10, 13)], 'accent')
    # crouched body, knees up, claws over the edge
    c.ellipse(16, 17, 6, 5.5, 'body')
    c.ellipse(11, 21, 3, 3, 'body'); c.ellipse(21, 21, 3, 3, 'body')
    for x in (9, 11, 13, 19, 21, 23):
        c.line(x, 23, x, 25, 'body_d')
    # arms resting on the knees
    c.line(13, 15, 10, 20, 'body', 2); c.line(19, 15, 22, 20, 'body', 2)
    # head: curled ram horns, a heavy brow, burning eyes, fangs
    c.ellipse(16, 9, 4.6, 4, 'body')
    for sx in (-1, 1):
        c.line(16 + sx * 3, 6, 16 + sx * 6, 3, 'accent3', 2)
        c.line(16 + sx * 6, 3, 16 + sx * 7, 7, 'accent3', 2)
    c.rect(13, 8, 14, 8, 'accent2'); c.rect(18, 8, 19, 8, 'accent2')
    c.line(12, 7, 15, 7, 'black'); c.line(17, 7, 20, 7, 'black')
    c.line(14, 12, 18, 12, 'black')
    c.set(14, 13, 'white'); c.set(18, 13, 'white')
    # cracks in the stone
    c.line(12, 16, 14, 19, 'accent3'); c.line(20, 14, 19, 17, 'accent3')


# ================================================================ METAL: the crane line

def lattice(c, x0, y0, x1, y1, w, role='body', brace='accent'):
    """A girder: two rails with zig-zag bracing between them."""
    dx, dy = x1 - x0, y1 - y0
    L = math.hypot(dx, dy); ux, uy = dx / L, dy / L; px, py = -uy * w / 2, ux * w / 2
    c.poly([(x0 + px, y0 + py), (x1 + px, y1 + py), (x1 - px, y1 - py), (x0 - px, y0 - py)], role)
    n = max(2, int(L / (w + 0.5)))
    pts = [(x0 + dx * i / n + (px if i % 2 else -px) * 0.6, y0 + dy * i / n + (py if i % 2 else -py) * 0.6) for i in range(n + 1)]
    for (a, b) in zip(pts, pts[1:]):
        c.line(a[0], a[1], b[0], b[1], brace)


@design('craneling')
def craneling(c, f):
    """A little construction calf with a stubby girder neck and a hook on a cable, proud of every pebble it lifts."""
    floor_shadow(c, 16, 11)
    # legs like steel posts
    for x in (11, 14, 20, 23):
        c.rect(x, 23, x + 1, 29, 'accent')
    # body, a yellow box with hazard stripes
    c.rect(9, 17, 26, 24, 'body')
    for x in range(10, 26, 4):
        c.line(x, 24, x + 2, 22, 'accent3')
    c.set(27, 18, 'accent'); c.set(28, 17, 'accent')                       # tail
    # the stubby girder neck and boxy head
    lattice(c, 12, 18, 8, 9, 3.5)
    c.rect(3, 6, 10, 11, 'body')
    c.rect(2, 9, 4, 11, 'body')
    eyes(c, 6, 6, 8, 2, single=True)
    c.set(8, 5, 'accent'); c.set(9, 4, 'accent')                           # an antenna-ear
    # the hook on its cable, holding a pebble
    c.line(3, 12, 3, 18, 'accent3')
    c.line(3, 18, 2, 20, 'accent2'); c.line(2, 20, 4, 21, 'accent2')
    c.ellipse(4, 23, 1.6, 1.3, 'belly')


@design('girdaffe')
def girdaffe(c, f):
    """A giraffe whose neck is a girder: it hoists beams to the rooftops on the hook that hangs from its jaw."""
    floor_shadow(c, 18, 10)
    # long steel legs
    for x in (15, 18, 24, 27):
        c.rect(x, 20, x + 1, 29, 'accent')
    # body with riveted plate "spots"
    oval(c, 21, 18, 7, 4, -0.15, 'body')
    for (x, y) in ((18, 17), (22, 16), (25, 18), (20, 20)):
        c.rect(x, y, x + 1, y + 1, 'accent3')
    c.line(28, 17, 31, 21, 'accent')
    # the tall girder neck
    lattice(c, 17, 17, 10, 4, 3.5)
    # head, ossicone bolts, eyes
    c.poly([(5, 2), (12, 1), (13, 5), (6, 6)], 'body')
    c.poly([(5, 2), (1, 4), (6, 6)], 'body')
    c.line(10, 0, 10, -1, 'accent'); c.rect(11, -1, 12, 0, 'accent2')
    eyes(c, 9, 9, 3, 2, single=True)
    # the cable and hook, carrying an I-beam
    c.line(3, 6, 3, 17, 'accent3')
    c.line(3, 17, 2, 19, 'accent2'); c.line(2, 19, 4, 20, 'accent2')
    c.rect(0, 21, 8, 21, 'accent'); c.rect(3, 22, 5, 23, 'accent'); c.rect(0, 24, 8, 24, 'accent')


@design('gantrex')
def gantrex(c, f):
    """A great machine-saurian on caterpillar tracks; its boom of a neck can hoist a boulder over a city wall."""
    # caterpillar tracks
    c.rect(4, 25, 28, 30, 'accent3')
    for x in range(5, 28, 3):
        c.rect(x, 26, x + 1, 29, 'accent')
    c.ellipse(5, 27.5, 2.5, 2.5, 'accent3'); c.ellipse(27, 27.5, 2.5, 2.5, 'accent3')
    # the heavy body, with hazard stripes and a cab window
    c.poly([(7, 25), (8, 15), (17, 11), (28, 14), (29, 25)], 'body')
    for x in range(9, 28, 4):
        c.line(x, 25, x + 3, 22, 'accent3')
    c.rect(19, 15, 24, 18, 'accent2')
    c.line(19, 15, 24, 15, 'accent3')
    # tail: a counterweight block
    c.rect(26, 12, 31, 18, 'accent')
    c.line(27, 13, 30, 17, 'accent3')
    # the boom neck, arching up and forward
    lattice(c, 13, 15, 8, 3, 4)
    lattice(c, 8, 3, 2, 3, 3)
    # the head at the boom's top: a jawed hook-block with eyes
    c.rect(0, 1, 6, 6, 'body')
    eyes(c, 3, 3, 3, 2, fierce=True, single=True)
    c.line(0, 6, 5, 6, 'black')
    # the hook cable, carrying a boulder
    c.line(2, 7, 2, 14, 'accent3')
    c.line(2, 14, 1, 16, 'accent2'); c.line(1, 16, 3, 17, 'accent2')
    c.ellipse(3, 20, 3.4, 2.8, 'belly')
    c.line(1, 19, 4, 21, 'accent3')


# ================================================================ METAL: the steel quill line

@design('quillnick')
def quillnick(c, f):
    """A hedgehog whose quills are thin steel needles; it rattles them like a tambourine to warn off foes."""
    floor_shadow(c, 16, 10)
    # the quill coat: a fan of steel needles
    for i in range(9):
        a = -2.9 + i * 0.33
        x0, y0 = 18 + math.cos(a) * 5, 21 + math.sin(a) * 4.5
        c.line(x0, y0, 18 + math.cos(a) * 11, 21 + math.sin(a) * 9.5, 'accent')
        c.set(18 + math.cos(a) * 11, 21 + math.sin(a) * 9.5, 'accent2')
    c.ellipse(18, 22, 8, 6, 'accent')
    for i in range(6):
        a = -2.7 + i * 0.45
        c.line(18 + math.cos(a) * 3, 22 + math.sin(a) * 3, 18 + math.cos(a) * 7, 22 + math.sin(a) * 5.5, 'accent3')
    # face and little feet
    c.ellipse(10, 24, 4.5, 3.8, 'body')
    c.ellipse(9, 25, 3.2, 2.6, 'belly')
    c.poly([(7, 24), (3, 25.5), (7, 27)], 'belly')
    c.set(3, 25, 'black')
    eyes(c, 8, 8, 23, 2, single=True)
    for x in (9, 14, 20):
        c.rect(x, 28, x + 1, 29, 'body')


@design('bladeback')
def bladeback(c, f):
    """A porcupine armoured in sword-blades: it raises them into a bristling crest that cuts anything that strikes it."""
    floor_shadow(c, 16, 13)
    # the crest of blades raised up and back
    for (i, (a, l)) in enumerate(((-2.4, 11), (-2.0, 14), (-1.6, 15), (-1.25, 15), (-0.9, 14), (-0.55, 12), (-0.2, 10))):
        blade(c, 18, 19, a, l, 2.2, 'accent', rachis='accent2', tip_width=0.0)
    # the hunched body under them
    c.ellipse(18, 22, 9, 6.5, 'body')
    for (x, y) in ((15, 19), (20, 18), (24, 21)):
        c.line(x, y, x + 2, y - 2, 'accent3')
    # legs, braced
    c.rect(11, 26, 13, 29, 'body'); c.rect(22, 26, 24, 29, 'body')
    c.line(10, 29, 14, 29, 'accent3'); c.line(21, 29, 25, 29, 'accent3')
    # head low and forward, a steel visor of quills over the brow
    c.ellipse(8, 22, 5, 4.2, 'body')
    c.ellipse(7, 24, 3.5, 2.2, 'belly')
    c.poly([(5, 22), (0, 24), (5, 26)], 'belly')
    c.set(0, 24, 'black')
    c.poly([(4, 19), (12, 16), (13, 20), (6, 21)], 'accent')
    eyes(c, 7, 7, 21, 2, fierce=True, single=True)


# ================================================================ FAIRY: the winged horse line

def quill_wing(c, x, y, angle, length, n, spread=0.28, role='accent', edge='accent_d'):
    """A bird's wing as separate long feathers fanned from (x, y), each edged so they read apart."""
    for i in range(n):
        a = angle + (i - (n - 1) / 2) * spread
        l = length * (1 - abs(i - (n - 1) / 2) * 0.12)
        blade(c, x, y, a, l, 1.7, role, rachis=edge)


def horse_head(c, x, y, s, role='body'):
    """A horse's head facing left at (x, y): skull, tapering muzzle and an ear."""
    c.ellipse(x, y, 2.6 * s, 2.2 * s, role)
    oval(c, x - 2.6 * s, y + 1.2 * s, 2.4 * s, 1.5 * s, 0.35, role)
    c.poly([(x + 0.5 * s, y - 1.6 * s), (x + 1.2 * s, y - 4 * s), (x + 2 * s, y - 1.2 * s)], role)
    c.set(x - 4.5 * s, y + 1.4 * s, 'accent3')


@design('foalight')
def foalight(c, f):
    """A foal born on a moonbeam, all legs and wobble, with two little wings still too weak to fly far."""
    floor_shadow(c, 16, 10)
    # spindly legs, a little splayed
    for (x0, x1) in ((12, 10), (14, 14), (20, 21), (22, 24)):
        c.line(x0, 21, x1, 29, 'body', 2 if x0 in (12, 20) else 1)
    for (x, _) in ((10, 0), (14, 0), (21, 0), (24, 0)):
        c.set(x, 29, 'accent3')
    # round body and a wisp of a tail
    c.ellipse(17, 19, 7, 4.2, 'body')
    c.poly([(23, 17), (28, 14), (27, 20)], 'accent2')
    # small wing
    quill_wing(c, 18, 16, -1.7, 8, 3, spread=0.45)
    # big head, star on the brow, short mane
    horse_head(c, 9, 11, 1.25)
    c.poly([(11, 7), (14, 8), (15, 13), (12, 12)], 'accent2')
    eyes(c, 8, 8, 11, 2, single=True)
    sparkle(c, 7, 7, 'accent')


@design('pegasyl')
def pegasyl(c, f):
    """A winged horse that gallops across the clouds at dawn, leaving a trail of sparkles."""
    # the cloud it runs on
    for (x, r) in ((6, 3), (12, 4), (19, 3.5), (25, 3.2)):
        c.ellipse(x, 28, r, r * 0.7, 'belly')
    # galloping legs
    c.line(10, 19, 5, 22, 'body', 2); c.line(5, 22, 4, 25, 'body')
    c.line(13, 20, 11, 26, 'body', 2)
    c.line(21, 19, 25, 24, 'body', 2); c.line(23, 19, 29, 21, 'body', 2)
    # body, tail streaming
    oval(c, 17, 17, 7.5, 4, -0.1, 'body')
    c.poly([(23, 15), (31, 12), (29, 17), (31, 20), (24, 19)], 'accent2')
    # the wings, raised high
    c.poly([(16, 14), (14, 5), (17, 1), (19, 6)], 'accent_d')
    quill_wing(c, 18, 14, -1.15, 14, 4, spread=0.3)
    # neck and head
    tube(c, [(12, 16), (9, 11)], 2.8, 2.4, 'body')
    horse_head(c, 8, 8, 1.1)
    c.poly([(10, 5), (14, 7), (15, 14), (12, 12)], 'accent2')               # mane
    eyes(c, 7, 7, 8, 2, single=True)
    sparkle(c, 2, 16, 'accent'); sparkle(c, 27, 5, 'accent2')


@design('celestallion')
def celestallion(c, f):
    """A stallion of the heavens rearing to land: six wings of light, a mane of stars, a halo over its brow."""
    floor_shadow(c, 18, 10)
    # three pairs of wings fanned behind, tiered
    for (a, l, r) in ((-1.9, 14, 'accent_d'), (-1.3, 15, 'accent'), (-0.7, 13, 'accent'), (-0.15, 11, 'accent_d')):
        blade(c, 20, 13, a, l, 3.4, r, rachis='belly')
    # hind legs planted, forelegs raised
    c.line(22, 20, 23, 29, 'body', 2); c.line(19, 21, 17, 29, 'body', 2)
    c.line(16, 29, 18, 29, 'accent3'); c.line(23, 29, 25, 29, 'accent3')
    # body rearing up
    oval(c, 18, 17, 7, 4.2, -0.75, 'body')
    c.poly([(23, 19), (29, 21), (31, 27), (26, 25)], 'accent2')              # tail of starlight
    c.line(14, 16, 8, 14, 'body', 2); c.line(8, 14, 7, 18, 'body', 2)
    c.line(15, 18, 10, 20, 'body', 2); c.line(10, 20, 9, 23, 'body', 2)
    # arched neck, head, mane of stars
    tube(c, [(15, 13), (12, 8)], 2.8, 2.4, 'body')
    horse_head(c, 10, 6, 1.1)
    c.poly([(12, 3), (17, 6), (17, 13), (14, 10)], 'accent2')
    for (x, y) in ((16, 4), (18, 9), (17, 12)):
        c.set(x, y, 'white')
    eyes(c, 9, 9, 6, 2, fierce=True, single=True)
    # the halo
    ring(c, 11, 1, 3.5, 1.2, 'accent2')


# ================================================================ FAIRY: the moon stag line

@design('fawnlet')
def fawnlet(c, f):
    """A fawn that prances through moonlit glades; tiny flowers open wherever it steps."""
    floor_shadow(c, 16, 10)
    for (x, y) in ((6, 29), (27, 29)):
        sparkle(c, x, y - 1, 'accent')
    # legs, one forefoot raised
    c.line(12, 21, 10, 25, 'body'); c.line(10, 25, 11, 27, 'body')
    c.line(14, 21, 14, 29, 'body'); c.line(20, 21, 20, 29, 'body'); c.line(23, 20, 24, 29, 'body')
    # body with dappled spots
    c.ellipse(18, 18.5, 7, 4, 'body')
    c.ellipse(17, 21, 5, 1.4, 'belly')
    for (x, y) in ((16, 16), (19, 17), (22, 16), (18, 19)):
        c.set(x, y, 'belly')
    c.poly([(24, 16), (27, 14), (26, 18)], 'belly')
    # head with big ears and a flower bud between them
    c.ellipse(10, 11, 4, 3.6, 'body')
    oval(c, 6.5, 13, 2.4, 1.6, 0.4, 'body')
    c.set(4.5, 13.5, 'accent3')
    oval(c, 14, 8, 3, 1.4, -0.6, 'body'); c.set(14, 8, 'accent')
    c.ellipse(11, 6.5, 1.5, 1.3, 'accent')
    eyes(c, 9, 9, 11, 3, single=True)
    c.line(11, 14, 13, 17, 'body', 2)


def antler(c, x, y, sx, size, role):
    """A branching antler from (x, y), sx = -1 for the left one."""
    c.line(x, y, x + sx * size * 0.3, y - size, role)
    c.line(x + sx * size * 0.15, y - size * 0.5, x + sx * size * 0.7, y - size * 0.75, role)
    c.line(x + sx * size * 0.25, y - size * 0.8, x - sx * size * 0.2, y - size * 1.05, role)
    c.line(x + sx * size * 0.3, y - size, x + sx * size * 0.65, y - size * 1.2, role)


@design('duskhart')
def duskhart(c, f):
    """A young deer seen only at twilight, its first antlers glowing with soft silver light."""
    floor_shadow(c, 17, 11)
    # long legs, standing alert
    for (x0, x1) in ((13, 12), (15, 15), (22, 22), (24, 25)):
        c.line(x0, 20, x1, 29, 'body', 1)
    # slender body
    oval(c, 19, 17, 7.5, 4, -0.1, 'body')
    c.ellipse(18, 19.5, 5, 1.6, 'belly')
    c.poly([(25, 14), (28, 13), (27, 17)], 'belly')
    # neck and head held high
    tube(c, [(14, 15), (11, 9)], 2.4, 2, 'body')
    c.ellipse(10, 8, 3, 2.6, 'body')
    oval(c, 6.5, 9.5, 2.4, 1.5, 0.4, 'body'); c.set(4.5, 10, 'accent3')
    oval(c, 13.5, 6.5, 2.4, 1.2, -0.5, 'body')
    eyes(c, 9, 9, 8, 2, single=True)
    # glowing antlers with a star at a tip
    antler(c, 10, 6, -1, 6, 'accent2'); antler(c, 12, 6, 1, 6, 'accent2')
    sparkle(c, 14, 0, 'white')
    c.set(18, 15, 'accent'); c.set(21, 16, 'accent')


@design('lunastag')
def lunastag(c, f):
    """The moon's own stag: vast antlers cradle a crescent moon, and all who rest beneath them are healed."""
    floor_shadow(c, 17, 13)
    # the great antlers, wide as the canvas, cradling a crescent
    for sx in (-1, 1):
        bx = 13 + sx * 2
        c.line(bx, 8, bx + sx * 4, 3, 'accent2', 2)
        c.line(bx + sx * 4, 3, bx + sx * 10, 1, 'accent2')
        c.line(bx + sx * 3, 4, bx + sx * 2, -1, 'accent2')
        c.line(bx + sx * 7, 2, bx + sx * 8, -1, 'accent2')
        c.line(bx + sx * 8, 1.5, bx + sx * 12, 4, 'accent2')
    c.ellipse(13, 2.5, 4, 4, 'belly')
    c.ellipse(15, 1.2, 3.3, 3.3, None)
    # strong legs
    for (x0, x1) in ((12, 11), (15, 15), (22, 22), (25, 26)):
        c.line(x0, 21, x1, 29, 'body', 2)
        c.set(x1, 29, 'accent3')
    # body with a mantle of pale fur at the chest
    oval(c, 19, 17, 8.5, 5, -0.05, 'body')
    c.poly([(11, 12), (17, 13), (15, 22), (10, 19)], 'belly')
    c.poly([(26, 14), (29, 13), (28, 18)], 'belly')
    for (x, y) in ((20, 15), (23, 17), (19, 19)):
        c.set(x, y, 'accent')
    # neck and noble head
    tube(c, [(14, 14), (13, 9)], 2.6, 2.4, 'body')
    c.ellipse(12, 9, 3.2, 2.8, 'body')
    oval(c, 8.5, 11, 2.6, 1.6, 0.45, 'body'); c.set(6.5, 11.5, 'accent3')
    oval(c, 16, 8, 2.6, 1.2, -0.4, 'body')
    eyes(c, 11, 11, 9, 2, single=True)


# ================================================================ DRAGON: the hoard line

def coin_pile(c, cx, w, h, role='accent', glint='accent2'):
    c.poly([(cx - w, GROUND), (cx - w * 0.5, GROUND - h), (cx + w * 0.5, GROUND - h), (cx + w, GROUND)], role)
    for (dx, dy) in ((-0.6, 0.3), (-0.1, 0.7), (0.4, 0.4), (0.2, 0.15), (-0.35, 0.55)):
        c.set(cx + dx * w, GROUND - dy * h, glint)


@design('hoardling')
def hoardling(c, f):
    """A little dragon asleep on a pile of coins and buttons, hugging its favourite coin."""
    coin_pile(c, 17, 13, 6)
    c.line(5, 29, 29, 29, 'accent3')
    # tail wrapped round the pile
    tube(c, [(24, 21), (28, 22), (29, 25)], 1.8, 0.9, 'body')
    # body curled on top
    c.ellipse(18, 19, 7, 4.5, 'body')
    c.ellipse(16, 21, 4.5, 2, 'belly')
    # stubby wings
    c.poly([(19, 15), (24, 10), (25, 15), (22, 17)], 'accent3')
    # big head resting, sleepy smile
    c.ellipse(10, 17, 5, 4.2, 'body')
    c.poly([(7, 17), (3, 19), (7, 21)], 'body')
    c.poly([(11, 13), (13, 9), (14, 14)], 'belly'); c.poly([(8, 14), (8, 10), (11, 13)], 'belly')   # horn nubs
    eyes(c, 9, 9, 16, 2, sleepy=True, single=True)
    c.set(4, 19, 'black')
    # the coin it hugs
    c.ellipse(11, 22, 2.4, 2.4, 'accent2')
    c.set(11, 22, 'accent')


@design('goldwyrm')
def goldwyrm(c, f):
    """A dragon sprawled over its treasure: every gem it keeps makes it mightier, and it keeps them all."""
    # the hoard
    coin_pile(c, 16, 16, 7)
    c.rect(20, 19, 27, 24, 'accent3'); c.rect(20, 19, 27, 20, 'accent')    # a chest
    c.set(23, 22, 'accent2')
    # tail coiled over the pile
    tube(c, [(22, 16), (28, 18), (30, 23), (27, 26)], 2.6, 1, 'body')
    # long body lying across the hoard
    oval(c, 16, 17, 9, 4.5, 0.05, 'body')
    oval(c, 14, 19.5, 6.5, 1.8, 0.05, 'belly')
    for (x, y) in ((14, 14), (18, 14), (22, 15)):
        c.set(x, y, 'accent2')                                               # gems set in its scales
    # forelegs, claws over a gem
    c.line(9, 18, 6, 23, 'body', 2)
    c.ellipse(4, 23.5, 1.6, 1.6, 'accent2')
    # folded wing
    c.poly([(15, 13), (21, 4), (27, 8), (24, 9), (26, 13), (20, 14)], 'accent3')
    c.line(16, 13, 21, 5, 'body')
    # head raised and watchful, swept horns
    tube(c, [(10, 15), (7, 10)], 2.6, 2.2, 'body')
    c.ellipse(6, 8.5, 3.6, 3, 'body')
    c.poly([(4, 8), (-0.5, 10), (4, 11)], 'body')
    c.poly([(7, 6), (12, 1), (9, 7)], 'accent'); c.poly([(5, 6), (6, 1), (7, 6)], 'accent')
    eyes(c, 5, 5, 8, 2, fierce=True, single=True)
    c.set(0, 9, 'black')


# ================================================================ DRAGON: the fortress turtle line

@design('carapling')
def carapling(c, f):
    """A dragon hatchling still wearing its rocky egg as a shell; the shell grows thicker with every knock."""
    floor_shadow(c, 16, 11)
    # legs
    for x in (10, 21):
        c.rect(x, 25, x + 3, 29, 'body')
    # the craggy shell: an egg-rock with spikes
    c.ellipse(17, 20, 9, 7, 'belly')
    for (x, y) in ((11, 15), (16, 12), (21, 13), (25, 17)):
        c.poly([(x - 2, y + 2), (x, y - 2.5), (x + 2, y + 2)], 'accent')
    c.line(9, 22, 13, 18, 'accent3'); c.line(13, 18, 15, 21, 'accent3'); c.line(18, 16, 22, 21, 'accent3')
    c.ellipse(17, 25, 8.5, 2, 'accent')
    # head peeking out, little horns
    c.ellipse(7, 21, 4, 3.6, 'body')
    c.poly([(4, 21), (1, 23), (4, 24)], 'body')
    c.poly([(6, 18), (5, 14), (8, 18)], 'accent'); c.poly([(9, 18), (10, 15), (10.5, 19)], 'accent')
    eyes(c, 6, 6, 20, 3, single=True)
    # stubby tail
    c.poly([(25, 24), (30, 26), (25, 27)], 'body')


@design('tortarrak')
def tortarrak(c, f):
    """A walking fortress: a dragon-tortoise whose shell carries battlements and towers no army has breached."""
    floor_shadow(c, 16, 15)
    # pillar legs
    for x in (7, 22):
        c.rect(x, 24, x + 4, 29, 'body')
        c.line(x, 29, x + 4, 29, 'accent3')
    # the shell: a stone keep with battlements and two towers
    c.ellipse(17, 20, 12, 7, 'belly')
    c.rect(7, 11, 27, 20, 'belly')
    for x in range(7, 27, 3):
        c.rect(x, 9, x + 1, 11, 'belly')
    c.rect(9, 5, 13, 11, 'belly'); c.rect(21, 3, 25, 11, 'belly')
    for x in (9, 11, 13, 21, 23, 25):
        c.set(x, 4 if x > 20 else 6, 'belly')
    c.poly([(21, 3), (23, 0), (25, 3)], 'accent')                          # a pennant roof
    for y in (14, 18, 22):
        c.line(6, y, 28, y, 'accent3')
    for (x, y) in ((10, 12), (15, 16), (20, 12), (25, 16), (12, 20), (22, 20)):
        c.line(x, y, x, y + 2, 'accent3')
    c.rect(11, 7, 11, 8, 'accent3'); c.rect(23, 6, 23, 7, 'accent3')       # arrow slits
    c.ellipse(17, 26, 11, 1.8, 'accent')                                   # the shell rim
    # the dragon head: horned, heavy jawed
    c.ellipse(5, 19, 4.6, 4, 'body')
    c.poly([(2, 19), (-0.5, 22), (4, 23)], 'body')
    c.poly([(5, 16), (2, 11), (7, 15)], 'accent'); c.poly([(7, 16), (8, 11), (9, 17)], 'accent')
    eyes(c, 5, 5, 18, 2, fierce=True, single=True)
    c.line(0, 22, 4, 22, 'black')
    # spiked tail
    c.poly([(27, 23), (31, 25), (28, 27)], 'body'); c.set(31, 24, 'accent')


# ================================================================ DRAGON: the meteor line

@design('cometling')
def cometling(c, f):
    """A little dragon that fell from the sky as a glowing pebble: it still tumbles about with a smouldering tail."""
    floor_shadow(c, 13, 7)
    # the comet tail streaming up and back
    c.poly([(16, 15), (31, 1), (28, 9), (31, 11), (21, 20)], 'accent')
    c.poly([(17, 16), (28, 5), (22, 17)], 'accent2')
    # round rocky body, curled mid-tumble
    c.ellipse(13, 20, 7, 6.5, 'body')
    c.ellipse(11, 22, 4, 3.5, 'belly')
    for (x, y) in ((16, 16), (18, 21), (14, 25)):
        c.set(x, y, 'accent3')
    # stubby legs and wing nubs
    c.rect(9, 26, 10, 28, 'body'); c.rect(15, 26, 16, 28, 'body')
    c.poly([(16, 15), (20, 11), (19, 17)], 'body_d')
    # head with a star-shaped crest
    c.ellipse(8, 15, 4, 3.6, 'body')
    c.poly([(5, 15), (2, 17), (5, 18)], 'body')
    sparkle(c, 9, 10, 'accent2')
    eyes(c, 7, 7, 15, 3, single=True)


@design('meteorake')
def meteorake(c, f):
    """A dragon in a power dive, wings swept back tight, trailing fire like a falling star."""
    floor_shadow(c, 8, 6)
    # the fiery trail behind, from the upper right
    c.poly([(18, 12), (31, -1), (31, 7), (28, 9), (31, 13), (22, 17)], 'accent')
    c.poly([(20, 12), (30, 3), (26, 10), (22, 15)], 'accent2')
    # tail
    tube(c, [(18, 13), (24, 8), (28, 4)], 2, 0.8, 'body')
    # swept-back wings, near and far
    c.poly([(13, 14), (27, 9), (22, 13), (25, 15), (17, 18)], 'accent3')
    c.poly([(11, 20), (27, 19), (22, 22), (24, 25), (15, 23)], 'accent3')
    c.line(13, 15, 26, 10, 'body'); c.line(12, 20, 26, 19, 'body')
    # sleek body on the diagonal
    oval(c, 14, 17, 7, 3.6, -0.7, 'body')
    oval(c, 12.5, 19, 4.5, 1.6, -0.7, 'belly')
    # head leading the dive
    oval(c, 7, 23, 4.2, 3.2, -0.7, 'body')
    c.poly([(5, 24), (0, 29), (4, 28), (7, 26)], 'body')
    c.poly([(9, 20), (14, 16), (11, 21)], 'belly')                       # horns swept back
    eyes(c, 6, 6, 22, 2, fierce=True, single=True)
    c.set(5, 19, 'accent2'); c.set(6, 18, 'accent2')                      # the ember on its brow

@design('astrawyrm')
def astrawyrm(c, f):
    """It crashes down from the stars: a great dragon landing in a crater, wings of night sky spread, meteors at its back."""
    # the crater
    c.ellipse(16, 29, 15, 2.4, 'accent3')
    for x in (2, 29):
        c.poly([(x - 2, 29), (x, 25), (x + 2, 29)], 'belly')
    # wings of the night sky, spread wide, with stars
    for sx in (-1, 1):
        c.poly([(16 + sx * 3, 12), (16 + sx * 9, 1), (16 + sx * 16, 4), (16 + sx * 11, 8), (16 + sx * 16, 12),
                (16 + sx * 10, 13), (16 + sx * 13, 19), (16 + sx * 4, 17)], 'accent3')
        for (dx, dy) in ((9, 5), (13, 8), (11, 12)):
            c.set(16 + sx * dx, dy, 'accent2')
        c.line(16 + sx * 3, 12, 16 + sx * 10, 1, 'body')
    # meteors streaking past behind
    for (x, y) in ((4, 19), (27, 20)):
        c.ellipse(x, y, 1.6, 1.6, 'accent')
        c.line(x + 1, y - 1, x + 4, y - 4, 'accent2')
    # powerful body, standing
    oval(c, 16, 19, 6.5, 7, 0, 'body')
    c.ellipse(15, 21, 3.6, 5, 'belly')
    for y in (18, 21, 24):
        c.line(13, y, 17, y, 'body')
    c.rect(10, 24, 13, 29, 'body'); c.rect(19, 24, 22, 29, 'body')
    c.line(9, 29, 13, 29, 'accent'); c.line(19, 29, 23, 29, 'accent')
    # arms, claws flexed
    c.line(11, 17, 7, 21, 'body', 2); c.line(21, 17, 25, 21, 'body', 2)
    # head with a crown of meteor horns
    c.ellipse(16, 9, 4.4, 3.8, 'body')
    c.poly([(13, 10), (9, 12), (14, 13)], 'body')
    for (x, y, dx) in ((13, 6, -3), (16, 5, 0), (19, 6, 3)):
        c.line(x, y, x + dx, y - 5, 'accent', 1)
        c.ellipse(x + dx, y - 5, 1.2, 1.2, 'accent2')
    eyes(c, 14, 18, 9, 2, fierce=True)
    c.line(13, 12, 18, 12, 'black')


# ================================================================ COLORLESS: the capybara line

@design('capyrest')
def capyrest(c, f):
    """A capybara so calm that birds nap on its head; it balances a little orange there too."""
    floor_shadow(c, 16, 13)
    # a barrel body, sitting
    c.poly([(6, 14), (24, 13), (28, 18), (28, 27), (6, 27)], 'body')
    c.ellipse(17, 25, 9, 3, 'body')
    c.rect(8, 26, 11, 29, 'body'); c.rect(21, 26, 24, 29, 'body')
    c.line(7, 29, 11, 29, 'accent3'); c.line(20, 29, 24, 29, 'accent3')
    # the blunt, square head
    c.rect(2, 12, 13, 21, 'body')
    c.rect(1, 15, 3, 21, 'body')
    c.ellipse(11, 11, 1.6, 1.4, 'body')                                    # small ear
    c.rect(1, 17, 2, 18, 'black')                                          # nostril
    c.line(6, 15, 8, 15, 'black')                                          # half-closed, content eye
    c.line(3, 20, 6, 20, 'accent3')
    # the orange on its head, with a leaf
    c.ellipse(7, 9, 2.6, 2.4, 'accent')
    c.poly([(8, 6.5), (11, 5), (9.5, 7.5)], 'accent2')


@design('capybaron')
def capybaron(c, f):
    """Wherever it soaks a crowd gathers: a great capybara in its own hot spring, towel folded on its head."""
    # the hot spring: a stone rim and steaming water
    c.ellipse(16, 25, 15, 5, 'accent3')
    c.ellipse(16, 24.5, 13, 3.6, 'belly')
    # the big capybara, chest-deep
    c.poly([(5, 8), (24, 7), (29, 14), (28, 24), (6, 24)], 'body')
    c.rect(1, 9, 13, 19, 'body')
    c.rect(0, 13, 2, 19, 'body')
    c.ellipse(11, 7.5, 1.8, 1.5, 'body')
    c.rect(0, 15, 1, 16, 'black')
    c.line(5, 12, 7, 12, 'black')
    c.line(1, 18, 5, 18, 'accent3')
    c.ellipse(16, 24.5, 13, 1.4, 'belly')                                  # the waterline
    # a folded towel on its head
    c.rect(3, 4, 11, 7, 'accent2')
    c.line(3, 5, 11, 5, 'white')
    # a little bird guest on its back, and an orange floating by
    c.ellipse(22, 5, 2.2, 1.8, 'accent')
    c.poly([(20, 5), (18, 6), (20, 6)], 'accent2'); c.set(21, 4, 'black')
    c.ellipse(26, 23, 1.8, 1.6, 'accent')
    for x in (26, 30):                                                     # steam
        c.line(x, 6, x + 1, 3, 'white'); c.line(x + 1, 3, x, 0, 'white')


# ================================================================ COLORLESS: the chameleon line

@design('blankeleon')
def blankeleon(c, f):
    """A blank white chameleon on a twig: a living canvas waiting to take on the colours around it."""
    # the twig
    c.line(2, 25, 31, 23, 'accent3', 2)
    c.line(24, 23, 28, 19, 'accent3')
    # curled tail
    ring(c, 25, 28, 2.6, 2.4, 'body', 1.6)
    c.line(21, 22, 24, 26, 'body', 2)
    # body hunched over the twig, a ridge of little scales
    oval(c, 16, 18, 7, 4.8, 0, 'body')
    for x in (11, 14, 17, 20):
        c.poly([(x - 1, 14), (x, 12), (x + 1, 14)], 'body')
    # grasping feet
    c.line(11, 21, 10, 24, 'body', 2); c.line(19, 21, 20, 24, 'body', 2)
    # head: a triangle with a helmet casque sweeping back, and a turret eye
    c.poly([(2, 18), (8, 12), (13, 10), (12, 20), (4, 20)], 'body')
    c.line(8, 12, 12, 17, 'accent')
    ring(c, 7, 16, 2.2, 2.2, 'accent3', 1.2)
    c.rect(6, 16, 7, 16, 'black')
    c.line(8, 12, 13, 10, 'accent')
    c.line(2, 19, 6, 19, 'accent3')
    # a splash of colour starting at the tail tip
    c.set(25, 26, 'accent2'); c.set(26, 26, 'accent2')

@design('chromeleon')
def chromeleon(c, f):
    """A chameleon whose bands shift to match its foe, leaving it no weak colour to strike."""
    # the branch
    c.line(0, 26, 31, 24, 'accent3', 2)
    # curled tail, banded
    ring(c, 27, 21, 3.4, 3.4, 'body', 1.8)
    c.line(22, 21, 26, 24, 'body', 2)
    # body
    oval(c, 16, 18, 8.5, 5.6, -0.05, 'body')
    # shifting colour bands
    for (i, x) in enumerate((10, 14, 18, 22)):
        role = ('accent', 'accent2', 'accent', 'accent2')[i]
        c.poly([(x - 1, 13), (x + 1.5, 13), (x + 2, 23), (x - 0.5, 23)], role)
    # a sail-like dorsal crest
    for (x, h) in ((11, 3), (14, 4), (17, 4), (20, 3)):
        c.poly([(x - 1.5, 13), (x, 13 - h), (x + 1.5, 13)], 'body')
    # feet gripping the branch
    c.line(11, 22, 9, 25, 'body', 2); c.line(21, 22, 22, 25, 'body', 2)
    # a tall helmet casque sweeping back, turret eye, tongue ready
    c.poly([(1, 18), (8, 10), (15, 6), (13, 20), (3, 21)], 'body')
    c.line(8, 10, 13, 17, 'accent')
    ring(c, 6, 16, 2.4, 2.4, 'accent2', 1.3)
    c.rect(5, 16, 6, 16, 'black')
    c.line(1, 19, 6, 19, 'accent3')
    c.line(2, 20, 0, 22, 'mouth')


# ================================================================ METAL: the wind-up gift

@design('wrapsody')
def wrapsody(c, f):
    """A clockwork music box wrapped as a present: its tin head springs up from the lid, its key winds a gift to pass on."""
    floor_shadow(c, 17, 11)
    # the wind-up key in its back, a big two-looped gold key
    c.rect(25, 19, 27, 20, 'accent2')
    for cy in (16.0, 23.0):
        c.ellipse(29.0, cy, 2.0, 2.4, 'accent2')
        c.set(29, int(cy), 'accent3')
    # clockwork feet, mid-step
    c.rect(11, 26, 13, 28, 'accent3'); c.rect(8, 29, 13, 29, 'body_d')
    c.rect(20, 26, 22, 28, 'accent3'); c.rect(19, 29, 24, 29, 'body_d')
    # the box, tied with ribbon, a lid seam and chrome rivets
    c.rect(9, 16, 25, 26, 'body')
    c.rect(8, 14, 26, 16, 'body')
    c.line(8, 17, 26, 17, 'accent3')
    c.rect(16, 14, 18, 26, 'accent')
    c.rect(9, 21, 25, 22, 'accent')
    for (x, y) in ((10, 19), (24, 19), (10, 25), (24, 25)):
        c.set(x, y, 'belly')
    # the spring neck popping out of the lid
    c.rect(16, 9, 18, 13, 'accent3')
    for y in (10, 12):
        c.line(15, y, 19, y, 'body_d')
    # the round tin head, a painted face with rosy cheeks
    c.ellipse(17, 6, 5.2, 4.0, 'belly')
    c.line(12, 9, 22, 9, 'body_d')
    eyes(c, 14, 18, 5, 2)
    c.set(13, 7, 'accent'); c.set(21, 7, 'accent')
    c.rect(16, 8, 17, 8, 'black')
    # a ribbon bow crowning the head, gold knot at its heart
    c.ellipse(13.5, 1.5, 2.4, 1.5, 'accent'); c.ellipse(20.5, 1.5, 2.4, 1.5, 'accent')
    c.rect(16, 1, 17, 2, 'accent2')
