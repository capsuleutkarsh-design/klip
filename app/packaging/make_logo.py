"""Draws the KLIP Video Editor logo and writes every icon file the app uses.

Run from the repo root:  python app/packaging/make_logo.py
Design: a bold K on a dark tile. The upright is a film strip (sprocket holes), the arms are a
warm gradient cut clean by a diagonal razor slice: a clip.
"""
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

S = 1024  # master size; everything is drawn here and scaled down
ORANGE, MAGENTA = (255, 138, 30), (255, 46, 136)


def lerp(a, b, t):
    return tuple(round(x + (y - x) * t) for x, y in zip(a, b))


def gradient(size, c0, c1, horizontal=False):
    g = Image.new("RGB", (size, 1) if horizontal else (1, size))
    for i in range(size):
        g.putpixel((i, 0) if horizontal else (0, i), lerp(c0, c1, i / (size - 1)))
    return g.resize((size, size))


def diag_gradient(c0, c1):
    # top-left -> bottom-right
    h = gradient(S, (0, 0, 0), (255, 255, 255), horizontal=True).convert("L")
    v = gradient(S, (0, 0, 0), (255, 255, 255)).convert("L")
    t = ImageChops.add(h, v, scale=2.0)
    a, b = Image.new("RGB", (S, S), c0), Image.new("RGB", (S, S), c1)
    return Image.composite(b, a, t)


def logo():
    img = Image.new("RGBA", (S, S), (0, 0, 0, 0))

    # Tile
    tile = Image.new("L", (S, S), 0)
    ImageDraw.Draw(tile).rounded_rectangle((40, 40, S - 40, S - 40), radius=210, fill=255)
    img.paste(gradient(S, (30, 30, 38), (12, 12, 16)), mask=tile)

    # Arms of the K (upper and lower diagonals), as one mask
    arms = Image.new("L", (S, S), 0)
    d = ImageDraw.Draw(arms)
    d.polygon([(400, 512), (640, 200), (800, 200), (520, 560)], fill=255)   # upper arm
    d.polygon([(470, 500), (560, 470), (800, 824), (640, 824)], fill=255)   # lower arm

    # Razor slice: a thin diagonal gap through both arms
    cut = Image.new("L", (S, S), 0)
    ImageDraw.Draw(cut).polygon([(330, 700), (860, 310), (880, 340), (350, 730)], fill=255)
    arms = ImageChops.subtract(arms, cut)

    # Soft glow under the arms, then the gradient arms
    glow = Image.new("RGBA", (S, S), MAGENTA + (0,))
    glow.putalpha(arms.filter(ImageFilter.GaussianBlur(30)).point(lambda v: v * 0.55))
    img = Image.alpha_composite(img, glow)
    arms_rgba = diag_gradient(ORANGE, MAGENTA).convert("RGBA")
    arms_rgba.putalpha(arms)
    img = Image.alpha_composite(img, arms_rgba)

    # Upright: a film strip with sprocket holes
    strip = Image.new("L", (S, S), 0)
    ImageDraw.Draw(strip).rounded_rectangle((230, 200, 400, 824), radius=26, fill=255)
    holes = Image.new("L", (S, S), 0)
    hd = ImageDraw.Draw(holes)
    for y in range(236, 800, 82):
        hd.rounded_rectangle((252, y, 286, y + 44), radius=8, fill=255)
        hd.rounded_rectangle((344, y, 378, y + 44), radius=8, fill=255)
    strip = ImageChops.subtract(strip, holes)
    white = Image.new("RGBA", (S, S), (245, 245, 250, 255))
    white.putalpha(strip)
    img = Image.alpha_composite(img, white)
    return img


def sized(img, n):
    return img.resize((n, n), Image.LANCZOS)


def document_icon(mark):
    """Project-file icon: a white page with a folded corner, the logo and 'KLIP'."""
    img = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    fold = 220
    page = [(170, 60), (S - 170 - fold, 60), (S - 170, 60 + fold), (S - 170, S - 60), (170, S - 60)]
    d.polygon(page, fill=(245, 245, 248, 255), outline=(150, 150, 160, 255), width=10)
    d.polygon([(S - 170 - fold, 60), (S - 170 - fold, 60 + fold), (S - 170, 60 + fold)],
              fill=(210, 210, 218, 255), outline=(150, 150, 160, 255), width=10)
    font = ImageFont.truetype("arialbd.ttf", 130)
    d.text((215, 120), "KLIP", font=font, fill=(90, 90, 100, 255))
    img.alpha_composite(sized(mark, 520), (252, 380))
    return img


if __name__ == "__main__":
    app = logo()
    doc = document_icon(app)
    app.save("app/packaging/windows/olive.ico", sizes=[(n, n) for n in (16, 24, 32, 48, 64, 128, 256)])
    doc.save("app/packaging/windows/olive_ove.ico", sizes=[(n, n) for n in (16, 24, 32, 48, 256)])
    app.save("app/packaging/macos/olive.icns")
    sized(app, 160).save("app/ui/graphics/olive-splash.png")
    for n in (16, 32, 48, 64, 128, 256, 512):
        base = f"app/packaging/linux/icons/{n}x{n}/"
        sized(app, n).save(base + "org.olivevideoeditor.Olive.png")
        sized(doc, n).save(base + "application-vnd.olive-project.png")
    sized(app, 512).save("klip-logo.png")
    print("ok")
