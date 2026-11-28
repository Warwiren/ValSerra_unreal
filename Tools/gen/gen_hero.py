"""Héros provisoire « La Voyageuse » — planche 8x8 de cellules 48x48 (384x384).

Personnage original dessiné procéduralement pour ce laboratoire (licence CC0,
voir Docs/ASSETS_ET_LICENCES.md). Il sert à valider le PIPELINE (filtrage,
pivot, directions, lumière, ombres, lisibilité à la distance caméra), pas la
direction artistique finale des personnages.

Disposition (doit rester alignée avec Source/.../VSSpriteLibrary.cpp) :
  ligne 0 idle_down (4)  ligne 1 idle_up (4)  ligne 2 idle_side (4)
  ligne 3 walk_down (6)  ligne 4 walk_up (6)  ligne 5 walk_side (6)
  ligne 6 attack_side (6)
  ligne 7 hurt_side (0-2), guard_side (3-4), victory (5-7)
"""
from __future__ import annotations

import math
from dataclasses import dataclass, field

import numpy as np

from pixel import Canvas, hex2rgb

CELL = 48
COLS, ROWS = 8, 8

P = {k: hex2rgb(v) for k, v in {
    'outline': '#2b1b26',
    'skin': '#f1c6a0', 'skin_s': '#d3937a', 'blush': '#e9a28e',
    'hair': '#b4552f', 'hair_s': '#7c3527', 'hair_h': '#dc7f4b',
    'cape': '#3b7c86', 'cape_s': '#27525f', 'cape_h': '#62a9a5',
    'tunic': '#e7dabd', 'tunic_s': '#b5a283',
    'leather': '#7b4a2d', 'leather_s': '#51301f',
    'boot': '#4b2f24', 'boot_h': '#6c4433',
    'metal': '#d4dde6', 'metal_s': '#8a95a6', 'metal_h': '#ffffff',
    'gold': '#e1b54f',
    'eye': '#2b1b26',
    'smear': '#fff6da', 'smear2': '#ffd98a',
}.items()}


@dataclass
class Pose:
    bob: int = 0            # décalage vertical du haut du corps (+ = vers le bas)
    lean: int = 0           # décalage horizontal du corps (profil)
    cape: int = 0           # balancement de la cape
    near_leg: tuple = (0, 0)  # (dx, lift) jambe proche / gauche écran (face)
    far_leg: tuple = (0, 0)
    near_hand: tuple | None = None  # position absolue de la main proche (profil)
    far_hand_dx: int = 0
    sword: float | None = None      # angle de l'épée tenue (degrés, 0 = vers la droite, 90 = haut)
    sheathed: bool = True
    smear: list = field(default_factory=list)  # [(angle0, angle1, rayon)]
    face: str = 'normal'    # normal | hurt | joy
    blink: bool = False
    glint: bool = False


# ---------------------------------------------------------------------------
# Vue de face (vers la caméra)
# ---------------------------------------------------------------------------

def draw_front(p: Pose) -> Canvas:
    c = Canvas(CELL, CELL)
    b = p.bob
    # Cape derrière les épaules
    c.poly([(16, 22 + b), (32, 22 + b), (34 + p.cape, 38), (14 + p.cape, 38)], P['cape_s'])
    # Jambes et bottes
    for (x0, (dx, lift)) in ((20, p.near_leg), (25, p.far_leg)):
        x = x0 + dx
        c.rect(x, 36, x + 2, 42 - lift, P['tunic_s'])
        c.rect(x, 42 - lift, x + 2, 45 - lift, P['boot'])
        c.put(x, 42 - lift, P['boot_h'])
    # Jupe de tunique
    c.poly([(18, 29 + b), (30, 29 + b), (31, 38), (17, 38)], P['tunic'])
    c.poly([(25, 29 + b), (30, 29 + b), (31, 38), (26, 38)], P['tunic_s'])
    # Buste
    c.rect(18, 22 + b, 29, 29 + b, P['tunic'])
    c.rect(26, 22 + b, 29, 29 + b, P['tunic_s'])
    # Ceinture et boucle
    c.rect(18, 29 + b, 29, 30 + b, P['leather'])
    c.rect(23, 29 + b, 24, 30 + b, P['gold'])
    # Bras (manches de cape) et mains
    la = int(round(p.far_hand_dx))
    c.rect(16, 23 + b, 17, 31 + b + la, P['cape'])
    c.rect(16, 32 + b + la, 17, 33 + b + la, P['skin'])
    c.rect(30, 23 + b, 31, 31 + b - la, P['cape_s'])
    c.rect(30, 32 + b - la, 31, 33 + b - la, P['skin_s'])
    # Écharpe
    c.rect(17, 21 + b, 30, 23 + b, P['cape'])
    c.rect(17, 21 + b, 22, 21 + b, P['cape_h'])
    c.rect(27, 24 + b, 28, 27 + b, P['cape_s'])
    # Cou
    c.rect(22, 20 + b, 25, 20 + b, P['skin_s'])
    # Tête
    hy = 14 + b
    c.ellipse(24, hy, 7.6, 7.2, P['hair'])
    c.ellipse(24, hy + 1.8, 5.6, 5.2, P['skin'])
    c.rect(27, hy - 1, 29, hy + 6, P['skin_s'], mask=c.px[:, :, 0] == P['skin'][0])
    # Frange
    c.poly([(17, hy - 2), (31, hy - 2), (30, hy + 1), (27, hy - 0.5), (24, hy + 1.5), (21, hy - 0.5), (18, hy + 1)], P['hair'])
    c.rect(19, hy - 6, 23, hy - 5, P['hair_h'])
    c.put(18, hy - 4, P['hair_h'])
    # Mèches latérales
    c.rect(17, hy, 18, hy + 5, P['hair_s'])
    c.rect(29, hy, 30, hy + 5, P['hair_s'])
    # Tresse sur l'épaule
    for i, yy in enumerate(range(hy + 4, hy + 13, 2)):
        c.rect(30, yy, 31, yy + 1, P['hair'] if i % 2 == 0 else P['hair_s'])
    c.put(30, hy + 13, P['gold'])
    # Visage
    ey = hy + 2
    if p.blink or p.face == 'hurt':
        c.rect(20, ey + 1, 21, ey + 1, P['eye'])
        c.rect(26, ey + 1, 27, ey + 1, P['eye'])
    else:
        c.rect(21, ey, 21, ey + 1, P['eye'])
        c.rect(26, ey, 26, ey + 1, P['eye'])
    c.put(20, ey + 3, P['blush'])
    c.put(27, ey + 3, P['blush'])
    if p.face == 'joy':
        c.rect(23, ey + 4, 24, ey + 4, P['skin_s'])
    # Épée au fourreau : garde visible à la hanche
    if p.sheathed:
        c.rect(31, 29 + b, 32, 30 + b, P['leather_s'])
        c.put(32, 28 + b, P['gold'])
    c.outline(P['outline'], darken_from_neighbor=0.35)
    return c


# ---------------------------------------------------------------------------
# Vue de dos
# ---------------------------------------------------------------------------

def draw_back(p: Pose) -> Canvas:
    c = Canvas(CELL, CELL)
    b = p.bob
    for (x0, (dx, lift)) in ((20, p.near_leg), (25, p.far_leg)):
        x = x0 + dx
        c.rect(x, 36, x + 2, 42 - lift, P['tunic_s'])
        c.rect(x, 42 - lift, x + 2, 45 - lift, P['boot'])
    la = int(round(p.far_hand_dx))
    c.rect(16, 23 + b, 17, 31 + b - la, P['cape_s'])
    c.rect(16, 32 + b - la, 17, 33 + b - la, P['skin_s'])
    c.rect(30, 23 + b, 31, 31 + b + la, P['cape'])
    c.rect(30, 32 + b + la, 31, 33 + b + la, P['skin'])
    # Cape couvrant le dos
    c.poly([(17, 21 + b), (31, 21 + b), (33 + p.cape, 39), (15 + p.cape, 39)], P['cape'])
    c.poly([(26, 21 + b), (31, 21 + b), (33 + p.cape, 39), (27 + p.cape, 39)], P['cape_s'])
    c.rect(19, 23 + b, 24, 24 + b, P['cape_h'])
    # Épée en travers du dos (fourreau)
    if p.sheathed:
        c.line(18, 33 + b, 30, 25 + b, P['leather_s'])
        c.put(31, 24 + b, P['gold'])
    hy = 14 + b
    c.ellipse(24, hy, 7.6, 7.2, P['hair_s'])
    c.ellipse(23.2, hy - 0.6, 6.8, 6.6, P['hair'])
    c.rect(20, hy - 5, 24, hy - 4, P['hair_h'])
    # Tresse au centre
    for i, yy in enumerate(range(hy + 5, hy + 16, 2)):
        c.rect(23, yy, 24, yy + 1, P['hair'] if i % 2 == 0 else P['hair_s'])
    c.put(23, hy + 16, P['gold'])
    c.outline(P['outline'], darken_from_neighbor=0.35)
    return c


# ---------------------------------------------------------------------------
# Vue de profil (vers la droite)
# ---------------------------------------------------------------------------

def sword_points(hx, hy, angle, length=15):
    a = math.radians(angle)
    return hx + math.cos(a) * length, hy - math.sin(a) * length


def draw_sword(c: Canvas, hx, hy, angle, glint=False):
    tx, ty = sword_points(hx, hy, angle)
    c.line(hx, hy, tx, ty, P['metal'])
    # liseré sombre côté ombre
    a = math.radians(angle)
    ox, oy = math.sin(a) * 1.0, math.cos(a) * 1.0
    c.line(hx + ox * 0.9 + math.cos(a) * 3, hy + oy * 0.9 - math.sin(a) * 3, tx + ox * 0.9, ty + oy * 0.9, P['metal_s'])
    # garde et pommeau
    gx, gy = hx + math.cos(a) * 2, hy - math.sin(a) * 2
    c.line(gx - ox * 2, gy - oy * 2, gx + ox * 2, gy + oy * 2, P['gold'])
    c.put(hx - math.cos(a) * 2, hy + math.sin(a) * 2, P['leather_s'])
    if glint:
        c.put(tx, ty, P['metal_h'])


def draw_smear(c: Canvas, cx, cy, a0, a1, r):
    steps = 24
    for i in range(steps + 1):
        t = i / steps
        a = math.radians(a0 + (a1 - a0) * t)
        for k, rr in enumerate((r, r - 1, r - 2)):
            col = P['smear'] if k < 2 else P['smear2']
            if k == 2 and t < 0.4:
                continue
            c.put(cx + math.cos(a) * rr, cy - math.sin(a) * rr, col)


def draw_side(p: Pose) -> Canvas:
    c = Canvas(CELL, CELL)
    b, l = p.bob, p.lean
    # Cape flottant derrière (à gauche)
    c.poly([(19 + l, 21 + b), (24 + l, 21 + b), (22 + l + p.cape // 2, 37), (13 + l + p.cape, 37)], P['cape_s'])
    c.poly([(19 + l, 21 + b), (21 + l, 21 + b), (16 + l + p.cape, 35), (14 + l + p.cape, 36)], P['cape'])
    # Bras arrière
    c.rect(22 + l + p.far_hand_dx, 23 + b, 23 + l + p.far_hand_dx, 30 + b, P['cape_s'])
    c.rect(22 + l + p.far_hand_dx, 31 + b, 23 + l + p.far_hand_dx, 31 + b, P['skin_s'])
    # Jambe arrière (plus sombre) puis jambe avant
    for leg, shade in ((p.far_leg, True), (p.near_leg, False)):
        dx, lift = leg
        x = 22 + dx
        c.rect(x, 36, x + 2, 42 - lift, P['tunic_s'] if not shade else P['leather_s'])
        c.rect(x, 42 - lift, x + 3, 45 - lift, P['boot'] if not shade else P['outline'])
        if not shade:
            c.put(x + 3, 42 - lift, P['boot_h'])
    # Jupe
    c.poly([(20 + l, 29 + b), (28 + l, 29 + b), (29 + l // 2, 38), (19 + l // 2, 38)], P['tunic'])
    c.poly([(20 + l, 29 + b), (22 + l, 29 + b), (21 + l // 2, 38), (19 + l // 2, 38)], P['tunic_s'])
    # Buste
    c.rect(20 + l, 22 + b, 27 + l, 29 + b, P['tunic'])
    c.rect(20 + l, 22 + b, 21 + l, 29 + b, P['tunic_s'])
    c.rect(20 + l, 29 + b, 27 + l, 30 + b, P['leather'])
    c.put(27 + l, 29 + b, P['gold'])
    # Fourreau à la hanche gauche (arrière)
    if p.sheathed:
        c.line(20 + l, 30 + b, 13 + l, 35 + b, P['leather_s'])
        c.put(21 + l, 29 + b, P['gold'])
    else:
        c.line(20 + l, 30 + b, 15 + l, 33 + b, P['leather_s'])
    # Écharpe et pan flottant
    c.rect(19 + l, 21 + b, 27 + l, 23 + b, P['cape'])
    c.rect(22 + l, 21 + b, 26 + l, 21 + b, P['cape_h'])
    c.rect(17 + l + p.cape // 2, 22 + b, 19 + l, 23 + b, P['cape_s'])
    # Tête
    hx, hy = 24 + l, 14 + b
    c.ellipse(hx, hy, 6.8, 7.2, P['hair'])
    c.ellipse(hx + 2.4, hy + 1.8, 4.4, 5.0, P['skin'])
    c.poly([(hx - 5, hy - 3), (hx + 6, hy - 3), (hx + 6, hy - 1), (hx + 3, hy - 1.5), (hx + 1, hy + 1), (hx - 5, hy + 4)], P['hair'])
    c.rect(hx - 4, hy - 6, hx, hy - 5, P['hair_h'])
    c.rect(hx - 6, hy - 1, hx - 4, hy + 4, P['hair_s'])
    # Tresse dans le dos
    for i, yy in enumerate(range(hy + 4, hy + 12, 2)):
        c.rect(hx - 6 + (1 if i > 1 else 0), yy, hx - 5 + (1 if i > 1 else 0), yy + 1, P['hair'] if i % 2 == 0 else P['hair_s'])
    # Visage
    ex, ey = hx + 4, hy + 2
    if p.face == 'hurt' or p.blink:
        c.rect(ex - 1, ey + 1, ex, ey + 1, P['eye'])
    else:
        c.rect(ex, ey, ex, ey + 1, P['eye'])
    c.put(hx + 7, ey + 2, P['skin'])          # nez
    c.put(ex - 1, ey + 3, P['blush'])
    if p.face == 'joy':
        c.put(ex + 1, ey + 4, P['skin_s'])
    # Épée tenue
    nh = p.near_hand if p.near_hand else (25 + l, 31 + b)
    if p.smear:
        for a0, a1, r in p.smear:
            draw_smear(c, nh[0] - 2, nh[1], a0, a1, r)
    if p.sword is not None:
        draw_sword(c, nh[0], nh[1], p.sword, p.glint)
    # Bras avant (épaule -> main)
    sx, sy = 24 + l, 23 + b
    c.line(sx, sy, nh[0], nh[1] - 1, P['cape'], width=2)
    c.rect(nh[0] - 1, nh[1] - 1, nh[0], nh[1], P['skin'])
    c.outline(P['outline'], darken_from_neighbor=0.35)
    return c


# ---------------------------------------------------------------------------
# Planche
# ---------------------------------------------------------------------------

def walk_pose(i, n=6, side=False):
    ph = i / n * 2 * math.pi
    s = math.sin(ph)
    bob = -1 if abs(s) < 0.6 else 0
    if side:
        dx = int(round(3 * s))
        return Pose(bob=bob, near_leg=(dx, 1 if math.cos(ph) > 0.4 else 0), far_leg=(-dx, 1 if math.cos(ph) < -0.4 else 0),
                    near_hand=(25 - int(round(2 * s)), 31 + bob), far_hand_dx=int(round(1.5 * s)), cape=-1 - (i % 2))
    return Pose(bob=bob, near_leg=(0, 2 if s > 0.3 else 0), far_leg=(0, 2 if s < -0.3 else 0), far_hand_dx=int(round(1.4 * s)),
                cape=int(round(s)))


def build_sheet() -> np.ndarray:
    sheet = np.zeros((ROWS * CELL, COLS * CELL, 4), np.uint8)

    def place(row, col, canvas: Canvas):
        sheet[row * CELL:(row + 1) * CELL, col * CELL:(col + 1) * CELL] = canvas.px

    idle_bob = [0, 0, 1, 1]
    idle_cape = [0, 1, 1, 0]
    for i in range(4):
        place(0, i, draw_front(Pose(bob=idle_bob[i], cape=idle_cape[i], blink=(i == 3))))
        place(1, i, draw_back(Pose(bob=idle_bob[i], cape=idle_cape[i])))
        place(2, i, draw_side(Pose(bob=idle_bob[i], cape=-idle_cape[i], blink=(i == 3), near_hand=(25, 31 + idle_bob[i]))))
    for i in range(6):
        place(3, i, draw_front(walk_pose(i)))
        place(4, i, draw_back(walk_pose(i)))
        place(5, i, draw_side(walk_pose(i, side=True)))

    # Attaque (profil) : anticipation, armé, fente + traînée, accompagnement, retour, garde.
    attack = [
        Pose(lean=-1, bob=0, near_hand=(21, 22), sword=115, sheathed=False, cape=0),
        Pose(lean=-2, bob=1, near_hand=(19, 23), sword=165, sheathed=False, cape=1, near_leg=(2, 0), far_leg=(-2, 0)),
        Pose(lean=3, bob=1, near_hand=(33, 27), sword=-15, sheathed=False, cape=-3, near_leg=(4, 0), far_leg=(-3, 0),
             smear=[(150, -30, 13)]),
        Pose(lean=3, bob=1, near_hand=(32, 30), sword=-55, sheathed=False, cape=-3, near_leg=(4, 0), far_leg=(-3, 0),
             smear=[(60, -50, 13)]),
        Pose(lean=1, bob=0, near_hand=(29, 28), sword=10, sheathed=False, cape=-2, near_leg=(2, 0), far_leg=(-2, 0)),
        Pose(lean=0, bob=0, near_hand=(28, 28), sword=35, sheathed=False, cape=-1, glint=True),
    ]
    for i, pz in enumerate(attack):
        place(6, i, draw_side(pz))

    hurt = [
        Pose(lean=-2, bob=0, near_hand=(22, 30), face='hurt', cape=2, near_leg=(-1, 0)),
        Pose(lean=-3, bob=1, near_hand=(21, 31), face='hurt', cape=3, near_leg=(-2, 0), far_leg=(1, 0)),
        Pose(lean=-1, bob=3, near_hand=(24, 34), face='hurt', cape=1, near_leg=(2, 0), far_leg=(-2, 0)),
    ]
    for i, pz in enumerate(hurt):
        place(7, i, draw_side(pz))
    for i in range(2):
        place(7, 3 + i, draw_side(Pose(bob=1 + i % 2, near_hand=(28, 27), sword=95, sheathed=False, cape=-i,
                                       near_leg=(2, 0), far_leg=(-2, 0))))
    for i in range(3):
        place(7, 5 + i, draw_side(Pose(bob=-(i % 2), near_hand=(27, 15), sword=88, sheathed=False, face='joy',
                                       cape=-1 - i, glint=(i == 1))))
    return sheet


if __name__ == '__main__':
    import sys
    from pixel import save_png, upscale
    out = sys.argv[1] if len(sys.argv) > 1 else 'T_Hero_Sheet.png'
    s = build_sheet()
    save_png(out, s)
    save_png(out.replace('.png', '_preview.png'), upscale(s, 3))
