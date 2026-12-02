"""Draws the Prismatte logo and writes every icon file the app uses.

Run from the repo root:  python app/packaging/make_logo.py
Design: a faceted glass prism splitting light into R, G, B rays (the colour
channels you composite with), on a dark rounded tile.
"""
from PIL import Image, ImageDraw, ImageFilter, ImageFont

S = 1024  # master size; everything is drawn here and scaled down


def lerp(a, b, t):
    return tuple(round(x + (y - x) * t) for x, y in zip(a, b))


def vgradient(size, top, bottom):
    g = Image.new("RGBA", (1, size))
    for y in range(size):
        g.putpixel((0, y), lerp(top, bottom, y / (size - 1)) + (255,))
    return g.resize((size, size))


def logo(tile=True):
    img = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    if tile:
        mask = Image.new("L", (S, S), 0)
        ImageDraw.Draw(mask).rounded_rectangle((40, 40, S - 40, S - 40), radius=200, fill=255)
        img.paste(vgradient(S, (34, 30, 64), (12, 12, 24)), mask=mask)
    else:
        mask = Image.new("L", (S, S), 255)

    # Rays: three wedges fanning out to the right from the prism's right face.
    rays = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    rd = ImageDraw.Draw(rays)
    src = (590, 560)
    for i, col in enumerate([(255, 70, 90), (60, 230, 120), (70, 140, 255)]):
        y0 = 360 + i * 190
        rd.polygon([src, (S, y0 - 20), (S, y0 + 120)], fill=col + (230,))
    glow = rays.filter(ImageFilter.GaussianBlur(28))
    rays_layer = Image.alpha_composite(glow, rays)
    clip = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    clip.paste(rays_layer, mask=mask)
    img = Image.alpha_composite(img, clip)

    # Prism: an upright triangle split into three shaded facets around its centre.
    top, left, right = (420, 190), (150, 800), (690, 800)
    c = (420, 600)
    d = ImageDraw.Draw(img)
    d.polygon([top, left, c], fill=(120, 225, 245, 255))   # left facet (lit)
    d.polygon([top, right, c], fill=(70, 150, 220, 255))   # right facet
    d.polygon([left, right, c], fill=(105, 80, 200, 255))  # bottom facet (shadow)
    for a, b in [(top, left), (left, right), (right, top), (top, c), (left, c), (right, c)]:
        d.line([a, b], fill=(235, 250, 255, 255), width=10)
    return img


def sized(img, n):
    return img.resize((n, n), Image.LANCZOS)


def document_icon(mark):
    """Project-file icon: a white page with a folded corner, the logo and 'OVE'."""
    img = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    fold = 220
    page = [(170, 60), (S - 170 - fold, 60), (S - 170, 60 + fold), (S - 170, S - 60), (170, S - 60)]
    d.polygon(page, fill=(245, 245, 248, 255), outline=(150, 150, 160, 255), width=10)
    d.polygon([(S - 170 - fold, 60), (S - 170 - fold, 60 + fold), (S - 170, 60 + fold)],
              fill=(210, 210, 218, 255), outline=(150, 150, 160, 255), width=10)
    font = ImageFont.truetype("arialbd.ttf", 150)
    d.text((220, 110), "OVE", font=font, fill=(90, 90, 100, 255))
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
    sized(app, 512).save("prismatte-logo.png")
    print("ok")
