"""Petite boîte à outils de pixel art procédural (numpy).

Toutes les images sont des tableaux RGBA uint8. Les formes sont dessinées en
« couleur pleine » (aucun anticorrélage) pour rester compatibles avec un
filtrage Nearest dans Unreal.
"""
from __future__ import annotations

import struct
import zlib

import numpy as np


def hex2rgb(h: str) -> tuple[int, int, int]:
    h = h.lstrip('#')
    return tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))


class Canvas:
    def __init__(self, w: int, h: int):
        self.w, self.h = w, h
        self.px = np.zeros((h, w, 4), np.uint8)

    # -- primitives -------------------------------------------------------
    def put(self, x, y, col, a=255):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y, x, :3] = col
            self.px[y, x, 3] = a

    def rect(self, x0, y0, x1, y1, col, mask=None):
        """Rectangle plein, bornes incluses."""
        x0, x1 = sorted((int(round(x0)), int(round(x1))))
        y0, y1 = sorted((int(round(y0)), int(round(y1))))
        for y in range(max(0, y0), min(self.h, y1 + 1)):
            for x in range(max(0, x0), min(self.w, x1 + 1)):
                if mask is None or mask[y, x]:
                    self.put(x, y, col)

    def ellipse(self, cx, cy, rx, ry, col, mask=None):
        for y in range(int(cy - ry - 1), int(cy + ry + 2)):
            for x in range(int(cx - rx - 1), int(cx + rx + 2)):
                dx = (x + 0.5 - cx) / max(rx, 0.01)
                dy = (y + 0.5 - cy) / max(ry, 0.01)
                if dx * dx + dy * dy <= 1.0 and (mask is None or (0 <= y < self.h and 0 <= x < self.w and mask[y, x])):
                    self.put(x, y, col)

    def poly(self, pts, col, mask=None):
        """Polygone plein (règle pair-impair, échantillonné au centre des pixels)."""
        xs = [p[0] for p in pts]
        ys = [p[1] for p in pts]
        n = len(pts)
        for y in range(int(min(ys)) - 1, int(max(ys)) + 2):
            yc = y + 0.5
            nodes = []
            j = n - 1
            for i in range(n):
                yi, yj = pts[i][1], pts[j][1]
                if (yi < yc <= yj) or (yj < yc <= yi):
                    nodes.append(pts[i][0] + (yc - yi) / (yj - yi) * (pts[j][0] - pts[i][0]))
                j = i
            nodes.sort()
            for k in range(0, len(nodes) - 1, 2):
                for x in range(int(np.floor(nodes[k] + 0.5)), int(np.floor(nodes[k + 1] + 0.5))):
                    if mask is None or (0 <= y < self.h and 0 <= x < self.w and mask[y, x]):
                        self.put(x, y, col)

    def line(self, x0, y0, x1, y1, col, width=1):
        n = int(max(abs(x1 - x0), abs(y1 - y0)) * 2) + 1
        for i in range(n + 1):
            t = i / n
            x = x0 + (x1 - x0) * t
            y = y0 + (y1 - y0) * t
            if width <= 1:
                self.put(np.floor(x), np.floor(y), col)
            else:
                r = (width - 1) / 2
                self.rect(np.floor(x - r), np.floor(y - r), np.floor(x + r), np.floor(y + r), col)

    # -- post-traitements -------------------------------------------------
    def mask(self):
        return self.px[:, :, 3] > 0

    def outline(self, col, diagonal=False, darken_from_neighbor=0.0):
        """Contour d'un pixel autour de la silhouette.

        darken_from_neighbor > 0 : contour « sélectif » = couleur voisine assombrie,
        mélangée à `col` (technique classique pour adoucir le contour noir).
        """
        m = self.mask()
        out = self.px.copy()
        offs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        if diagonal:
            offs += [(1, 1), (1, -1), (-1, 1), (-1, -1)]
        base = np.array(col, np.float32)
        for y in range(self.h):
            for x in range(self.w):
                if m[y, x]:
                    continue
                for dx, dy in offs:
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < self.w and 0 <= ny < self.h and m[ny, nx]:
                        if darken_from_neighbor > 0:
                            nb = self.px[ny, nx, :3].astype(np.float32) * 0.35
                            c = base * (1 - darken_from_neighbor) + nb * darken_from_neighbor
                        else:
                            c = base
                        out[y, x, :3] = np.clip(c, 0, 255).astype(np.uint8)
                        out[y, x, 3] = 255
                        break
        self.px = out

    def shift(self, dx, dy):
        self.px = np.roll(np.roll(self.px, dy, axis=0), dx, axis=1)

    def flip_x(self):
        self.px = self.px[:, ::-1].copy()


def paste(dst: np.ndarray, src: np.ndarray, x: int, y: int):
    h, w = src.shape[:2]
    region = dst[y:y + h, x:x + w]
    m = src[:, :, 3] > 0
    region[m] = src[m]


def save_png(path: str, rgba: np.ndarray):
    """Écrit un PNG RGBA 8 bits sans dépendance externe."""
    h, w = rgba.shape[:2]
    raw = b''.join(b'\x00' + rgba[y].astype(np.uint8).tobytes() for y in range(h))

    def chunk(tag, data):
        c = struct.pack('>I', len(data)) + tag + data
        return c + struct.pack('>I', zlib.crc32(tag + data) & 0xFFFFFFFF)

    png = b'\x89PNG\r\n\x1a\n'
    png += chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
    png += chunk(b'IDAT', zlib.compress(raw, 9))
    png += chunk(b'IEND', b'')
    with open(path, 'wb') as f:
        f.write(png)


def upscale(rgba: np.ndarray, k: int, bg=(40, 40, 48)) -> np.ndarray:
    """Agrandissement « au pixel » sur fond uni, pour les aperçus."""
    big = np.repeat(np.repeat(rgba, k, axis=0), k, axis=1).astype(np.float32)
    a = big[:, :, 3:4] / 255.0
    out = np.empty_like(big)
    out[:, :, :3] = big[:, :, :3] * a + np.array(bg, np.float32) * (1 - a)
    out[:, :, 3] = 255
    return out.astype(np.uint8)
