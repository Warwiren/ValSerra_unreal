"""Construction de maillages simples et export glTF binaire (.glb).

Les maillages sont décrits dans le repère d'Unreal (centimètres, X avant,
Y droite, Z haut) puis convertis vers glTF (mètres, Y haut, main droite) :
    glTF = (X, Z, Y) / 100
C'est la conversion inverse de celle qu'applique l'import Interchange d'Unreal.
Le script d'import (Scripts/Unreal/vs_assets.py) vérifie quand même les boîtes
englobantes importées et corrige l'orientation si besoin.
"""
from __future__ import annotations

import json
import math
import struct
from collections import defaultdict

import numpy as np


def ao_height(z, base=0.6, span=140.0):
    """Assombrissement doux près du sol (crasse, occlusion) stocké en couleur de sommet."""
    return float(np.clip(base + (1 - base) * z / span, base, 1.0))


class MeshBuilder:
    def __init__(self, name: str):
        self.name = name
        self.prims = defaultdict(lambda: {'p': [], 'n': [], 'uv': [], 'c': [], 'i': []})
        self.ao = True
        self.ao_base = 0.62
        self.ao_span = 150.0
        self.xf = np.eye(4)

    # -- transformations locales ----------------------------------------------
    def push(self, tx=0, ty=0, tz=0, yaw=0.0):
        a = math.radians(yaw)
        m = np.array([[math.cos(a), -math.sin(a), 0, tx], [math.sin(a), math.cos(a), 0, ty], [0, 0, 1, tz], [0, 0, 0, 1]])
        prev = self.xf
        self.xf = prev @ m
        return prev

    def pop(self, prev):
        self.xf = prev

    def _tp(self, p):
        v = self.xf @ np.array([p[0], p[1], p[2], 1.0])
        return v[:3]

    def _tn(self, n):
        v = self.xf[:3, :3] @ np.array(n, float)
        return v / (np.linalg.norm(v) or 1)

    # -- primitives ------------------------------------------------------------
    def tri_fan(self, pts, mat, uvs, color=None, normal=None):
        pts = [self._tp(p) for p in pts]
        if normal is None:
            n = np.cross(pts[1] - pts[0], pts[2] - pts[0])
            n = n / (np.linalg.norm(n) or 1)
        else:
            n = self._tn(normal)
        prim = self.prims[mat]
        base = len(prim['p'])
        for p, uv in zip(pts, uvs):
            prim['p'].append(p)
            prim['n'].append(n)
            prim['uv'].append(uv)
            if color is not None:
                c = color
            elif self.ao:
                c = ao_height(p[2], self.ao_base, self.ao_span)
            else:
                c = 1.0
            prim['c'].append((c, c, c, 1.0))
        for k in range(1, len(pts) - 1):
            prim['i'].append((base, base + k, base + k + 1))

    def quad(self, p0, p1, p2, p3, mat, tile=100.0, uvs=None, color=None, facing=None):
        """Quad p0..p3 (ordre quelconque cohérent) ; UV en cm/tile le long de p0->p1 et p0->p3.

        facing : direction vers laquelle la face visible doit être tournée (l'ordre est inversé si besoin).
        """
        p0, p1, p2, p3 = (np.array(p, float) for p in (p0, p1, p2, p3))
        if facing is not None and np.dot(np.cross(p1 - p0, p2 - p0), np.array(facing, float)) < 0:
            p0, p1, p2, p3 = p3, p2, p1, p0
            if uvs is not None:
                uvs = uvs[::-1]
        if uvs is None:
            eu = p1 - p0
            ev = p3 - p0
            lu, lv = np.linalg.norm(eu), np.linalg.norm(ev)
            uvs = [(0, 0), (lu / tile, 0), (lu / tile, lv / tile), (0, lv / tile)]
        self.tri_fan([p0, p1, p2, p3], mat, uvs, color)

    def obox(self, origin, ax, ay, az, mat, tile=100.0, skip=(), mats=None, world_uv=False):
        """Boîte orientée : origin = coin, ax/ay/az = arêtes complètes."""
        o = np.array(origin, float); ax = np.array(ax, float); ay = np.array(ay, float); az = np.array(az, float)
        C = {}
        for i in (0, 1):
            for j in (0, 1):
                for k in (0, 1):
                    C[(i, j, k)] = o + ax * i + ay * j + az * k
        faces = {
            '-x': [(0, 0, 1), (0, 1, 1), (0, 1, 0), (0, 0, 0)],
            '+x': [(1, 1, 1), (1, 0, 1), (1, 0, 0), (1, 1, 0)],
            '-y': [(1, 0, 1), (0, 0, 1), (0, 0, 0), (1, 0, 0)],
            '+y': [(0, 1, 1), (1, 1, 1), (1, 1, 0), (0, 1, 0)],
            '+z': [(0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)],
            '-z': [(0, 1, 0), (1, 1, 0), (1, 0, 0), (0, 0, 0)],
        }
        center = o + (ax + ay + az) / 2
        for f, idx in faces.items():
            if f in skip:
                continue
            pts = [C[t] for t in idx]
            n = np.cross(pts[1] - pts[0], pts[3] - pts[0])
            if np.dot(n, (sum(pts) / 4) - center) < 0:
                pts = pts[::-1]
            m = (mats or {}).get(f, mat)
            if world_uv:
                uvs = self._world_uvs(pts, f, tile)
                self.tri_fan(pts, m, uvs)
            else:
                self.quad(*pts, m, tile=tile)

    def _world_uvs(self, pts, f, tile):
        W = [self._tp(p) for p in pts]
        out = []
        for p in W:
            if f in ('-x', '+x'):
                out.append((p[1] / tile, -p[2] / tile))
            elif f in ('-y', '+y'):
                out.append((p[0] / tile, -p[2] / tile))
            else:
                out.append((p[0] / tile, p[1] / tile))
        return out

    def box(self, x0, y0, z0, x1, y1, z1, mat, tile=100.0, skip=(), mats=None, world_uv=True):
        self.obox((x0, y0, z0), (x1 - x0, 0, 0), (0, y1 - y0, 0), (0, 0, z1 - z0), mat, tile, skip, mats, world_uv)

    def beam(self, a, b, w, d, mat, tile=100.0, up=(0, 0, 1)):
        """Poutre de section w x d entre deux points (pour les colombages et diagonales)."""
        a = np.array(a, float); b = np.array(b, float)
        L = b - a
        dirv = L / np.linalg.norm(L)
        upv = np.array(up, float)
        side = np.cross(dirv, upv)
        if np.linalg.norm(side) < 1e-3:
            side = np.cross(dirv, np.array([1.0, 0, 0]))
        side = side / np.linalg.norm(side)
        up2 = np.cross(side, dirv)
        o = a - side * w / 2 - up2 * d / 2
        self.obox(o, L, side * w, up2 * d, mat, tile)

    def cylinder(self, cx, cy, z0, r0, z1, r1, mat, segs=12, tile=100.0, caps=True, cap_mat=None, v_scale=None):
        circ = 2 * math.pi * max(r0, r1)
        for s in range(segs):
            a0 = 2 * math.pi * s / segs
            a1 = 2 * math.pi * (s + 1) / segs
            p0 = (cx + math.cos(a0) * r0, cy + math.sin(a0) * r0, z0)
            p1 = (cx + math.cos(a1) * r0, cy + math.sin(a1) * r0, z0)
            p2 = (cx + math.cos(a1) * r1, cy + math.sin(a1) * r1, z1)
            p3 = (cx + math.cos(a0) * r1, cy + math.sin(a0) * r1, z1)
            u0 = s / segs * circ / tile
            u1 = (s + 1) / segs * circ / tile
            vv = (z1 - z0) / (v_scale or tile)
            self.tri_fan([p3, p2, p1, p0], mat, [(u0, 0), (u1, 0), (u1, vv), (u0, vv)])
        if caps:
            cm = cap_mat or mat
            top = [(cx + math.cos(2 * math.pi * s / segs) * r1, cy + math.sin(2 * math.pi * s / segs) * r1, z1) for s in range(segs)]
            self.tri_fan(top, cm, [((p[0] - cx) / tile, (p[1] - cy) / tile) for p in top], normal=(0, 0, 1))

    def card(self, center, width, height, region, yaw=0.0, mat='foliage', bottom=0.0, tilt=0.0):
        """Carte de végétation verticale (alpha), UV = région de l'atlas [u0,v0,u1,v1]."""
        cx, cy, cz = center
        a = math.radians(yaw)
        rx, ry = math.cos(a) * width / 2, math.sin(a) * width / 2
        t = math.radians(tilt)
        dx, dy = -math.sin(a) * math.sin(t) * height, math.cos(a) * math.sin(t) * height
        u0, v0, u1, v1 = region
        z0 = cz + bottom
        z1 = z0 + height * math.cos(t)
        pts = [(cx - rx + dx, cy - ry + dy, z1), (cx + rx + dx, cy + ry + dy, z1), (cx + rx, cy + ry, z0), (cx - rx, cy - ry, z0)]
        self.tri_fan(pts, mat, [(u0, v0), (u1, v0), (u1, v1), (u0, v1)], color=1.0)

    # -- export ----------------------------------------------------------------
    def bounds(self):
        allp = np.array([p for pr in self.prims.values() for p in pr['p']])
        return allp.min(axis=0), allp.max(axis=0)

    def tri_count(self):
        return sum(len(pr['i']) for pr in self.prims.values())

    def write_glb(self, path, colors=None):
        colors = colors or {}
        bin_chunks = []
        accessors, views, meshes_prims, materials = [], [], [], []
        mat_index = {}
        offset = 0

        def add_view(arr, target):
            nonlocal offset
            data = arr.tobytes()
            pad = (-len(data)) % 4
            bin_chunks.append(data + b'\x00' * pad)
            views.append({'buffer': 0, 'byteOffset': offset, 'byteLength': len(data), 'target': target})
            offset += len(data) + pad
            return len(views) - 1

        for mat, pr in self.prims.items():
            P = np.array(pr['p'], np.float64)
            N = np.array(pr['n'], np.float64)
            # Unreal (cm, Z haut, main gauche) -> glTF (m, Y haut, main droite)
            Pg = np.stack([P[:, 0], P[:, 2], P[:, 1]], axis=1) / 100.0
            Ng = np.stack([N[:, 0], N[:, 2], N[:, 1]], axis=1)
            I = np.array(pr['i'], np.int64)
            # Sens trigonométrique cohérent avec la normale dans l'espace glTF
            e1 = Pg[I[:, 1]] - Pg[I[:, 0]]
            e2 = Pg[I[:, 2]] - Pg[I[:, 0]]
            fn = np.cross(e1, e2)
            flip = np.einsum('ij,ij->i', fn, Ng[I[:, 0]]) < 0
            I[flip] = I[flip][:, [0, 2, 1]]
            Pg = Pg.astype(np.float32); Ng = Ng.astype(np.float32)
            UV = np.array(pr['uv'], np.float32)
            C = np.array(pr['c'], np.float32)
            I32 = I.astype(np.uint32).reshape(-1)
            if mat not in mat_index:
                mat_index[mat] = len(materials)
                col = colors.get(mat, (0.8, 0.8, 0.8))
                materials.append({'name': mat, 'pbrMetallicRoughness': {'baseColorFactor': [*col, 1.0], 'metallicFactor': 0.0, 'roughnessFactor': 0.9},
                                  'doubleSided': mat in ('foliage', 'fabric')})
            attrs = {}
            for key, arr, typ in (('POSITION', Pg, 'VEC3'), ('NORMAL', Ng, 'VEC3'), ('TEXCOORD_0', UV, 'VEC2'), ('COLOR_0', C, 'VEC4')):
                v = add_view(arr, 34962)
                acc = {'bufferView': v, 'componentType': 5126, 'count': len(arr), 'type': typ}
                if key == 'POSITION':
                    acc['min'] = Pg.min(axis=0).tolist(); acc['max'] = Pg.max(axis=0).tolist()
                accessors.append(acc)
                attrs[key] = len(accessors) - 1
            v = add_view(I32, 34963)
            accessors.append({'bufferView': v, 'componentType': 5125, 'count': len(I32), 'type': 'SCALAR'})
            meshes_prims.append({'attributes': attrs, 'indices': len(accessors) - 1, 'material': mat_index[mat]})

        binary = b''.join(bin_chunks)
        gltf = {
            'asset': {'version': '2.0', 'generator': "ValSerra meshkit (Tools/gen/meshkit.py)"},
            'scene': 0, 'scenes': [{'nodes': [0]}],
            'nodes': [{'name': self.name, 'mesh': 0}],
            'meshes': [{'name': self.name, 'primitives': meshes_prims}],
            'materials': materials, 'accessors': accessors, 'bufferViews': views,
            'buffers': [{'byteLength': len(binary)}],
        }
        js = json.dumps(gltf, separators=(',', ':')).encode()
        js += b' ' * ((-len(js)) % 4)
        total = 12 + 8 + len(js) + 8 + len(binary)
        with open(path, 'wb') as f:
            f.write(struct.pack('<III', 0x46546C67, 2, total))
            f.write(struct.pack('<II', len(js), 0x4E4F534A)); f.write(js)
            f.write(struct.pack('<II', len(binary), 0x004E4942)); f.write(binary)
