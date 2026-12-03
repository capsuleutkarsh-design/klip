"""Draws the KLIP Video Editor logo and writes every icon file the app uses.

Run from the repo root:  python app/packaging/make_logo.py
Design ("Timeline Clips"): a K on a dark tile. The upright is a coral bar, the two arms are
timeline clips (teal and amber), and a white playhead with its handle runs through them.
"""
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

S = 1024  # master size; everything is drawn here and scaled down
CORAL, TEAL, AMBER = (232, 67, 95), (56, 196, 180), (255, 184, 64)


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
    img.paste(gradient(S, (30, 32, 40), (16, 17, 22)), mask=tile)

    def layer(color, mask):
        nonlocal img
        rgba = Image.new("RGBA", (S, S), color + (255,))
        rgba.putalpha(mask)
        img = Image.alpha_composite(img, rgba)

    # Upright: coral bar
    bar = Image.new("L", (S, S), 0)
    ImageDraw.Draw(bar).rounded_rectangle((290, 240, 400, 784), radius=40, fill=255)
    layer(CORAL, bar)

    # Arms: two clips leaving the bar's middle, rotated up (teal) and down (amber)
    def clip(angle):
        m = Image.new("L", (S, S), 0)
        ImageDraw.Draw(m).rounded_rectangle((430, 452, 820, 572), radius=44, fill=255)
        return m.rotate(angle, center=(430, 512), resample=Image.BICUBIC)

    layer(TEAL, clip(42))
    layer(AMBER, clip(-42))

    # Playhead: line with a triangular handle on top
    head = Image.new("L", (S, S), 0)
    hd = ImageDraw.Draw(head)
    hd.rectangle((604, 170, 622, 854), fill=255)
    hd.polygon([(583, 150), (643, 150), (613, 196)], fill=255)
    layer((245, 245, 250), head)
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
