# KLIP Video Editor - based on Olive Non-Linear Video Editor
# Copyright (C) 2026 Utkarsh
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.

"""Draws KLIP Dark's icon set: thin, rounded, mid-grey line icons (DaVinci Resolve-like).

Every icon is drawn on a 64x64 grid at 8x supersampling and downscaled to 16/32/64/128 px,
each with a dimmed .disabled variant. Output: app/ui/style/klip-dark/png/<name>.<size>[.disabled].png

    python app/packaging/make_icons.py            # writes the PNGs
    python app/packaging/make_icons.py --sheet x.png   # also writes a contact sheet
"""
import math
import os
import sys

from PIL import Image, ImageDraw, ImageFont

SS = 8                      # supersampling: 64-unit grid -> 512 px canvas
W = 4.6                     # stroke width in grid units (~1.15 px at 16 px)
NORMAL = (205, 205, 210)
DISABLED = (88, 88, 95)
RED = (232, 72, 80)
SIZES = (16, 32, 64, 128)
FONTS = 'C:/Windows/Fonts/'

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'ui', 'style', 'klip-dark', 'png')


class Pen:
    """Draws into a single-channel mask; value 0 erases."""

    def __init__(self):
        self.mask = Image.new('L', (64 * SS, 64 * SS), 0)
        self.d = ImageDraw.Draw(self.mask)
        self.accent = None  # optional (mask, colour) layered on top

    @staticmethod
    def _p(pts):
        return [(x * SS, y * SS) for x, y in pts]

    def line(self, *xy, w=W, v=255):
        pts = list(zip(xy[0::2], xy[1::2]))
        self.d.line(self._p(pts), fill=v, width=round(w * SS), joint='curve')
        r = w * SS / 2
        for x, y in (pts[0], pts[-1]):
            self.d.ellipse((x * SS - r, y * SS - r, x * SS + r, y * SS + r), fill=v)

    def poly(self, *xy, w=W, v=255):
        """Closed outline."""
        self.line(*xy, xy[0], xy[1], w=w, v=v)

    def fill(self, *xy, v=255):
        pts = list(zip(xy[0::2], xy[1::2]))
        self.d.polygon(self._p(pts), fill=v)
        # soften corners with a thin stroke of the same value
        self.d.line(self._p(pts + [pts[0]]), fill=v, width=round(2 * SS), joint='curve')

    def rect(self, x0, y0, x1, y1, r=4, w=W, v=255):
        self.d.rounded_rectangle((x0 * SS, y0 * SS, x1 * SS, y1 * SS), radius=r * SS, outline=v, width=round(w * SS))

    def rectf(self, x0, y0, x1, y1, r=3, v=255):
        self.d.rounded_rectangle((x0 * SS, y0 * SS, x1 * SS, y1 * SS), radius=r * SS, fill=v)

    def circle(self, cx, cy, r, w=W, v=255):
        self.d.ellipse(((cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS), outline=v, width=round(w * SS))

    def circlef(self, cx, cy, r, v=255):
        self.d.ellipse(((cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS), fill=v)

    def arc(self, cx, cy, r, a0, a1, w=W, v=255):
        """Angles in degrees, clockwise from 3 o'clock (PIL convention), with round caps."""
        n = max(8, int(abs(a1 - a0) / 4))
        pts = []
        for i in range(n + 1):
            a = math.radians(a0 + (a1 - a0) * i / n)
            pts += [cx + r * math.cos(a), cy + r * math.sin(a)]
        self.line(*pts, w=w, v=v)

    def bezier(self, p0, p1, p2, p3, w=W, v=255):
        pts = []
        for i in range(41):
            t = i / 40
            mt = 1 - t
            for k in (0, 1):
                pts.append(mt ** 3 * p0[k] + 3 * mt * mt * t * p1[k] + 3 * mt * t * t * p2[k] + t ** 3 * p3[k])
        self.line(*pts, w=w, v=v)

    def text(self, s, font, size, cx=32, cy=32, v=255):
        f = ImageFont.truetype(FONTS + font, size * SS)
        self.d.text((cx * SS, cy * SS), s, font=f, fill=v, anchor='mm')

    def badge(self):
        """Small corner triangle: 'this button opens a menu'."""
        self.fill(50, 61, 61, 61, 61, 50)


# ---------------------------------------------------------------------------------------------
# Icon definitions: name -> function(pen)

ICONS = {}


def icon(name):
    def reg(f):
        ICONS[name] = f
        return f
    return reg


def plus(p, cx=32, cy=32, s=13, w=W):
    p.line(cx - s, cy, cx + s, cy, w=w)
    p.line(cx, cy - s, cx, cy + s, w=w)


@icon('plus')
def _(p):
    plus(p)


@icon('minus')
def _(p):
    p.line(19, 32, 45, 32)


@icon('add-button')
def _(p):
    plus(p, 30, 30, 14)
    p.badge()


@icon('add-effect')
def _(p):
    p.rect(18, 20, 56, 54)
    plus(p, 13, 13, 7, w=4)
    # four-point sparkle
    p.fill(37, 26, 40, 34, 48, 37, 40, 40, 37, 48, 34, 40, 26, 37, 34, 34)


@icon('add-transition')
def _(p):
    p.rect(18, 20, 56, 54)
    plus(p, 13, 13, 7, w=4)
    p.fill(54, 22, 54, 52, 20, 52)


def text_lines(p, spans, ys=(17, 27, 37, 47)):
    for (x0, x1), y in zip(spans, ys):
        p.line(x0, y, x1, y)


F = (12, 52)
text_aligns = {
    'align-left': [F, (12, 40), F, (12, 34)],
    'align-right': [F, (24, 52), F, (30, 52)],
    'align-center': [F, (20, 44), F, (23, 41)],
    'align-justify-left': [F, F, F, (12, 34)],
    'align-justify-right': [F, F, F, (30, 52)],
    'align-justify-center': [F, F, F, (21, 43)],
    'align-justify-all': [F, F, F, F],
}
for _n, _s in text_aligns.items():
    ICONS[_n] = (lambda s: (lambda p: text_lines(p, s)))(_s)


def valign(p, y):
    p.rect(9, 9, 55, 55, r=6, w=3)
    p.line(20, y - 5, 44, y - 5)
    p.line(24, y + 5, 40, y + 5)


ICONS['align-v-top'] = lambda p: valign(p, 22)
ICONS['align-v-middle'] = lambda p: valign(p, 32)
ICONS['align-v-bottom'] = lambda p: valign(p, 42)


@icon('arrow')
def _(p):
    p.poly(20, 9, 20, 49, 30, 40, 37, 54, 43, 51, 36, 37, 49, 37)


@icon('audiosource')
def _(p):
    p.poly(9, 25, 19, 25, 31, 14, 31, 50, 19, 39, 9, 39)
    p.arc(32, 32, 10, -40, 40)
    p.arc(32, 32, 19, -42, 42)


@icon('videosource')
def _(p):
    p.rect(7, 18, 42, 46, r=5)
    p.poly(43, 28, 56, 20, 56, 44, 43, 36)


@icon('imagesource')
def _(p):
    p.rect(8, 12, 56, 52, r=5)
    p.line(10, 48, 24, 32, 34, 42, 42, 35, 54, 48)
    p.circlef(41, 23, 4)


@icon('beam')
def _(p):
    p.line(32, 15, 32, 49)
    p.line(23, 10, 27, 10, 32, 15, 37, 10, 41, 10)
    p.line(23, 54, 27, 54, 32, 49, 37, 54, 41, 54)


@icon('box')
def _(p):
    segs = [(10, 10, 20, 10), (28, 10, 36, 10), (44, 10, 54, 10),
            (10, 54, 20, 54), (28, 54, 36, 54), (44, 54, 54, 54),
            (10, 10, 10, 20), (10, 28, 10, 36), (10, 44, 10, 54),
            (54, 10, 54, 20), (54, 28, 54, 36), (54, 44, 54, 54)]
    for s in segs:
        p.line(*s)


@icon('clock')
def _(p):
    p.circle(32, 32, 22)
    p.line(32, 19, 32, 32, 41, 38)


@icon('color-picker')
def _(p):
    p.line(13, 51, 17, 47)
    p.poly(17, 47, 35, 29, 39, 33, 21, 51, w=4)
    p.line(31, 25, 43, 37, w=5)
    p.circlef(46, 18, 8)
    p.line(41, 23, 37, 27, w=7)


@icon('copy')
def _(p):
    p.rect(10, 22, 42, 54, r=5)
    p.line(22, 17, 22, 14, 26, 10, 50, 10, 54, 14, 54, 38, 50, 42, 47, 42)


@icon('paste')
def _(p):
    p.rect(13, 13, 51, 56, r=5)
    p.rectf(23, 7, 41, 18, r=3)
    p.line(22, 32, 42, 32, w=4)
    p.line(22, 42, 36, 42, w=4)


@icon('diamond')
def _(p):
    p.fill(32, 10, 54, 32, 32, 54, 10, 32)


def folder_outline(p):
    p.poly(8, 19, 8, 50, 56, 50, 56, 24, 31, 24, 26, 16, 11, 16)


@icon('folder')
def _(p):
    folder_outline(p)


@icon('dirup')
def _(p):
    folder_outline(p)
    p.line(32, 44, 32, 30, w=4)
    p.line(26, 35, 32, 29, 38, 35, w=4)


@icon('open')
def _(p):
    p.line(50, 28, 50, 22, 30, 22, 25, 14, 10, 14, 8, 17, 8, 50)
    p.poly(8, 50, 17, 31, 59, 31, 50, 50)


@icon('save')
def _(p):
    p.poly(10, 10, 45, 10, 54, 19, 54, 54, 10, 54)
    p.line(21, 11, 21, 21, 40, 21, 40, 11, w=4)
    p.rect(19, 35, 45, 54, r=2, w=4)


@icon('new')
def _(p):
    p.poly(14, 7, 37, 7, 50, 20, 50, 57, 14, 57)
    p.line(37, 8, 37, 20, 49, 20, w=4)
    plus(p, 30, 38, 7, w=4)
    p.badge()


@icon('error')
def _(p):
    p.circlef(32, 32, 26)
    p.line(23, 23, 41, 41, w=6, v=0)
    p.line(41, 23, 23, 41, w=6, v=0)


@icon('eye-opened')
def _(p):
    p.arc(32, 52, 30, 222, 318)
    p.arc(32, 12, 30, 42, 138)
    p.circlef(32, 32, 7)


@icon('eye-closed')
def _(p):
    p.arc(32, 12, 30, 42, 138)
    p.line(32, 42, 32, 49, w=4)
    p.line(20, 39, 16, 45, w=4)
    p.line(44, 39, 48, 45, w=4)


@icon('export')
def _(p):
    p.line(12, 36, 12, 52, 52, 52, 52, 36)
    p.line(32, 42, 32, 10)
    p.line(22, 20, 32, 10, 42, 20)


@icon('import')
def _(p):
    p.line(12, 36, 12, 52, 52, 52, 52, 36)
    p.line(32, 8, 32, 40)
    p.line(22, 30, 32, 40, 42, 30)


@icon('filter')
def _(p):
    p.poly(10, 13, 54, 13, 37, 32, 37, 51, 27, 45, 27, 32)


@icon('hand')
def _(p):
    for x, top in ((22, 18), (29, 12), (36, 13), (43, 19)):
        p.line(x, 34, x, top, w=6)
    p.line(15, 38, 21, 46, w=6)
    p.rectf(18, 30, 47, 54, r=10)
    p.line(10, 33, 18, 44, w=6)


@icon('iconview')
def _(p):
    for x, y in ((10, 10), (35, 10), (10, 35), (35, 35)):
        p.rect(x, y, x + 19, y + 19, r=4)


@icon('listview')
def _(p):
    for y in (17, 32, 47):
        p.circlef(13, y, 3.2)
        p.line(22, y, 53, y)


@icon('treeview')
def _(p):
    p.circlef(13, 15, 3.2)
    p.line(22, 15, 53, 15)
    p.line(13, 22, 13, 46, 22, 46, w=3.5)
    p.line(13, 31, 22, 31, w=3.5)
    p.line(29, 31, 53, 31)
    p.line(29, 46, 53, 46)


@icon('lock-closed')
def _(p):
    p.rect(13, 29, 51, 55, r=5)
    p.line(21, 29, 21, 22)
    p.line(43, 29, 43, 22)
    p.arc(32, 22, 11, 180, 360)
    p.circlef(32, 41, 3.5)
    p.line(32, 41, 32, 47, w=3.5)


@icon('lock-opened')
def _(p):
    p.rect(13, 29, 51, 55, r=5)
    p.line(43, 29, 43, 18)
    p.arc(32, 18, 11, 180, 360)
    p.line(21, 18, 21, 21)
    p.circlef(32, 41, 3.5)
    p.line(32, 41, 32, 47, w=3.5)


@icon('magnet')
def _(p):
    p.line(17, 52, 17, 30, w=10)
    p.line(47, 52, 47, 30, w=10)
    p.arc(32, 30, 15, 180, 360, w=10)
    p.line(10, 44, 24, 44, w=2.5, v=0)
    p.line(40, 44, 54, 44, w=2.5, v=0)


@icon('map')
def _(p):
    p.rect(8, 14, 56, 50, r=5)
    p.rectf(30, 30, 48, 43, r=2)


def nodes_ltr(p):
    p.rect(7, 26, 21, 38, r=3, w=4)
    p.rect(43, 10, 57, 22, r=3, w=4)
    p.rect(43, 42, 57, 54, r=3, w=4)
    p.line(21, 32, 30, 32, 34, 16, 43, 16, w=3.5)
    p.line(30, 32, 34, 48, 43, 48, w=3.5)


ICONS['nodes_ltr'] = nodes_ltr
ICONS['nodes_rtl'] = ('nodes_ltr', Image.FLIP_LEFT_RIGHT)
ICONS['nodes_ttb'] = ('nodes_ltr', Image.TRANSPOSE)
ICONS['nodes_btt'] = ('nodes_ltr', Image.TRANSVERSE)


# Transport: filled glyphs
@icon('play')
def _(p):
    p.fill(19, 12, 51, 32, 19, 52)


@icon('pause')
def _(p):
    p.rectf(17, 12, 27, 52)
    p.rectf(37, 12, 47, 52)


@icon('ff')
def _(p):
    p.fill(9, 15, 31, 32, 9, 49)
    p.fill(31, 15, 53, 32, 31, 49)


ICONS['rew'] = ('ff', Image.FLIP_LEFT_RIGHT)


@icon('next')
def _(p):
    p.fill(13, 14, 41, 32, 13, 50)
    p.rectf(43, 14, 50, 50, r=2)


ICONS['prev'] = ('next', Image.FLIP_LEFT_RIGHT)


@icon('record')
def _(p):
    p.circlef(32, 32, 16)


@icon('razor')
def _(p):
    p.rectf(8, 20, 56, 44, r=4)
    p.rectf(22, 29, 42, 35, r=3, v=0)
    p.circlef(8, 32, 5, v=0)
    p.circlef(56, 32, 5, v=0)


@icon('undo')
def _(p):
    p.line(18, 24, 40, 24)
    p.arc(40, 37, 13, 270, 450)
    p.line(40, 50, 24, 50)
    p.line(26, 16, 18, 24, 26, 32)


ICONS['redo'] = ('undo', Image.FLIP_LEFT_RIGHT)


def h_arrow(p, x0, x1, y=32, w=4, head=6):
    p.line(x0, y, x1, y, w=w)
    if x1 > x0:
        p.line(x1 - head, y - head, x1, y, x1 - head, y + head, w=w)
    else:
        p.line(x1 + head, y - head, x1, y, x1 + head, y + head, w=w)


@icon('ripple')
def _(p):
    p.line(26, 12, 32, 12, 32, 52, 26, 52)
    h_arrow(p, 24, 8)
    h_arrow(p, 40, 56)


@icon('rolling')
def _(p):
    p.line(24, 12, 29, 12, 29, 52, 24, 52)
    p.line(40, 12, 35, 12, 35, 52, 40, 52)
    h_arrow(p, 20, 6)
    h_arrow(p, 44, 58)


@icon('slide')
def _(p):
    p.rect(24, 14, 40, 50, r=3)
    h_arrow(p, 19, 5)
    h_arrow(p, 45, 59)


@icon('slip')
def _(p):
    p.line(9, 14, 9, 50)
    p.line(55, 14, 55, 50)
    p.line(18, 32, 46, 32, w=4)
    p.line(24, 26, 18, 32, 24, 38, w=4)
    p.line(40, 26, 46, 32, 40, 38, w=4)


@icon('sequence')
def _(p):
    p.rectf(8, 12, 38, 22, r=3)
    p.rectf(18, 27, 56, 37, r=3)
    p.rectf(8, 42, 32, 52, r=3)


@icon('track-tool')
def _(p):
    p.rectf(28, 12, 56, 22, r=3)
    p.rectf(36, 27, 56, 37, r=3)
    p.rectf(31, 42, 56, 52, r=3)
    h_arrow(p, 7, 24, head=5)


@icon('transition-tool')
def _(p):
    p.rect(8, 8, 48, 48, r=4)
    p.fill(46, 10, 46, 46, 10, 46)
    p.badge()


@icon('smooth_edges')
def _(p):
    p.bezier((12, 14), (44, 14), (20, 50), (52, 50))


@icon('subtitles')
def _(p):
    p.rect(7, 13, 57, 51, r=5)
    p.line(16, 34, 36, 34, w=4)
    p.line(41, 34, 48, 34, w=4)
    p.line(16, 42, 24, 42, w=4)
    p.line(29, 42, 48, 42, w=4)


@icon('text-edit')
def _(p):
    p.poly(13, 51, 16, 40, 42, 14, 50, 22, 24, 48)
    p.line(37, 19, 45, 27, w=4)


@icon('text-bold')
def _(p):
    p.text('B', 'segoeuib.ttf', 48)


@icon('text-italic')
def _(p):
    p.text('I', 'segoeuii.ttf', 50)


@icon('text-underline')
def _(p):
    p.text('U', 'segoeui.ttf', 42, cy=27)
    p.line(16, 54, 48, 54, w=4)


@icon('text-strikethrough')
def _(p):
    p.text('S', 'segoeui.ttf', 48)
    p.line(12, 34, 52, 34, w=4)


@icon('text-small-caps')
def _(p):
    p.text('T', 'segoeui.ttf', 46, cx=22, cy=30)
    p.text('T', 'segoeui.ttf', 30, cx=46, cy=36)


def chevron(p, *pts):
    p.line(*pts, w=5.5)


ICONS['tri-down'] = lambda p: chevron(p, 16, 24, 32, 40, 48, 24)
ICONS['tri-up'] = lambda p: chevron(p, 16, 40, 32, 24, 48, 40)
ICONS['tri-left'] = lambda p: chevron(p, 40, 16, 24, 32, 40, 48)
ICONS['tri-right'] = lambda p: chevron(p, 24, 16, 40, 32, 24, 48)


def magnifier(p):
    p.circle(27, 27, 17)
    p.line(40, 40, 54, 54, w=6.5)


@icon('zoomin')
def _(p):
    magnifier(p)
    plus(p, 27, 27, 8, w=4)


@icon('zoomout')
def _(p):
    magnifier(p)
    p.line(19, 27, 35, 27, w=4)


# Page bar (workspaces), Resolve-style
@icon('page-edit')
def _(p):
    p.rect(6, 14, 58, 50, r=5)
    p.rectf(12, 22, 34, 29, r=2)
    p.rectf(26, 34, 52, 41, r=2)
    p.line(30, 9, 30, 55, w=3.5)


@icon('page-effects')
def _(p):
    p.fill(28, 8, 32, 24, 48, 28, 32, 32, 28, 48, 24, 32, 8, 28, 24, 24)
    p.fill(47, 38, 49, 45, 56, 47, 49, 49, 47, 56, 45, 49, 38, 47, 45, 45)


@icon('page-color')
def _(p):
    p.circle(32, 32, 22)
    p.circle(32, 32, 9, w=3.5)
    for a in (0, 120, 240):
        r = math.radians(a - 90)
        p.circlef(32 + 15.5 * math.cos(r), 32 + 15.5 * math.sin(r), 3)


@icon('page-audio')
def _(p):
    for x, h in ((10, 8), (19, 18), (28, 26), (37, 14), (46, 22), (55, 10)):
        p.line(x, 32 - h / 2 - 2, x, 32 + h / 2 + 2)


@icon('page-compositing')
def _(p):
    nodes_ltr(p)


# ---------------------------------------------------------------------------------------------

def render_mask(name):
    f = ICONS[name]
    if isinstance(f, tuple):
        base, op = f
        return render_mask(base).transpose(op)
    p = Pen()
    f(p)
    return p.mask


def colorize(mask, rgb, size):
    m = mask.resize((size, size), Image.LANCZOS)
    im = Image.new('RGBA', (size, size), rgb + (0,))
    im.putalpha(m)
    return im


def main():
    os.makedirs(OUT, exist_ok=True)
    sheet_path = sys.argv[sys.argv.index('--sheet') + 1] if '--sheet' in sys.argv else None
    tiles = []
    for name in sorted(ICONS):
        mask = render_mask(name)
        color = RED if name in ('error', 'record') else NORMAL
        for s in SIZES:
            colorize(mask, color, s).save(os.path.join(OUT, f'{name}.{s}.png'))
            colorize(mask, DISABLED, s).save(os.path.join(OUT, f'{name}.{s}.disabled.png'))
        tiles.append((name, mask, color))

    if sheet_path:
        cols, cell = 10, 96
        rows = (len(tiles) + cols - 1) // cols
        sheet = Image.new('RGB', (cols * cell, rows * cell + 80), (38, 38, 41))
        d = ImageDraw.Draw(sheet)
        for i, (name, mask, color) in enumerate(tiles):
            x, y = (i % cols) * cell, (i // cols) * cell
            im = colorize(mask, color, 48)
            sheet.paste(im, (x + 24, y + 8), im)
            small = colorize(mask, color, 16)
            sheet.paste(small, (x + 76, y + 8), small)
            d.text((x + 2, y + 70), name[:16], fill=(170, 170, 175))
        sheet.save(sheet_path)
    print(len(ICONS), 'icons ->', os.path.normpath(OUT))


if __name__ == '__main__':
    main()
