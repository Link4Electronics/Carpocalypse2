"""The race load's controls pages: controller.png, labelled with the PC game's menu fonts.

    python controls.py <game folder> <output folder>

Writes, for dc_loading.c: CONTROLS.RLE, CONTROLS2.RLE, CONTROLS3.RLE (640x480
pages: 256 RGB565 colours, then runs of length and colour bytes), PROMPT.A8 (the
alpha of "press A", 440x30), the same for the VMU notices of dc_options.c
(VMU*.A8) and LOADSCRN.565 (the game's loading screen, raw
RGB565); and a PNG of each page. The button mapping shown is the one in
dc_padmap.h. Needs Pillow.
"""
import os
import struct
import sys

from PIL import Image, ImageDraw

if len(sys.argv) != 3:
    sys.exit(__doc__)
GAME, OUT = sys.argv[1:]
FONTS = os.path.join(GAME, 'DATA', '64x48x8', 'FONTS')

# FontCol.TXT, top and bottom corner colours
GREEN = ((0, 255, 0), (0, 140, 60))
GREEN_LIT = ((128, 255, 128), (0, 255, 0))
RED = ((255, 0, 0), (203, 0, 23))
SERP_RED = ((255, 80, 80), (193, 0, 13))
CP437 = {'É': 144, 'Á': 160, 'Í': 161, 'Ó': 162, 'Ú': 163, 'Ñ': 165}
BLANK = {'serp30': 20, 'serp15': 10, 'hand15': 10}  # blank widths of their FONT.TXT
S = 3  # supersampling of the lines; the game's bitmap fonts are drawn at 1x
# face button colours of controller.png
BUTTON = {'A': (240, 110, 120), 'X': (250, 235, 40), 'Y': (140, 215, 165)}


def twt(path):
    b = open(path, 'rb').read()
    n = struct.unpack_from('<I', b, 4)[0]
    off, out = 8 + n * 56, {}
    for i in range(n):
        size, name = struct.unpack_from('<I52s', b, 8 + i * 56)
        out[name.split(b'\0')[0].decode('latin-1').upper()] = b[off:off + size]
        off += (size + 3) & ~3
    return out


def font(name):
    """{character code: RGBA glyph} of a font's PIXIES.P16, parsed as font.c does."""
    p = twt(os.path.join(FONTS, name + '.TWT'))['PIXIES.P16']
    pos, header, glyphs = 0, None, {}
    while pos + 8 <= len(p):
        chunk, size = struct.unpack_from('>II', p, pos)
        d = p[pos + 8:pos + 8 + size]
        if chunk == 0x3d:
            row_bytes, w, h = struct.unpack_from('>HHH', d, 1)
            header = (row_bytes, w, h, d[13:].split(b'\0')[0].decode())
        elif chunk == 0x21 and header:
            row_bytes, w, h, label = header
            pixels = d[len(d) - h * row_bytes:]
            im = Image.new('RGBA', (w, h))
            for y in range(h):
                for x in range(w):
                    v = struct.unpack_from('<H', pixels, y * row_bytes + x * 2)[0]
                    a, r, g, b = (v >> 12) * 17, (v >> 8 & 15) * 17, (v >> 4 & 15) * 17, (v & 15) * 17
                    im.putpixel((x, y), (0, 0, 0, 0) if (r, g, b) == (255, 0, 255) else (r, g, b, a))
            if label.split('.')[0].isdigit():
                glyphs[int(label.split('.')[0])] = im
            header = None
        pos += 8 + size
    return glyphs


fonts = {n: font(n) for n in BLANK}
texts = []


def glyphs(s, f):
    out = []
    for c in s.upper():
        if c == ' ':
            out.append((None, BLANK[f]))
        else:
            g = fonts[f][CP437.get(c, ord(c))]  # KeyError: the game font lacks it
            out.append((g, g.getbbox()[2] + 1))
    return out


def width(s, f):
    return sum(w for _, w in glyphs(s, f))


def text(x, y, s, f, colour, anchor='l'):
    w = width(s, f)
    x -= {'l': 0, 'm': w // 2, 'r': w}[anchor]
    assert 0 <= x and x + w <= 640, s
    texts.append((x, y, s, f, colour))


def tinted(g, size, colour):  # texel * corner colour, as CreatePolyFont does
    out = g.copy()
    px = out.load()
    for j in range(g.height):
        t = min(j / (size - 1), 1.0)
        c = [colour[0][k] * (1 - t) + colour[1][k] * t for k in range(3)]
        for i in range(g.width):
            r, gg, b, a = px[i, j]
            px[i, j] = (int(c[0] * r / 255), int(c[1] * gg / 255), int(c[2] * b / 255), a)
    return out


def draw_texts(picture):
    for x, y, s, f, colour in texts:
        for g, w in glyphs(s, f):
            if g is not None:
                picture.alpha_composite(tinted(g, 32 if f == 'serp30' else 16, colour), (x, y))
            x += w
    texts.clear()
    return picture.convert('RGB')


def controller():
    """The reference picture as it is, with only its white surroundings made transparent."""
    im = Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'controller.png')).convert('RGBA')
    assert im.size == (614, 325), 'the positions below are those of this picture'
    mask = im.convert('L').point(lambda v: 255 if v >= 200 else 0)
    # the picture crops the handles: close their ends so the fill stays outside
    for x0, x1 in ((205, 225), (389, 409)):
        ImageDraw.Draw(mask).line([(x0, 296), (x1, 296)], fill=0, width=2)
    ImageDraw.floodfill(mask, (0, 0), 128)
    im.putalpha(mask.point(lambda v: 0 if v == 128 else 255))
    return im.crop((150, 20, 465, 295)), (150, 20)  # without the closing rows


def P(points):
    return [(x * S, y * S) for x, y in points]


def leader(*points):
    d.line(P(points), fill=(0, 140, 60), width=2 * S, joint='curve')
    x, y = points[0]
    d.ellipse(P([(x - 3, y - 3), (x + 3, y + 3)]), fill=(0, 255, 0))


def label(x, y, title, what, anchor):
    text(x, y - 17, title, 'serp15', SERP_RED, anchor)
    text(x, y, what, 'hand15', GREEN_LIT, anchor)


def arrow(x, y, way):
    """A D-pad direction (u, d, l, r) centred on x, y."""
    tri = {'u': [(0, -5), (5, 4), (-5, 4)], 'd': [(0, 5), (5, -4), (-5, -4)],
           'l': [(-5, 0), (4, -5), (4, 5)], 'r': [(5, 0), (-4, -5), (-4, 5)]}[way]
    d.polygon(P([(x + a, y + b) for a, b in tri]), fill=(255, 0, 0))


def button(x, y, name):
    d.ellipse(P([(x - 12, y - 12), (x + 12, y + 12)]), fill=BUTTON[name], outline=(255, 255, 255), width=S)
    text(x, y - 8, name, 'serp15', ((0, 0, 0), (0, 0, 0)), 'm')


def page_driving(screen):
    # leader starts are positions in controller.png plus (13, 44), where it is pasted
    pad, (left, top) = controller()
    screen.alpha_composite(pad, (left + 13, top + 44))
    leader((203, 128), (168, 88), (158, 72), (150, 72))
    label(144, 72, 'Gatillo L', 'Freno / atrás', 'r')
    leader((212, 157), (170, 157), (160, 155), (150, 155))
    label(144, 155, 'Stick', 'Doblar', 'r')
    leader((240, 214), (200, 214), (180, 238), (164, 238))
    text(158, 221, 'Cruz', 'serp15', SERP_RED, 'r')
    for i, (ways, what) in enumerate((('lr', 'Cambiar arma'), ('u', 'Recuperar auto'), ('d', 'Cámara'))):
        y = 242 + i * 22
        text(158, y, what, 'hand15', GREEN, 'r')
        x = 158 - width(what, 'hand15') - 10
        for k, way in enumerate(reversed(ways)):
            arrow(x - 13 * k, y + 8, way)

    leader((437, 128), (472, 88), (480, 72), (490, 72))
    label(496, 72, 'Gatillo R', 'Acelerar', 'l')
    leader((414, 153), (462, 134), (490, 116))
    label(496, 116, 'Botón Y', 'Mapa', 'l')
    text(496, 134, 'Mantener: pág. 2', 'hand15', GREEN)
    leader((439, 180), (472, 178), (490, 178))
    label(496, 178, 'Botón B', 'Reparar', 'l')
    text(496, 196, '(mantener)', 'hand15', GREEN)
    leader((413, 207), (448, 234), (490, 234))
    label(496, 234, 'Botón A', 'Freno de mano', 'l')
    leader((376, 187), (364, 210), (364, 244), (474, 290), (490, 290))
    label(496, 290, 'Botón X', 'Usar arma', 'l')

    leader((320, 268), (320, 310))
    text(320, 313, 'Start', 'serp15', SERP_RED, 'm')
    text(320, 332, 'Pausa - Mantener: pág. 3', 'hand15', GREEN_LIT, 'm')


def cross(y, up, down, left, right):
    """A big D-pad centred on (320, y) with what each direction does."""
    for x0, y0, x1, y1 in ((298, y - 62, 342, y + 62), (258, y - 22, 382, y + 22)):
        d.rounded_rectangle(P([(x0, y0), (x1, y1)]), 8 * S, fill=(60, 60, 60))
    for way, x, cy in (('u', 320, y - 44), ('d', 320, y + 44), ('l', 276, y), ('r', 364, y)):
        arrow(x, cy, way)
    text(320, y - 86, up, 'hand15', GREEN_LIT, 'm')
    text(320, y + 70, down, 'hand15', GREEN_LIT, 'm')
    text(246, y - 8, left, 'hand15', GREEN_LIT, 'r')
    text(394, y - 8, right, 'hand15', GREEN_LIT, 'l')


def page_y(screen):
    button(166, 84, 'Y')
    text(188, 76, 'Mantener Y y usar la cruz', 'serp15', SERP_RED)
    cross(205, 'Comprar potencia', 'Cambiar objetivo', 'Comprar armadura', 'Comprar ofensiva')
    text(320, 310, 'Un toque en Y abre el mapa', 'hand15', GREEN, 'm')
    text(320, 332, 'Con el mapa abierto, la cruz lo mueve', 'hand15', GREEN, 'm')


def page_start(screen):
    text(320, 60, 'Mantener Start', 'serp15', SERP_RED, 'm')
    cross(168, 'Vista de cabina', 'Repetición', 'Minimapa', 'Detalle del HUD')
    for x, name, what in ((110, 'A', 'Bocina'), (250, 'X', 'Abrir puertas'), (440, 'Y', 'Inventario')):
        button(x, 268, name)
        text(x + 20, 260, what, 'hand15', GREEN_LIT)
    d.rounded_rectangle(P([(16, 298), (624, 354)]), 8 * S, outline=(120, 0, 10), width=2 * S)
    text(320, 305, 'En los menús', 'serp15', SERP_RED, 'm')
    text(320, 328, 'Stick: puntero - Cruz: moverse - A: aceptar - B: volver', 'hand15', GREEN, 'm')


def footer(page):
    """How to turn pages, and which one this is. The loading bar and the "press A"
    box are drawn by the game between y 356 and 452."""
    s = 'Cruz o gatillos: cambiar de página'
    w = width(s, 'hand15')
    x = 320 - (w + 90) // 2
    arrow(x, 466, 'l')
    arrow(x + 14, 466, 'r')
    text(x + 28, 458, s, 'hand15', GREEN)
    for i in range(3):
        cx = x + 50 + w + i * 18
        d.ellipse(P([(cx - 5, 461), (cx + 5, 471)]), fill=(255, 80, 80) if i == page else None,
                  outline=(255, 80, 80), width=S)


def rgb565(picture):
    raw = picture.tobytes()
    return [(r >> 3) << 11 | (g >> 2) << 5 | b >> 3 for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])]


def write(name, data):
    with open(os.path.join(OUT, name), 'wb') as f:
        f.write(data)


def unrle(data):
    palette = struct.unpack_from('<256H', data)
    out = []
    for n, c in zip(data[512::2], data[513::2]):
        out += [palette[c]] * n
    return out


def save_page(name, picture):
    small = picture.quantize(256, dither=Image.Dither.NONE)
    colours = (small.getpalette() + [0] * 768)[:768]
    palette = [(r >> 3) << 11 | (g >> 2) << 5 | b >> 3 for r, g, b in zip(colours[0::3], colours[1::3], colours[2::3])]
    pixels = small.tobytes()
    data = bytearray(struct.pack('<256H', *palette))
    i = 0
    while i < len(pixels):
        n = 1
        while n < 255 and i + n < len(pixels) and pixels[i + n] == pixels[i]:
            n += 1
        data += bytes((n, pixels[i]))
        i += n
    assert unrle(data) == [palette[c] for c in pixels]
    write(name + '.RLE', data)
    picture.save(os.path.join(OUT, name + '.png'))
    print(name, len(data) // 1024, 'KB')


os.makedirs(OUT, exist_ok=True)
PAGES = (('CONTROLS', 'Controles', page_driving), ('CONTROLS2', 'Combate y compras', page_y),
         ('CONTROLS3', 'Vista y más', page_start))
for page, (name, title, draw) in enumerate(PAGES):
    screen = Image.new('RGBA', (640, 480), (0, 0, 0, 255))
    lines = Image.new('RGBA', (640 * S, 480 * S))
    d = ImageDraw.Draw(lines)
    text(320, 8, title, 'serp30', SERP_RED, 'm')
    d.line(P([(200, 48), (440, 48)]), fill=(120, 0, 10), width=3 * S)
    draw(screen)
    footer(page)
    screen.alpha_composite(lines.resize((640, 480), Image.LANCZOS))
    save_page(name, draw_texts(screen))
# white text on black: its brightness is the alpha the game blends with
for name, line in (('PROMPT', 'Presiona A para continuar'), ('VMUSAVE', 'Guardando... no retires la VMU'),
                   ('VMUNONE', 'Sin VMU - no se pudo guardar'), ('VMUFULL', 'VMU llena - no se pudo guardar'),
                   ('VMUERR', 'Error al guardar en la VMU')):
    assert width(line, 'serp15') <= 420, line
    text(220, 6, line, 'serp15', ((255, 255, 255), (255, 255, 255)), 'm')
    write(name + '.A8', draw_texts(Image.new('RGBA', (440, 30), (0, 0, 0, 255))).convert('L').tobytes())
load = Image.open(os.path.join(GAME, 'DATA', '64x48x8', 'PIXELMAP', 'tiffrgb', 'loadscrn.TIF')).convert('RGB')
assert load.size == (640, 480), load.size
write('LOADSCRN.565', struct.pack('<%dH' % (640 * 480), *rgb565(load)))
