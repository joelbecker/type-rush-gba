# Procedural pixel-art renderer for the game's original creature roster.
# Each creature is composed of primitives on a 32x32 canvas (later scaled 2x),
# then automatically outlined and shaded.

import math

W = H = 32
GROUND = 30


def lerp(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


class Canvas:
    def __init__(self):
        self.px = [[None] * W for _ in range(H)]

    def set(self, x, y, role):
        x = int(round(x)); y = int(round(y))
        if 0 <= x < W and 0 <= y < H:
            self.px[y][x] = role

    def get(self, x, y):
        if 0 <= x < W and 0 <= y < H:
            return self.px[y][x]
        return None

    def ellipse(self, cx, cy, rx, ry, role):
        for y in range(H):
            for x in range(W):
                dx = (x + 0.5 - cx) / max(rx, 0.1)
                dy = (y + 0.5 - cy) / max(ry, 0.1)
                if dx * dx + dy * dy <= 1.0:
                    self.px[y][x] = role

    def rect(self, x0, y0, x1, y1, role):
        for y in range(int(y0), int(y1) + 1):
            for x in range(int(x0), int(x1) + 1):
                self.set(x, y, role)

    def poly(self, pts, role):
        xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
        for y in range(max(0, int(min(ys))), min(H, int(max(ys)) + 1)):
            for x in range(max(0, int(min(xs))), min(W, int(max(xs)) + 1)):
                if _inside(x + 0.5, y + 0.5, pts):
                    self.px[y][x] = role

    def line(self, x0, y0, x1, y1, role, thick=1):
        n = int(max(abs(x1 - x0), abs(y1 - y0)) * 2) + 1
        for i in range(n + 1):
            t = i / n
            x = x0 + (x1 - x0) * t; y = y0 + (y1 - y0) * t
            if thick == 1:
                self.set(x, y, role)
            else:
                self.rect(x - thick // 2, y - thick // 2, x - thick // 2 + thick - 1, y - thick // 2 + thick - 1, role)


def _inside(x, y, pts):
    c = False
    n = len(pts)
    j = n - 1
    for i in range(n):
        xi, yi = pts[i]; xj, yj = pts[j]
        if ((yi > y) != (yj > y)) and (x < (xj - xi) * (y - yi) / (yj - yi + 1e-9) + xi):
            c = not c
        j = i
    return c


# ---------------------------------------------------------------- features

def flame(c, x, y, s, role='accent', role2='accent2'):
    # flame pointing up, base at (x,y), height ~ 2.2*s
    c.poly([(x - s, y), (x - s * 0.9, y - s), (x - s * 0.3, y - s * 1.4), (x, y - s * 2.3),
            (x + s * 0.4, y - s * 1.3), (x + s * 0.9, y - s * 1.6), (x + s, y - s * 0.5), (x + s * 0.7, y)], role)
    c.ellipse(x, y - s * 0.5, s * 0.5, s * 0.6, role2)


def leaf(c, x, y, dx, dy, s, role='accent'):
    # leaf from (x,y) pointing to direction (dx,dy)
    L = math.hypot(dx, dy); ux, uy = dx / L, dy / L; px_, py_ = -uy, ux
    pts = []
    for i in range(9):
        t = i / 8
        w = math.sin(t * math.pi) * s * 0.45
        pts.append((x + ux * s * t + px_ * w, y + uy * s * t + py_ * w))
    for i in range(8, -1, -1):
        t = i / 8
        w = math.sin(t * math.pi) * s * 0.45
        pts.append((x + ux * s * t - px_ * w, y + uy * s * t - py_ * w))
    c.poly(pts, role)


def eyes(c, x0, x1, y, size=2, fierce=False, sleepy=False, single=False):
    pts = [x0] if single else [x0, x1]
    for ex in pts:
        if sleepy:
            c.rect(ex - 1, y, ex + 1, y, 'black')
            continue
        if size >= 3:
            c.rect(ex - 1, y - 1, ex + 1, y + 1, 'black')
            c.set(ex - 1, y - 1, 'white')
        else:
            c.rect(ex, y - 1, ex, y, 'black')
            c.set(ex, y - 1, 'white') if size == 2 and False else None
            c.rect(ex, y - 1, ex + (1 if size == 2 else 0), y, 'black')
            c.set(ex, y - 1, 'white')
        if fierce:
            if ex == x0 and not single:
                c.line(ex - 2, y - 3, ex + 1, y - 2, 'black')
            else:
                c.line(ex - 1, y - 2, ex + 2, y - 3, 'black')


def mouth(c, x, y, w=2, open_=False):
    if open_:
        c.rect(x - w // 2, y, x + w // 2, y + 1, 'mouth')
        c.rect(x - w // 2, y - 0, x + w // 2, y, 'black')
    else:
        c.rect(x - w // 2, y, x + w // 2, y, 'black')


def spikes(c, xs, y, h, role='accent'):
    for x in xs:
        c.poly([(x - 1.6, y), (x + 1.6, y), (x, y - h)], role)


def horn(c, x, y, h, lean=0, role='accent'):
    c.poly([(x - 1.5, y), (x + 1.5, y), (x + lean, y - h)], role)


def ears_pointy(c, x0, x1, y, h, role='body', inner='belly'):
    for x, l in ((x0, -1), (x1, 1)):
        c.poly([(x - 2.5, y + 1), (x + 2.5, y + 1), (x + l * 1.5, y - h)], role)
        c.poly([(x - 1, y + 1), (x + 1, y + 1), (x + l * 1.2, y - h + 2.5)], inner)


def ears_long(c, x0, x1, y, h, role='body', inner='belly'):
    for x, l in ((x0, -1), (x1, 1)):
        c.ellipse(x + l * 1.5, y - h / 2, 2.0, h / 2 + 0.5, role)
        c.ellipse(x + l * 1.5, y - h / 2, 0.8, h / 2 - 1.5, inner)


def wings(c, cx, y, span, h, role='accent'):
    for s in (-1, 1):
        c.poly([(cx + s * 2, y), (cx + s * span, y - h), (cx + s * span * 0.8, y - h * 0.3),
                (cx + s * span * 0.95, y + h * 0.2), (cx + s * span * 0.5, y + 1)], role)


def tail(c, x0, y0, x1, y1, thick=2, role='body'):
    c.line(x0, y0, x1, y1, role, thick)


def sparkle(c, x, y, role='white'):
    c.set(x, y, role); c.set(x - 1, y, role); c.set(x + 1, y, role); c.set(x, y - 1, role); c.set(x, y + 1, role)


def bolt(c, x, y, s, role='accent'):
    c.poly([(x, y), (x + s, y - s * 1.2), (x + s * 0.4, y - s * 1.2), (x + s * 1.2, y - s * 2.4),
            (x - s * 0.3, y - s * 0.9), (x + s * 0.3, y - s * 0.9)], role)


# ---------------------------------------------------------------- body plans

def quad(c, size, f):
    """Four-legged critter facing left-ish (front view 3/4)."""
    bw = 6 + size * 2.2; bh = 4 + size * 1.3
    cy = GROUND - 3 - bh
    cx = 17
    hr = 4 + size * 0.9
    hx = cx - bw * 0.55; hy = cy - bh * 0.5 - hr * 0.2
    if f.get('tail_flame'):
        tail(c, cx + bw * 0.8, cy, cx + bw + 1, cy - 4, 2)
        flame(c, cx + bw + 1, cy - 4, 1.6 + size * 0.4)
    if f.get('tail'):
        tail(c, cx + bw * 0.8, cy, cx + bw + 2, cy - 3 - size, 2)
    if f.get('back_tree'):
        c.rect(cx - 0.5, cy - bh - 1, cx + 1.5, cy - bh + 3, 'accent2')
        c.ellipse(cx + 1, cy - bh - 4 - size, 6 + size, 4 + size, 'accent')
    if f.get('back_bud'):
        c.ellipse(cx + 1, cy - bh * 0.9, 3.5, 3.5, 'accent2')
        for a in range(5):
            ang = a * 2 * math.pi / 5 - math.pi / 2
            c.ellipse(cx + 1 + math.cos(ang) * 3.8, cy - bh * 0.9 + math.sin(ang) * 3, 2.2, 2.2, 'accent')
        c.ellipse(cx + 1, cy - bh * 0.9, 1.5, 1.5, 'accent2')
    if f.get('mane_flame'):
        flame(c, hx + 3, hy - hr + 2, 2.5 + size * 0.5)
        flame(c, hx + 7, hy - hr + 4, 2 + size * 0.4)
    if f.get('spikes'):
        spikes(c, [cx - bw * 0.3, cx + bw * 0.1, cx + bw * 0.5], cy - bh + 1, 3 + size)
    # legs
    for lx in (cx - bw * 0.6, cx - bw * 0.15, cx + bw * 0.3, cx + bw * 0.7):
        c.rect(lx - 1, cy + bh * 0.5, lx + 1, GROUND, 'body')
    c.ellipse(cx, cy, bw, bh, 'body')
    c.ellipse(cx - 1, cy + bh * 0.35, bw * 0.6, bh * 0.45, 'belly')
    # head
    if f.get('ears') == 'pointy':
        ears_pointy(c, hx - hr * 0.55, hx + hr * 0.55, hy - hr * 0.6, 3 + size)
    if f.get('ears') == 'long':
        ears_long(c, hx - hr * 0.4, hx + hr * 0.4, hy - hr * 0.6, 4 + size * 1.5)
    if f.get('horn'):
        horn(c, hx, hy - hr + 1, 3 + size * 1.5, lean=1)
    c.ellipse(hx, hy, hr, hr * 0.9, 'body')
    if f.get('sprout'):
        c.line(hx + 1, hy - hr, hx + 1, hy - hr - 2, 'accent2')
        leaf(c, hx + 1, hy - hr - 2, -3, -1, 4, 'accent')
        leaf(c, hx + 1, hy - hr - 2, 3, -2, 4, 'accent')
    c.ellipse(hx - 1, hy + hr * 0.45, hr * 0.55, hr * 0.35, 'belly')
    eyes(c, hx - hr * 0.45, hx + hr * 0.35, hy - 1, 2 if size < 2 else 3, fierce=f.get('fierce'))
    mouth(c, hx - 0.5, hy + hr * 0.45, 2, open_=f.get('fangs'))
    if f.get('fangs'):
        c.set(hx - 1.5, hy + hr * 0.45 + 1, 'white'); c.set(hx + 0.5, hy + hr * 0.45 + 1, 'white')


def biped(c, size, f):
    compact = f.get('compact')   # stocky: shorter body, head low between the shoulders
    bw = 4 + size * 1.6; bh = 6 + size * (1.5 if compact else 2.2)
    cx = 16
    cy = GROUND - 3 - bh
    hr = 4 + size * 0.9
    hy = cy - bh * 0.6 - hr * 0.3 if compact else cy - bh * 0.75 - hr * 0.5
    if f.get('wings'):
        wings(c, cx, cy - bh * 0.4, 8 + size * 3, 5 + size * 2)
    if f.get('tail_flame'):
        tail(c, cx + bw * 0.6, cy + bh * 0.5, cx + bw + 3, cy, 2)
        flame(c, cx + bw + 3, cy, 1.6 + size * 0.5)
    if f.get('tail'):
        tail(c, cx + bw * 0.5, cy + bh * 0.4, cx + bw + 4, cy + bh * 0.1 - size, 2 + (size > 1))
    if f.get('big_tail'):
        c.ellipse(cx + bw + 2, cy + bh * 0.3, 3, 6, 'body')
    # legs
    for lx in (cx - bw * 0.45, cx + bw * 0.45):
        c.rect(lx - 1 - (size > 1), cy + bh * 0.6, lx + 1 + (size > 1), GROUND, 'body')
        c.rect(lx - 2 - (size > 1), GROUND - 1, lx + 1 + (size > 1), GROUND, 'body')
    c.ellipse(cx, cy, bw, bh, 'body')
    c.ellipse(cx, cy + bh * 0.2, bw * 0.6, bh * 0.6, 'belly')
    if f.get('belt'):
        # championship belt: a band with a big gold plate and a gem
        by = cy + bh * 0.3
        c.rect(cx - bw + 1, by - 1, cx + bw - 1, by + 1, 'accent')
        c.ellipse(cx, by, 3.2, 2.6, 'accent2')
        c.set(cx, by, 'white')
    # arms
    arm_role = 'accent' if f.get('fists') else 'body'
    for s in (-1, 1):
        ax = cx + s * (bw + 0.5)
        if f.get('victory') and s < 0:
            # raised fist: the left arm punches the air
            fx = cx - bw - 1.5
            fy = hy + 1
            c.line(cx - bw * 0.7, cy - bh * 0.3, fx, fy + 2, 'body', 2)
            if f.get('fists'):
                c.ellipse(fx, fy, 2.4 + size * 0.4, 2.4 + size * 0.4, arm_role)
            continue
        c.line(cx + s * bw * 0.7, cy - bh * 0.3, ax + s * 1.5, cy + bh * 0.15, 'body', 2)
        if f.get('fists'):
            c.ellipse(ax + s * 1.5, cy + bh * 0.2, 2.2 + size * 0.4, 2.2 + size * 0.4, arm_role)
    if f.get('spikes'):
        spikes(c, [cx - 3, cx, cx + 3], hy - hr + 1, 3 + size)
    if f.get('ears') == 'long':
        ear_len = 5 + size * 2
        if compact:
            ear_len = min(ear_len, hy - hr * 0.6)   # keep the tips on the canvas
        ears_long(c, cx - hr * 0.45, cx + hr * 0.45, hy - hr * 0.6, ear_len)
    if f.get('ears') == 'pointy':
        ears_pointy(c, cx - hr * 0.6, cx + hr * 0.6, hy - hr * 0.5, 3 + size)
    if f.get('horns'):
        horn(c, cx - hr * 0.6, hy - hr * 0.6, 3 + size * 1.5, lean=-2)
        horn(c, cx + hr * 0.6, hy - hr * 0.6, 3 + size * 1.5, lean=2)
    if f.get('headband'):
        # the knot's tails stream out behind the head
        c.line(cx + hr * 0.8, hy - hr * 0.45, cx + hr + 4, hy - hr * 0.1, 'accent', 2)
        c.line(cx + hr * 0.8, hy - hr * 0.45, cx + hr + 3, hy + hr * 0.4, 'accent', 1)
    c.ellipse(cx, hy, hr, hr * 0.9, 'body')
    if f.get('headband'):
        c.rect(cx - hr + 0.5, hy - hr * 0.55 - 1, cx + hr - 0.5, hy - hr * 0.55, 'accent')
    if f.get('cactus'):
        for (x, y) in ((cx - 2, hy - 1), (cx + 2, hy + 2), (cx - 1, cy), (cx + 2, cy + 3)):
            c.set(x, y, 'accent2')
        c.ellipse(cx, hy - hr - 0.5, 2, 1.5, 'accent')
    if f.get('mane_flame'):
        flame(c, cx, hy - hr + 2, 2 + size * 0.6)
    c.ellipse(cx, hy + hr * 0.45, hr * 0.6, hr * 0.35, 'belly')
    eyes(c, cx - hr * 0.4, cx + hr * 0.4 - 1, hy - 1, 2 if size < 2 else 3, fierce=f.get('fierce'))
    mouth(c, cx - 0.5, hy + hr * 0.4, 2, open_=f.get('fangs'))


def blob(c, size, f):
    rw = 6 + size * 2.3; rh = 5 + size * 2
    cx = 16; cy = GROUND - rh
    if f.get('wool'):
        for a in range(10):
            ang = a * 2 * math.pi / 10
            c.ellipse(cx + math.cos(ang) * rw * 0.85, cy + math.sin(ang) * rh * 0.8, 3 + size * 0.5, 3 + size * 0.5, 'accent')
    if f.get('ears') == 'long':
        ears_long(c, cx - rw * 0.4, cx + rw * 0.4, cy - rh * 0.7, 4 + size * 2)
    if f.get('ears') == 'pointy':
        ears_pointy(c, cx - rw * 0.55, cx + rw * 0.55, cy - rh * 0.7, 3 + size)
    if f.get('antenna'):
        c.line(cx - 2, cy - rh + 1, cx - 4, cy - rh - 4, 'black')
        c.line(cx + 2, cy - rh + 1, cx + 4, cy - rh - 4, 'black')
        c.ellipse(cx - 4, cy - rh - 4.5, 1.6, 1.6, 'accent')
        c.ellipse(cx + 4, cy - rh - 4.5, 1.6, 1.6, 'accent')
    if f.get('feet'):
        c.ellipse(cx - rw * 0.5, GROUND - 1, 2.5, 1.8, 'body')
        c.ellipse(cx + rw * 0.5, GROUND - 1, 2.5, 1.8, 'body')
    c.ellipse(cx, cy, rw, rh, 'body')
    if f.get('rocky'):
        for (x, y) in ((cx - rw * 0.5, cy - rh * 0.4), (cx + rw * 0.4, cy - rh * 0.5), (cx + rw * 0.6, cy + rh * 0.2)):
            c.ellipse(x, y, 1.6 + size * 0.4, 1.2 + size * 0.3, 'accent')
    if f.get('wool'):
        c.ellipse(cx, cy + 1, rw * 0.6, rh * 0.55, 'belly')
    elif not f.get('nobelly'):
        c.ellipse(cx, cy + rh * 0.4, rw * 0.65, rh * 0.45, 'belly')
    if f.get('fists'):
        for s in (-1, 1):
            c.ellipse(cx + s * (rw + 0.5), cy + 2, 2.5 + size * 0.5, 2.5 + size * 0.5, 'accent')
    if f.get('bow'):
        c.poly([(cx + 2, cy - rh + 1), (cx + 6, cy - rh - 2), (cx + 6, cy - rh + 3)], 'accent')
        c.poly([(cx + 10, cy - rh + 1), (cx + 6, cy - rh - 2), (cx + 6, cy - rh + 3)], 'accent')
        c.ellipse(cx + 6, cy - rh + 0.5, 1.2, 1.2, 'accent2')
    if f.get('gear'):
        for a in range(8):
            ang = a * math.pi / 4
            c.ellipse(cx + math.cos(ang) * rw * 0.95, cy + math.sin(ang) * rh * 0.95, 1.5, 1.5, 'body')
        c.ellipse(cx, cy - rh * 0.1, rw * 0.55, rh * 0.5, 'accent')
        c.ellipse(cx, cy - rh * 0.1, rw * 0.3, rh * 0.28, 'accent2')
    if f.get('spikes'):
        spikes(c, [cx - 4, cx, cx + 4], cy - rh + 1, 3 + size)
    ey = cy - rh * 0.15 if not f.get('gear') else cy - rh * 0.1
    if f.get('visor'):
        c.rect(cx - rw * 0.6, ey - 2, cx + rw * 0.6, ey + 1, 'black')
        c.rect(cx - rw * 0.4, ey - 1, cx - rw * 0.4 + 1, ey, 'accent2')
        c.rect(cx + rw * 0.3, ey - 1, cx + rw * 0.3 + 1, ey, 'accent2')
    elif f.get('cyclops'):
        c.ellipse(cx, ey, 3 + size, 3 + size, 'white')
        c.ellipse(cx, ey, 1.6 + size * 0.5, 1.6 + size * 0.5, 'accent2')
        c.ellipse(cx, ey, 0.8 + size * 0.3, 0.8 + size * 0.3, 'black')
    else:
        eyes(c, cx - rw * 0.35, cx + rw * 0.35 - 1, ey, 2 if size < 2 else 3,
             fierce=f.get('fierce'), sleepy=f.get('sleepy'))
        mouth(c, cx - 0.5, ey + 3 + size * 0.5, 2 + size, open_=f.get('fangs'))


def floater(c, size, f):
    rw = 5 + size * 2; rh = 5 + size * 1.8
    cx = 16; cy = 15 - size * 0.5
    # shadow
    c.ellipse(cx, GROUND - 0.5, rw * 0.6, 1.2, 'shadow')
    if f.get('wings'):
        wings(c, cx, cy, rw + 5, 5 + size)
    if f.get('ghost'):
        c.poly([(cx - rw, cy), (cx + rw, cy), (cx + rw * 0.8, cy + rh + 3), (cx + rw * 0.3, cy + rh + 1),
                (cx, cy + rh + 4), (cx - rw * 0.4, cy + rh + 1), (cx - rw, cy + rh + 3)], 'body')
    if f.get('petals'):
        for a in range(6):
            ang = a * math.pi / 3
            c.ellipse(cx + math.cos(ang) * rw * 0.95, cy + math.sin(ang) * rh * 0.95, 3 + size * 0.5, 3 + size * 0.5, 'accent')
    if f.get('tendrils'):
        for s in (-1, 0, 1):
            c.line(cx + s * rw * 0.5, cy + rh * 0.6, cx + s * rw * 0.7, cy + rh + 4, 'accent', 2)
    c.ellipse(cx, cy, rw, rh, 'body')
    if f.get('crown'):
        spikes(c, [cx - 3, cx, cx + 3], cy - rh + 1, 3 + size, 'accent')
    if f.get('ears') == 'pointy':
        ears_pointy(c, cx - rw * 0.55, cx + rw * 0.55, cy - rh * 0.6, 3 + size)
    if f.get('cyclops'):
        c.ellipse(cx, cy - 1, 3 + size, 2.5 + size, 'white')
        c.ellipse(cx, cy - 1, 1.6 + size * 0.5, 1.6 + size * 0.5, 'accent2')
        c.ellipse(cx, cy - 1, 0.8 + size * 0.2, 0.8 + size * 0.2, 'black')
    else:
        if not f.get('ghost'):
            c.ellipse(cx, cy + rh * 0.35, rw * 0.6, rh * 0.4, 'belly')
        eyes(c, cx - rw * 0.35, cx + rw * 0.35 - 1, cy - 1, 2 if size < 2 else 3, fierce=f.get('fierce'))
        mouth(c, cx - 0.5, cy + 2 + size * 0.5, 2, open_=f.get('fangs'))
    if f.get('sparkles'):
        for (x, y) in ((cx - rw - 3, cy - rh), (cx + rw + 2, cy - 2), (cx - rw - 1, cy + rh), (cx + rw, cy - rh - 2)):
            sparkle(c, x, y, 'accent2')


def bird(c, size, f):
    bw = 5 + size * 1.8; bh = 5 + size * 1.6
    cx = 17; cy = GROUND - 3 - bh
    hr = 3.5 + size * 0.8
    hx = cx - bw * 0.55; hy = cy - bh * 0.7
    # tail feathers
    c.poly([(cx + bw * 0.6, cy), (cx + bw + 5 + size, cy - 2 - size), (cx + bw + 4 + size, cy + 2)], 'accent')
    for lx in (cx - 2, cx + 2):
        c.rect(lx, cy + bh * 0.7, lx, GROUND, 'accent2')
        c.rect(lx - 1, GROUND, lx + 1, GROUND, 'accent2')
    c.ellipse(cx, cy, bw, bh, 'body')
    c.ellipse(cx - 1, cy + bh * 0.3, bw * 0.6, bh * 0.55, 'belly')
    # wing
    c.poly([(cx - 1, cy - bh * 0.3), (cx + bw + 1 + size, cy - bh * 0.6 - size), (cx + bw * 0.8, cy + bh * 0.4)], 'accent')
    if f.get('crest'):
        for i in range(2 + size):
            c.line(hx + 1, hy - hr + 1, hx + 2 + i * 2, hy - hr - 3 - size, 'accent', 1)
    c.ellipse(hx, hy, hr, hr, 'body')
    # beak
    c.poly([(hx - hr + 1, hy - 0.5), (hx - hr - 2 - size * 0.5, hy + 0.8), (hx - hr + 1, hy + 2)], 'accent2')
    eyes(c, hx - 0.5, hx, hy - 1, 2 if size < 2 else 3, fierce=f.get('fierce'), single=True)


def bug(c, size, f):
    bw = 6 + size * 2; bh = 4 + size * 1.5
    cx = 16; cy = GROUND - 2 - bh
    for i, lx in enumerate((cx - bw * 0.6, cx - bw * 0.2, cx + bw * 0.2, cx + bw * 0.6)):
        c.line(lx, cy + bh * 0.5, lx + (i - 1.5), GROUND, 'black')
    if f.get('wings'):
        c.ellipse(cx + 2, cy - bh - 1, bw * 0.6, bh * 0.6, 'white')
    c.ellipse(cx, cy, bw, bh, 'body')
    if f.get('stripes'):
        for sx in (cx - bw * 0.3, cx + bw * 0.1, cx + bw * 0.5):
            c.rect(sx, cy - bh + 1, sx + 1, cy + bh * 0.6, 'accent')
    if f.get('shell_line'):
        c.line(cx + 1, cy - bh + 1, cx + 1, cy + bh - 1, 'black')
    hx = cx - bw * 0.85; hy = cy - 1
    hr = 3 + size * 0.6
    if f.get('horn'):
        horn(c, hx, hy - hr + 1, 4 + size * 2, lean=-2)
    c.line(hx - 1, hy - hr + 1, hx - 3, hy - hr - 3, 'black')
    c.line(hx + 1, hy - hr + 1, hx + 2, hy - hr - 3, 'black')
    c.set(hx - 3, hy - hr - 4, 'accent'); c.set(hx + 2, hy - hr - 4, 'accent')
    c.ellipse(hx, hy, hr, hr, 'body')
    eyes(c, hx - 1, hx + 1, hy - 0.5, 2 if size < 2 else 3, fierce=f.get('fierce'))
    if f.get('bolt'):
        bolt(c, cx + 3, cy - bh + 2, 2 + size * 0.5)


def serpent(c, size, f):
    cx = 16
    th = 3 + size
    # coiled body: bottom coil + neck
    c.ellipse(cx + 2, GROUND - 3 - size, 8 + size * 2, 3 + size, 'body')
    c.ellipse(cx + 2, GROUND - 3 - size, 4 + size, 1.2 + size * 0.5, 'belly')
    c.line(cx - 4, GROUND - 4 - size, cx - 2, 11 - size, 'body', th)
    hr = 3.5 + size
    hx = cx - 3; hy = 10 - size * 1.5
    if f.get('wings'):
        wings(c, cx + 2, 16, 9 + size * 2, 6)
    if f.get('horns'):
        horn(c, hx - 1, hy - hr + 1, 3 + size, lean=1)
        horn(c, hx + 2, hy - hr + 1, 3 + size, lean=3)
    c.ellipse(hx, hy, hr + 1, hr, 'body')
    c.ellipse(hx - 2, hy + 1.5, hr * 0.6, hr * 0.4, 'belly')
    eyes(c, hx - 1, hx + 1.5, hy - 1, 2 if size < 2 else 3, fierce=f.get('fierce'))
    if f.get('fin'):
        spikes(c, [cx + 1, cx + 5, cx + 9], GROUND - 5 - size * 2, 3)


PLANS = {'quad': quad, 'biped': biped, 'blob': blob, 'floater': floater,
         'bird': bird, 'bug': bug, 'serpent': serpent}


# ---------------------------------------------------------------- shading / output

def render(spec):
    """Return list of frames; each frame 32x32 grid of roles (after outline/shade)."""
    c = Canvas()
    if spec['plan'] == 'custom':
        from art_custom import CUSTOM   # one hand-written draw function per species
        CUSTOM[spec['key']](c, spec.get('f', {}))
    else:
        PLANS[spec['plan']](c, spec['size'], spec.get('f', {}))
    base = c.px
    frames = [base, _squash(base)]
    return [_finish(fr) for fr in frames]


def _squash(px):
    # breathing frame: everything above the feet line shifts down one pixel
    out = [row[:] for row in px]
    for y in range(GROUND - 3, 0, -1):
        for x in range(W):
            out[y][x] = px[y - 1][x] if (px[y - 1][x] is not None or y < GROUND - 3) else px[y][x]
    out[0] = [None] * W
    return out


SHADE_ROLES = ('body', 'accent', 'belly')


def _finish(px):
    out = [[px[y][x] for x in range(W)] for y in range(H)]
    # shading
    for y in range(H):
        for x in range(W):
            r = px[y][x]
            if r in SHADE_ROLES:
                up = px[y - 1][x] if y > 0 else None
                left = px[y][x - 1] if x > 0 else None
                down = px[y + 1][x] if y < H - 1 else None
                right = px[y][x + 1] if x < W - 1 else None
                if (up is None or left is None) and r != 'belly':
                    out[y][x] = r + '_l'
                elif down is None or right is None or (r == 'body' and down not in (None, 'body', 'body_l', 'body_d')
                                                        and y > 2 and px[y - 1][x] == 'body' and False):
                    out[y][x] = r + '_d' if r != 'belly' else 'belly'
    # outline
    res = [row[:] for row in out]
    for y in range(H):
        for x in range(W):
            if out[y][x] is None:
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < W and 0 <= ny < H and px[ny][nx] not in (None, 'shadow'):
                        res[y][x] = 'outline'
                        break
    return res


def palette_for(spec, type_colors):
    body = spec['body']; belly = spec.get('belly', lerp(body, (255, 255, 255), 0.55))
    accent = spec.get('accent', type_colors[1]); accent2 = spec.get('accent2', (255, 230, 120))
    pal = {
        'outline': lerp(body, (0, 0, 0), 0.75),
        'body': body,
        'body_l': lerp(body, (255, 255, 255), 0.35),
        'body_d': lerp(body, (0, 0, 0), 0.3),
        'belly': belly,
        'accent': accent,
        'accent_l': lerp(accent, (255, 255, 255), 0.4),
        'accent_d': lerp(accent, (0, 0, 0), 0.3),
        'accent2': accent2,
        'black': (16, 16, 24),
        'white': (248, 248, 248),
        'mouth': (200, 60, 80),
        'shadow': (0, 0, 0),
        'accent3': spec.get('accent3', lerp(accent, (0, 0, 0), 0.45)),   # a deep extra colour (no shades)
    }
    return pal
