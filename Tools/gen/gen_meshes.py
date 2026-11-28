"""Maillages du laboratoire : 3 façades, accessoires, sol, végétation.

Géométrie originale générée une fois hors moteur (CC0). Les niveaux Unreal
placent ces maillages comme des StaticMeshActor ordinaires : la scène reste
entièrement éditable à la main dans Unreal (aucune reconstruction au lancement).

Conventions (repère Unreal, cm) : façade principale tournée vers -X (vers la
caméra), pivot au sol, au milieu de la façade (X=0, Y=0, Z=0).
"""
from __future__ import annotations

import math

import numpy as np

from meshkit import MeshBuilder

# Taille du motif (cm) par matériau — voir gen_textures.TEXTURES
TILE = {'cobble': 400, 'stone': 200, 'plaster': 200, 'timber': 100, 'roof': 200, 'planks': 200,
        'window': 100, 'metal': 50, 'grass': 200, 'dirt': 200, 'fabric': 100, 'dark': 100, 'glow': 100}

PREVIEW_COLORS = {'cobble': (.55, .52, .48), 'stone': (.6, .57, .52), 'plaster': (.86, .8, .68), 'timber': (.3, .2, .13),
                  'roof': (.6, .3, .2), 'planks': (.4, .28, .18), 'window': (.9, .7, .35), 'metal': (.2, .2, .23),
                  'grass': (.3, .45, .2), 'dirt': (.45, .35, .25), 'fabric': (.7, .25, .25), 'dark': (.05, .04, .04),
                  'glow': (1, .8, .4), 'foliage': (.3, .5, .2)}


# ---------------------------------------------------------------------------
# Éléments d'architecture
# ---------------------------------------------------------------------------

def wall_front(mb: MeshBuilder, x0, t, y0, y1, z0, z1, mat, openings):
    """Mur dont la face avant est le plan X = x0 (épaisseur t vers +X), percé d'ouvertures.

    openings : liste de dict(y0, y1, z0, z1, fill, depth). Les embrasures sont réelles
    (le mur est découpé en blocs), le remplissage est en retrait de `depth`.
    """
    ys = sorted({y0, y1, *[o['y0'] for o in openings], *[o['y1'] for o in openings]})
    zs = sorted({z0, z1, *[o['z0'] for o in openings], *[o['z1'] for o in openings]})
    for a, b in zip(ys[:-1], ys[1:]):
        for c, d in zip(zs[:-1], zs[1:]):
            ym, zm = (a + b) / 2, (c + d) / 2
            if any(o['y0'] < ym < o['y1'] and o['z0'] < zm < o['z1'] for o in openings):
                continue
            mb.box(x0, a, c, x0 + t, b, d, mat, TILE[mat])
    for o in openings:
        dp = o.get('depth', 20)
        fill = o['fill']
        mb.quad((x0 + dp, o['y0'], o['z1']), (x0 + dp, o['y1'], o['z1']), (x0 + dp, o['y1'], o['z0']), (x0 + dp, o['y0'], o['z0']),
                fill, uvs=None if fill != 'window' else [(0, 0), (1, 0), (1, 1.3), (0, 1.3)], tile=TILE[fill])


def window_dressing(mb, x0, y0, y1, z0, z1, shutters=True, sill=True, lintel='timber', box=False):
    if sill:
        mb.box(x0 - 10, y0 - 8, z0 - 10, x0 + 4, y1 + 8, z0, 'stone', TILE['stone'])
    if lintel:
        mb.box(x0 - 5, y0 - 10, z1, x0 + 4, y1 + 10, z1 + 16, lintel, TILE[lintel])
    # meneau central
    ym = (y0 + y1) / 2
    mb.box(x0 + 6, ym - 3, z0, x0 + 12, ym + 3, z1, 'timber', TILE['timber'])
    if shutters:
        w = (y1 - y0) / 2
        for side in (-1, 1):
            ya = y0 - w - 4 if side < 0 else y1 + 4
            mb.box(x0 - 6, ya, z0 + 2, x0 - 1, ya + w, z1 - 2, 'planks', TILE['planks'])
            mb.box(x0 - 8, ya, z0 + 18, x0 - 6, ya + w, z0 + 24, 'metal', TILE['metal'])
            mb.box(x0 - 8, ya, z1 - 26, x0 - 6, ya + w, z1 - 20, 'metal', TILE['metal'])


def flower_box(mb, x0, y0, y1, z, regions):
    mb.box(x0 - 22, y0, z - 18, x0 - 2, y1, z, 'planks', TILE['planks'])
    mb.card((x0 - 12, (y0 + y1) / 2, z - 4), (y1 - y0) * 1.05, 32, regions['box_flowers'], yaw=90)


def arch(mb, x0, depth, yc, zc, r_in, r_out, y_left, y_right, z_top, segs=9, mat='stone', reveal_mat='stone', spandrel='plaster'):
    """Arc en plein cintre dans un mur de face X = x0 : voussoirs, écoinçons et intrados."""
    pts_in, pts_out = [], []
    for k in range(segs + 1):
        a = math.pi - math.pi * k / segs
        pts_in.append((yc + math.cos(a) * r_in, zc + math.sin(a) * r_in))
        pts_out.append((yc + math.cos(a) * r_out, zc + math.sin(a) * r_out))
    # Voussoirs légèrement en saillie
    for k in range(segs):
        (ya, za), (yb, zb) = pts_in[k], pts_in[k + 1]
        (yc2, zc2), (yd, zd) = pts_out[k + 1], pts_out[k]
        f = x0 - 4
        mb.tri_fan([(f, ya, za), (f, yb, zb), (f, yc2, zc2), (f, yd, zd)], mat,
                   [(ya / 100, -za / 100), (yb / 100, -zb / 100), (yc2 / 100, -zc2 / 100), (yd / 100, -zd / 100)])
        # chants des voussoirs
        radial = (0, (yd + yc2) / 2 - yc, (zd + zc2) / 2 - zc)
        mb.quad((f, yd, zd), (f, yc2, zc2), (x0, yc2, zc2), (x0, yd, zd), mat, tile=TILE[mat], facing=radial)
        # intrados (dessous de l'arc) jusqu'au fond de l'embrasure, tourné vers le centre de l'arc
        mb.quad((f, ya, za), (x0 + depth, ya, za), (x0 + depth, yb, zb), (f, yb, zb), reveal_mat, tile=TILE[reveal_mat],
                facing=(0, -radial[1], -radial[2]))
    # Écoinçons (remplissage entre l'arc et le haut de l'ouverture rectangulaire)
    left = [(y_left, z_top)] + [p for p in pts_out if p[0] <= yc + 1e-6]
    right = [(y_right, z_top)] + [p for p in reversed(pts_out) if p[0] >= yc - 1e-6]
    for poly in (left, right):
        P = [(x0 - 0.5, y, z) for (y, z) in poly]
        mb.tri_fan(P, spandrel, [(y / 200, -z / 200) for (_, y, z) in P], normal=(-1, 0, 0))


def gable_roof(mb, x0, x1, y_half, z_eave, z_ridge, overhang_side=40, thickness=18, ridge_along='x'):
    """Toit à deux pans. ridge_along='x' : faîtage parallèle à X (pignon en façade)."""
    if ridge_along == 'x':
        for s in (-1, 1):
            eave = np.array([x0, s * (y_half + overhang_side), z_eave - overhang_side * (z_ridge - z_eave) / y_half])
            ridge = np.array([x0, 0.0, z_ridge])
            slope = ridge - eave
            n = np.cross(np.array([1.0, 0, 0]), slope) * (-s)
            n = n / np.linalg.norm(n) * thickness
            if n[2] < 0:
                n = -n
            mb.obox(eave, (x1 - x0, 0, 0), slope, n, 'roof', TILE['roof'], mats={'-x': 'timber', '+x': 'timber', '-z': 'timber'})
        mb.box(x0, -8, z_ridge, x1, 8, z_ridge + 14, 'roof', TILE['roof'])
    else:
        for s in (-1, 1):
            xm = (x0 + x1) / 2
            half = (x1 - x0) / 2
            eave = np.array([xm + s * (half + overhang_side), -y_half - overhang_side, z_eave - overhang_side * (z_ridge - z_eave) / half])
            ridge = np.array([xm, -y_half - overhang_side, z_ridge])
            slope = ridge - eave
            n = np.cross(slope, np.array([0, 1.0, 0]))
            n = n / np.linalg.norm(n) * thickness
            if n[2] < 0:
                n = -n
            mb.obox(eave, (0, 2 * (y_half + overhang_side), 0), slope, n, 'roof', TILE['roof'], mats={'-y': 'timber', '+y': 'timber', '-z': 'timber'})
        xm = (x0 + x1) / 2
        mb.box(xm - 8, -y_half - overhang_side, z_ridge, xm + 8, y_half + overhang_side, z_ridge + 14, 'roof', TILE['roof'])


def gable_triangle_x(mb, x, y_half, z_base, z_apex, mat='plaster', facing=-1):
    pts = [(x, -y_half, z_base), (x, y_half, z_base), (x, 0, z_apex)]
    if facing > 0:
        pts = pts[::-1]
    mb.tri_fan(pts, mat, [(p[1] / 200, -p[2] / 200) for p in pts], normal=(facing, 0, 0))


def gable_triangle_y(mb, y, x0, x1, z_base, z_apex, mat='plaster', facing=-1):
    xm = (x0 + x1) / 2
    pts = [(x0, y, z_base), (x1, y, z_base), (xm, y, z_apex)]
    mb.tri_fan(pts, mat, [(p[0] / 200, -p[2] / 200) for p in pts], normal=(0, facing, 0))


# ---------------------------------------------------------------------------
# Bâtiments
# ---------------------------------------------------------------------------

def house_timber(regions):
    """Maison A : pignon sur rue, rez en pierre, étage en encorbellement à colombages."""
    mb = MeshBuilder('SM_House_Timber')
    D, W = 480, 260
    # Rez-de-chaussée en pierre
    wall_front(mb, 0, 40, -W, W, 0, 300, 'stone', [
        dict(y0=-170, y1=-60, z0=0, z1=230, fill='planks', depth=26),
        dict(y0=50, y1=170, z0=100, z1=200, fill='window', depth=22),
    ])
    mb.box(40, -W, 0, D, W, 300, 'stone', TILE['stone'], skip=('-x',))
    mb.box(-6, -175, 230, 4, -55, 250, 'timber')                        # linteau de porte
    mb.box(-30, -185, 0, 0, -45, 12, 'stone')                            # marche
    for k in range(4):                                                   # barreaux
        y = 62 + k * 30
        mb.box(8, y, 100, 12, y + 4, 200, 'metal', TILE['metal'])
    mb.box(-10, 42, 90, 4, 178, 100, 'stone')                            # appui
    # Étage en encorbellement
    J = -40
    wall_front(mb, J, 30, -W - 20, W + 20, 300, 600, 'plaster', [
        dict(y0=-205, y1=-95, z0=385, z1=520, fill='window', depth=16),
        dict(y0=95, y1=205, z0=385, z1=520, fill='window', depth=16),
    ])
    mb.box(J + 30, -W - 20, 300, D, W + 20, 600, 'plaster', TILE['plaster'], skip=('-x',))
    # Colombages de façade (en légère saillie)
    f0, f1 = J - 5, J + 1
    mb.box(f0, -W - 20, 300, f1, W + 20, 320, 'timber')
    mb.box(f0, -W - 20, 582, f1, W + 20, 600, 'timber')
    mb.box(f0, -W - 20, 365, f1, W + 20, 380, 'timber')
    for y in (-W - 20, -223, -95, 77, 205, W + 2):
        mb.box(f0, y, 300, f1, y + 18, 600, 'timber')
    mb.beam((f0 + 3, -77, 380), (f0 + 3, -10, 582), 14, 6, 'timber', up=(1, 0, 0))
    mb.beam((f0 + 3, 77, 380), (f0 + 3, 10, 582), 14, 6, 'timber', up=(1, 0, 0))
    mb.beam((f0 + 3, -10, 380), (f0 + 3, -77, 520), 12, 6, 'timber', up=(1, 0, 0))
    # Colombages latéraux
    for s in (-1, 1):
        y = s * (W + 20)
        yy0, yy1 = (y - 1, y + 5) if s > 0 else (y - 5, y + 1)
        for x in (J, 100, 240, 380, D - 18):
            mb.box(x, yy0, 300, x + 18, yy1, 600, 'timber')
        mb.box(J, yy0, 300, D, yy1, 318, 'timber')
        mb.box(J, yy0, 582, D, yy1, 600, 'timber')
        mb.beam((118, y + s * 3, 318), (240, y + s * 3, 582), 14, 6, 'timber', up=(0, 1, 0))
        mb.beam((380, y + s * 3, 318), (258, y + s * 3, 582), 14, 6, 'timber', up=(0, 1, 0))
    # Consoles sous l'encorbellement
    for y in (-W, -9, W - 18):
        mb.beam((0, y + 9, 240), (J + 4, y + 9, 300), 16, 16, 'timber', up=(0, 1, 0))
    # Volets, jardinière
    window_dressing(mb, J, -205, -95, 385, 520, shutters=True, sill=False, lintel=None)
    window_dressing(mb, J, 95, 205, 385, 520, shutters=True, sill=False, lintel=None)
    flower_box(mb, J, 92, 208, 380, regions)
    # Pignon et toit
    zr = 600 + 300
    gable_triangle_x(mb, J, W + 20, 600, zr, facing=-1)
    gable_triangle_x(mb, D, W + 20, 600, zr, facing=1)
    mb.box(J - 5, -W, 690, J + 1, W, 706, 'timber')
    mb.box(J - 5, -9, 600, J + 1, 9, zr - 10, 'timber')
    mb.beam((J - 2, -120, 706), (J - 2, -9, 860), 12, 6, 'timber', up=(1, 0, 0))
    mb.beam((J - 2, 120, 706), (J - 2, 9, 860), 12, 6, 'timber', up=(1, 0, 0))
    mb.quad((J - 0.5, -35, 790), (J - 0.5, 35, 790), (J - 0.5, 35, 730), (J - 0.5, -35, 730), 'window',
            uvs=[(0, 0), (1, 0), (1, 0.85), (0, 0.85)])
    gable_roof(mb, J - 55, D + 45, W + 20, 600, zr, overhang_side=45, ridge_along='x')
    # Cheminée
    mb.box(260, 120, 700, 330, 190, 1010, 'stone')
    mb.box(252, 112, 1010, 338, 198, 1024, 'stone')
    return mb


def house_stone(regions):
    """Maison B : mur gouttereau sur rue, rez enduit sur soubassement, porte cintrée, lucarne."""
    mb = MeshBuilder('SM_House_Stone')
    D, W = 520, 380
    mb.box(-8, -W - 8, 0, D, W + 8, 60, 'stone')                          # soubassement
    wall_front(mb, 0, 36, -W, W, 60, 300, 'plaster', [
        dict(y0=-270, y1=-150, z0=60, z1=270, fill='planks', depth=34),
        dict(y0=20, y1=210, z0=110, z1=230, fill='window', depth=18),
    ])
    arch(mb, -0.2, 34, -210, 210, 60, 80, -270, -150, 270, mat='stone', reveal_mat='stone', spandrel='plaster')
    mb.box(36, -W, 60, D, W, 300, 'plaster', TILE['plaster'], skip=('-x',))
    window_dressing(mb, 0, 20, 210, 110, 230, shutters=False, sill=True, lintel='stone')
    mb.box(-10, -W - 6, 292, 6, W + 6, 306, 'stone')                      # cordon
    # Étage
    wins = [(-290, -190), (-50, 50), (190, 290)]
    wall_front(mb, 0, 36, -W, W, 306, 560, 'plaster', [dict(y0=a, y1=b, z0=370, z1=500, fill='window', depth=16) for a, b in wins])
    mb.box(36, -W, 306, D, W, 560, 'plaster', TILE['plaster'], skip=('-x',))
    for a, b in wins:
        window_dressing(mb, 0, a, b, 370, 500, shutters=True, sill=True, lintel='timber')
    flower_box(mb, 0, -292, -188, 362, regions)
    flower_box(mb, 0, 188, 292, 362, regions)
    # Chaînages d'angle
    for z in range(60, 560, 50):
        w = 34 if (z // 50) % 2 == 0 else 22
        mb.box(-4, -W, z, 4 + w, -W + w, z + 48, 'stone')
        mb.box(-4, W - w, z, 4 + w, W, z + 48, 'stone')
    # Toit à deux pans, faîtage parallèle à la rue
    zr = 560 + 230
    gable_triangle_y(mb, -W, 0, D, 560, zr, facing=-1)
    gable_triangle_y(mb, W, 0, D, 560, zr, facing=1)
    gable_roof(mb, 0, D, W, 560, zr, overhang_side=45, ridge_along='y')
    # Lucarne
    def roof_z(x):
        return 560 + (x - 0) / (D / 2) * (zr - 560)
    lx0, lx1 = 40, 200
    zb = roof_z(lx0) - 10
    wall_front(mb, lx0, 20, -70, 70, zb, zb + 130, 'plaster', [dict(y0=-38, y1=38, z0=zb + 20, z1=zb + 110, fill='window', depth=12)])
    mb.box(lx0 + 20, -70, zb, lx1, 70, zb + 130, 'plaster', skip=('-x',))
    gable_triangle_x(mb, lx0, 70, zb + 130, zb + 200, facing=-1)
    for s in (-1, 1):
        eave = np.array([lx0 - 25, s * 90, zb + 118])
        ridge = np.array([lx0 - 25, 0, zb + 205])
        slope = ridge - eave
        n = np.cross(np.array([1.0, 0, 0]), slope) * (-s)
        n = n / np.linalg.norm(n) * 12
        if n[2] < 0:
            n = -n
        mb.obox(eave, (lx1 - lx0 + 25, 0, 0), slope, n, 'roof', TILE['roof'], mats={'-x': 'timber', '+x': 'timber', '-z': 'timber'})
    # Cheminée et enseigne
    mb.box(250, 230, 700, 320, 300, 880, 'stone')
    mb.box(244, 224, 880, 326, 306, 892, 'stone')
    mb.box(-95, -128, 266, 0, -122, 272, 'metal', TILE['metal'])
    mb.box(-84, -122, 214, -78, -38, 262, 'planks')
    mb.box(-86, -82, 262, -76, -78, 266, 'metal', TILE['metal'])
    return mb


def house_tower(regions):
    """Maison C : tour d'angle, passage voûté sombre, balcon de bois, toit en pavillon."""
    mb = MeshBuilder('SM_House_Tower')
    D, W = 440, 210
    wall_front(mb, 0, 50, -W, W, 0, 330, 'stone', [dict(y0=-110, y1=110, z0=0, z1=280, fill='dark', depth=140)])
    arch(mb, -0.2, 140, 0, 170, 110, 134, -110, 110, 280, segs=11, mat='stone', reveal_mat='stone', spandrel='stone')
    mb.box(50, -W, 0, D, W, 330, 'stone', skip=('-x',))
    # Fond du passage : murs latéraux sombres déjà créés par les embrasures ; sol de pavés
    mb.box(0, -110, -1, 140, 110, 1, 'cobble', TILE['cobble'])
    # Étages
    J = -25
    wall_front(mb, J, 30, -W - 10, W + 10, 330, 620, 'plaster', [dict(y0=-62, y1=62, z0=412, z1=580, fill='window', depth=16)])
    mb.box(J + 30, -W - 10, 330, D, W + 10, 620, 'plaster', skip=('-x',))
    mb.box(J - 5, -W - 10, 330, J + 1, W + 10, 348, 'timber')
    mb.box(J - 5, -W - 10, 602, J + 1, W + 10, 620, 'timber')
    for y in (-W - 10, -86, 68, W - 8):
        mb.box(J - 5, y, 330, J + 1, y + 18, 620, 'timber')
    window_dressing(mb, J, -62, 62, 412, 580, shutters=True, sill=False, lintel=None)
    # Balcon
    mb.box(J - 95, -130, 398, J, 130, 412, 'planks')
    for y in range(-125, 131, 25):
        mb.box(J - 95, y - 3, 412, J - 89, y + 3, 470, 'timber')
    mb.box(J - 98, -130, 470, J - 86, 130, 480, 'timber')
    for y in (-125, 119):
        mb.box(J - 95, y, 412, J, y + 6, 480, 'timber')
    for y in (-110, 104):
        mb.beam((J, y + 3, 340), (J - 85, y + 3, 398), 14, 14, 'timber', up=(0, 1, 0))
    # Dernier étage : croix de Saint-André
    J2 = -35
    wall_front(mb, J2, 30, -W - 15, W + 15, 620, 880, 'plaster', [dict(y0=-45, y1=45, z0=700, z1=790, fill='window', depth=14)])
    mb.box(J2 + 30, -W - 15, 620, D, W + 15, 880, 'plaster', skip=('-x',))
    f0, f1 = J2 - 5, J2 + 1
    mb.box(f0, -W - 15, 620, f1, W + 15, 638, 'timber')
    mb.box(f0, -W - 15, 862, f1, W + 15, 880, 'timber')
    for y in (-W - 15, -63, 45, W - 3):
        mb.box(f0, y, 620, f1, y + 18, 880, 'timber')
    for (ya, yb) in ((-W + 3, -63), (63, W - 3)):
        mb.beam((f0 + 3, ya, 638), (f0 + 3, yb, 862), 12, 6, 'timber', up=(1, 0, 0))
        mb.beam((f0 + 3, yb, 638), (f0 + 3, ya, 862), 12, 6, 'timber', up=(1, 0, 0))
    # Toit en pavillon (4 pans) + sous-face
    ov = 55
    x0, x1, y0, y1 = J2 - ov, D + ov, -W - 15 - ov, W + 15 + ov
    ze, za = 862, 1290
    apex = ((x0 + x1) / 2, 0, za)
    corners = [(x0, y0, ze), (x0, y1, ze), (x1, y1, ze), (x1, y0, ze)]
    for k in range(4):
        a, b = corners[k], corners[(k + 1) % 4]
        L = math.dist(a[:2], b[:2])
        mb.tri_fan([a, apex, b] if k % 2 else [a, apex, b], 'roof',
                   [(0, 4), (L / 400, 0), (L / 200, 4)])
        mb.quad(a, b, (b[0], b[1], ze - 14), (a[0], a[1], ze - 14), 'timber', tile=100)
    mb.tri_fan([(x0, y0, ze - 14), (x1, y0, ze - 14), (x1, y1, ze - 14), (x0, y1, ze - 14)], 'timber',
               [(0, 0), (6, 0), (6, 6), (0, 6)], normal=(0, 0, -1))
    mb.cylinder(apex[0], 0, za - 20, 6, za + 70, 3, 'metal', segs=6)
    mb.cylinder(apex[0], 0, za + 70, 10, za + 84, 1, 'metal', segs=8)
    # Chaînages d'angle du rez
    for z in range(0, 330, 46):
        w = 36 if (z // 46) % 2 == 0 else 22
        mb.box(-5, -W, z, 5 + w, -W + w, z + 44, 'stone')
        mb.box(-5, W - w, z, 5 + w, W, z + 44, 'stone')
    return mb


# ---------------------------------------------------------------------------
# Accessoires
# ---------------------------------------------------------------------------

def well():
    mb = MeshBuilder('SM_Well')
    segs = 14
    for s in range(segs):
        a0, a1 = 2 * math.pi * s / segs, 2 * math.pi * (s + 1) / segs
        am = (a0 + a1) / 2
        # pierres de margelle (blocs radiaux)
        c0 = (math.cos(a0), math.sin(a0)); c1 = (math.cos(a1), math.sin(a1))
        ri, ro = 70, 95
        h = 85 + (s % 3) * 3
        P = [(c0[0] * ro, c0[1] * ro, h), (c1[0] * ro, c1[1] * ro, h), (c1[0] * ri, c1[1] * ri, h), (c0[0] * ri, c0[1] * ri, h)]
        mb.tri_fan(P, 'stone', [(0, 0), (0.3, 0), (0.3, 0.15), (0, 0.15)], normal=(0, 0, 1))
        for (r, sgn) in ((ro, 1), (ri, -1)):
            Q = [(c0[0] * r, c0[1] * r, h), (c1[0] * r, c1[1] * r, h), (c1[0] * r, c1[1] * r, 0), (c0[0] * r, c0[1] * r, 0)]
            if sgn < 0:
                Q = Q[::-1]
            mb.tri_fan(Q, 'stone', [(s * 0.3, -h / 200), ((s + 1) * 0.3, -h / 200), ((s + 1) * 0.3, 0), (s * 0.3, 0)],
                       normal=(math.cos(am) * sgn, math.sin(am) * sgn, 0))
    mb.cylinder(0, 0, 30, 70, 31, 70, 'dark', segs=segs, caps=True)
    for y in (-85, 85):
        mb.box(-8, y - 8, 85, 8, y + 8, 260, 'timber')
    mb.box(-6, -95, 220, 6, 95, 232, 'timber')
    mb.cylinder(0, 0, 150, 0, 150, 0, 'metal', segs=3, caps=False)
    mb.box(-3, -2, 150, 3, 2, 220, 'metal')
    mb.cylinder(0, 0, 120, 18, 150, 20, 'planks', segs=8)
    # petit toit
    for s in (-1, 1):
        eave = np.array([-70, s * 120, 240])
        ridge = np.array([-70, 0, 300])
        slope = ridge - eave
        n = np.cross(np.array([1.0, 0, 0]), slope) * (-s)
        n = n / np.linalg.norm(n) * 8
        if n[2] < 0:
            n = -n
        mb.obox(eave, (140, 0, 0), slope, n, 'roof', 200, mats={'-x': 'timber', '+x': 'timber', '-z': 'timber'})
    return mb


def barrel():
    mb = MeshBuilder('SM_Barrel')
    mb.cylinder(0, 0, 0, 30, 45, 36, 'planks', segs=12, caps=False, v_scale=200)
    mb.cylinder(0, 0, 45, 36, 90, 30, 'planks', segs=12, caps=True, v_scale=200)
    for z, r in ((12, 32.5), (78, 32.5)):
        mb.cylinder(0, 0, z - 4, r + 0.6, z + 4, r + 0.6, 'metal', segs=12, caps=False)
    return mb


def crate():
    mb = MeshBuilder('SM_Crate')
    mb.box(-35, -35, 0, 35, 35, 60, 'planks', 100)
    for (x0, x1, y0, y1) in ((-37, -31, -37, 37), (31, 37, -37, 37), (-37, 37, -37, -31), (-37, 37, 31, 37)):
        mb.box(x0, y0, 0, x1, y1, 6, 'timber'); mb.box(x0, y0, 54, x1, y1, 60, 'timber')
    for (x, y) in ((-37, -37), (31, -37), (-37, 31), (31, 31)):
        mb.box(x, y, 0, x + 6, y + 6, 60, 'timber')
    return mb


def lamp_post():
    mb = MeshBuilder('SM_LampPost')
    mb.ao = False
    mb.cylinder(0, 0, 0, 14, 30, 10, 'stone', segs=8)
    mb.cylinder(0, 0, 30, 5, 300, 4, 'metal', segs=8)
    mb.box(-4, -3, 290, 50, 3, 296, 'metal')
    mb.box(42, -2, 250, 46, 2, 290, 'metal')
    mb.box(30, -12, 205, 58, 12, 250, 'glow', 50)
    mb.box(28, -14, 248, 60, 14, 254, 'metal'); mb.box(28, -14, 200, 60, 14, 206, 'metal')
    for (x, y) in ((28, -14), (56, -14), (28, 10), (56, 10)):
        mb.box(x, y, 206, x + 4, y + 4, 248, 'metal')
    return mb


def market_stall(regions):
    mb = MeshBuilder('SM_MarketStall')
    for (x, y) in ((-60, -140), (-60, 140), (60, -140), (60, 140)):
        mb.box(x - 6, y - 6, 0, x + 6, y + 6, 230 if x < 0 else 260, 'timber')
    mb.box(-75, -150, 85, 40, 150, 100, 'planks')
    mb.box(-70, -145, 0, 35, 145, 85, 'planks', skip=('+z',))
    # Toile inclinée
    p0, p1 = (-110, -170, 225), (-110, 170, 225)
    p2, p3 = (75, 170, 265), (75, -170, 265)
    mb.quad(p3, p2, p1, p0, 'fabric', uvs=[(0, 0), (3.4, 0), (3.4, 1.9), (0, 1.9)])
    for k in range(7):
        y = -170 + k * 340 / 6.0
        mb.box(-112, y - 20, 205, -108, y + 20, 225, 'fabric')
    # Marchandises : quelques fruits (petites boîtes) et paniers
    rng = np.random.default_rng(3)
    for k in range(18):
        x, y = rng.uniform(-60, 25), rng.uniform(-130, 130)
        c = ['fabric', 'glow', 'roof'][k % 3]
        mb.box(x, y, 100, x + 10, y + 10, 110, c)
    mb.cylinder(-40, -90, 100, 22, 125, 26, 'planks', segs=8)
    mb.cylinder(-40, 80, 100, 22, 125, 26, 'planks', segs=8)
    return mb


def bench():
    mb = MeshBuilder('SM_Bench')
    mb.box(-25, -90, 42, 20, 90, 50, 'planks')
    for y in (-75, 65):
        mb.box(-20, y, 0, 15, y + 10, 42, 'timber')
    mb.box(15, -90, 50, 22, 90, 95, 'planks')
    return mb


def low_wall(length=600):
    mb = MeshBuilder('SM_LowWall')
    rng = np.random.default_rng(5)
    mb.box(-25, -length / 2, 0, 25, length / 2, 62, 'stone', 200)
    y = -length / 2
    while y < length / 2:
        w = rng.uniform(40, 70)
        y1 = min(length / 2, y + w)
        h = rng.uniform(0, 5)
        mb.box(-30, y, 62, 30, y1, 74 + h, 'stone', 200)
        y = y1
    return mb


def steps():
    mb = MeshBuilder('SM_Steps')
    for k in range(3):
        mb.box(-40 * (3 - k), -120, 15 * k, 0, 120, 15 * (k + 1), 'stone', 200)
    return mb


def tree(regions):
    """Arbre : tronc 3D + houppier de cartes pixel art, majoritairement face caméra."""
    mb = MeshBuilder('SM_Tree')
    mb.ao = False
    mb.cylinder(0, 0, 0, 30, 100, 22, 'timber', segs=9, caps=False, v_scale=300)
    mb.cylinder(0, 0, 100, 22, 300, 13, 'timber', segs=9, caps=False, v_scale=300)
    for (ang, z, L) in ((30, 220, 130), (160, 250, 120), (260, 200, 110)):
        a = math.radians(ang)
        mb.beam((0, 0, z), (math.cos(a) * L, math.sin(a) * L, z + L * 0.55), 12, 12, 'timber')
    rng = np.random.default_rng(9)
    for k in range(12):
        a = rng.uniform(0, 2 * math.pi)
        r = rng.uniform(20, 120)
        cx, cy = math.cos(a) * r * 0.6, math.sin(a) * r
        z = rng.uniform(230, 420)
        size = rng.uniform(200, 290)
        yaw = 90 + rng.uniform(-30, 30)  # principalement face à la caméra
        mb.card((cx, cy, z), size, size * 0.85, regions['canopy'], yaw=yaw, bottom=-size * 0.42)
        if k % 3 == 0:
            mb.card((cx, cy, z), size * 0.8, size * 0.7, regions['canopy'], yaw=yaw + 90, bottom=-size * 0.35)
    return mb


def bush(regions, flower=False, name='SM_Bush'):
    mb = MeshBuilder(name)
    reg = regions['bush_flower' if flower else 'bush']
    mb.card((0, 0, 0), 150, 112, reg, yaw=90, bottom=-4)
    mb.card((8, 0, 0), 130, 100, reg, yaw=30, bottom=-4)
    mb.card((8, 0, 0), 130, 100, reg, yaw=150, bottom=-4)
    return mb


def grass_tuft(regions):
    mb = MeshBuilder('SM_GrassTuft')
    for yaw in (90, 30, 150):
        mb.card((0, 0, 0), 70, 46, regions['grass_tuft'], yaw=yaw, bottom=-2)
    return mb


def flower_patch(regions):
    mb = MeshBuilder('SM_FlowerPatch')
    for yaw in (90, 40):
        mb.card((0, 0, 0), 90, 58, regions['flowers'], yaw=yaw, bottom=-2)
    return mb


def ivy(regions):
    mb = MeshBuilder('SM_Ivy')
    mb.card((0, 0, 0), 160, 320, regions['ivy'], yaw=90, bottom=0)
    return mb


# ---------------------------------------------------------------------------
# Sols
# ---------------------------------------------------------------------------

def ground_plaza(sx=1900, sy=2800, step=100, seed=4):
    """Pavage de la place : grille avec léger bombement et usure (couleur de sommet)."""
    mb = MeshBuilder('SM_Ground_Plaza')
    rng = np.random.default_rng(seed)
    nx, ny = int(sx / step), int(sy / step)
    wear = rng.random((ny + 1, nx + 1))
    for j in range(ny):
        for i in range(nx):
            x0, y0 = -sx / 2 + i * step, -sy / 2 + j * step
            x1, y1 = x0 + step, y0 + step
            def cz(x, y):
                return 0.0
            cs = [0.78 + 0.22 * wear[j, i], 0.78 + 0.22 * wear[j, i + 1], 0.78 + 0.22 * wear[j + 1, i + 1], 0.78 + 0.22 * wear[j + 1, i]]
            pts = [(x0, y0, cz(x0, y0)), (x0, y1, cz(x0, y1)), (x1, y1, cz(x1, y1)), (x1, y0, cz(x1, y0))]
            uvs = [(x / 400, y / 400) for (x, y, _) in pts]
            prim = mb.prims['cobble']
            base = len(prim['p'])
            for p, uv, c in zip(pts, uvs, [cs[0], cs[3], cs[2], cs[1]]):
                prim['p'].append(np.array(p)); prim['n'].append(np.array([0, 0, 1.0])); prim['uv'].append(uv); prim['c'].append((c, c, c, 1))
            prim['i'].append((base, base + 1, base + 2)); prim['i'].append((base, base + 2, base + 3))
    # Bordure de pierre en périmètre
    for (x0, y0, x1, y1) in ((-sx / 2 - 30, -sy / 2 - 30, sx / 2 + 30, -sy / 2), (-sx / 2 - 30, sy / 2, sx / 2 + 30, sy / 2 + 30),
                             (-sx / 2 - 30, -sy / 2, -sx / 2, sy / 2), (sx / 2, -sy / 2, sx / 2 + 30, sy / 2)):
        mb.box(x0, y0, -10, x1, y1, 6, 'stone', 200)
    return mb


def ground_grass(size=9000):
    mb = MeshBuilder('SM_Ground_Grass')
    mb.ao = False
    h = size / 2
    mb.quad((-h, -h, -4), (h, -h, -4), (h, h, -4), (-h, h, -4), 'grass', uvs=[(-h / 200, -h / 200), (h / 200, -h / 200), (h / 200, h / 200), (-h / 200, h / 200)], color=1.0)
    return mb


def dirt_path(length=1600, width=320):
    """Chemin de terre aux bords irréguliers mais continus."""
    mb = MeshBuilder('SM_DirtPath')
    mb.ao = False
    rng = np.random.default_rng(8)
    n = 24
    xs = [-length / 2 + k * length / n for k in range(n + 1)]
    wl = [width / 2 + rng.uniform(-35, 35) for _ in xs]
    wr = [width / 2 + rng.uniform(-35, 35) for _ in xs]
    for k in range(n):
        x0, x1 = xs[k], xs[k + 1]
        pts = [(x0, -wl[k], -1), (x1, -wl[k + 1], -1), (x1, wr[k + 1], -1), (x0, wr[k], -1)]
        mb.quad(*pts, 'dirt', uvs=[(p[0] / 200, p[1] / 200) for p in pts], color=1.0, facing=(0, 0, 1))
    return mb


def build_all(regions):
    """Renvoie {nom: (MeshBuilder, meta)}. meta : collision, tags, catégorie."""
    B = {}

    def add(mb, collision=True, tag=None, category='Props'):
        B[mb.name] = (mb, {'collision': collision, 'tag': tag, 'category': category})

    add(house_timber(regions), tag='VSBuilding', category='Buildings')
    add(house_stone(regions), tag='VSBuilding', category='Buildings')
    add(house_tower(regions), tag='VSBuilding', category='Buildings')
    add(well()); add(barrel()); add(crate()); add(lamp_post()); add(market_stall(regions)); add(bench())
    add(low_wall()); add(steps())
    add(tree(regions), collision=True, category='Foliage')
    add(bush(regions), collision=False, category='Foliage')
    add(bush(regions, flower=True, name='SM_BushFlower'), collision=False, category='Foliage')
    add(grass_tuft(regions), collision=False, category='Foliage')
    add(flower_patch(regions), collision=False, category='Foliage')
    add(ivy(regions), collision=False, category='Foliage')
    add(ground_plaza(), tag='VSGround', category='Ground')
    add(ground_grass(), tag='VSGround', category='Ground')
    add(dirt_path(), collision=False, category='Ground')
    return B
