"""The runner of the loading bar: pedestrians of the game, running in panic to the
right and, while the bar stands still, out of breath, dancing, begging or angry,
all seen from three quarters; some also on fire.

    python peds.py <game folder> <output folder>

Writes RUNNERS.BIN for dc_loading.c: six uint16 (plain pedestrians, burning
ones, animations, frames, width, height), then the frames as raw RGB565 with
0xF81F transparent: each plain pedestrian's animations one after another, then the
burning ones, which only run. RUNNERS.png shows them. Needs Pillow.
"""
import math
import os
import random
import re
import struct
import sys

from PIL import Image

WIDTH, HEIGHT, FRAMES, KEY = 40, 48, 8, 0xF81F
SS = 4  # supersampling
PACKS = ('admiral', 'Arab1', 'Attend1', 'Bandsman', 'Bismanbm', 'Blokebl', 'Can2', 'Chef2', 'Arab2', 'CitySwat')
BURNING = 3  # this many of them also come on fire
# (file, frames sampled, turned towards the viewer); the order is dc_loading.c's
# The first is the run; the spans are stretches that loop without a jump.
ANIMATIONS = (('panicking_peds', None, math.pi / 4),  # (side on, one arm would hide the other)
              # one breath, bent over: before and after it the pedestrian stands
              ('out_of_breathe', (22, 44), math.pi / 4),
              ('silly_dance', (7, 36), math.pi / 4),
              ('on_knees_mercy', (40, 60), math.pi / 4),  # already down on them
              ('pissed_person', (10, 50), math.pi / 4))


def twt(path):
    b = open(path, 'rb').read()
    n = struct.unpack_from('<I', b, 4)[0]
    off, out = 8 + n * 56, {}
    for i in range(n):
        size, name = struct.unpack_from('<I52s', b, 8 + i * 56)
        out[name.split(b'\0')[0].decode('latin-1').upper()] = b[off:off + size]
        off += (size + 3) & ~3
    return out


def chunks(data):
    pos = 0
    while pos + 8 <= len(data):
        kind, size = struct.unpack_from('>II', data, pos)
        fixed = {0x3c: 65, 0x3d: 13}.get(kind)
        if fixed:  # materials and pixelmaps: the length stored is not theirs
            size = data.index(b'\0', pos + 8 + fixed) + 1 - pos - 8
        yield kind, data[pos + 8:pos + 8 + size]
        pos += 8 + size


def cstring(data, pos=0):
    return data[pos:data.index(b'\0', pos)].decode('latin-1').upper()


def models(data, out):
    """BRender model file: {name: (vertices, uvs, faces, material names, face materials)}."""
    m = None
    for kind, d in chunks(data):
        if kind == 0x36:
            m = out[cstring(d, 2)] = {'v': [], 'uv': [], 'f': [], 'names': [], 'fm': []}
        elif kind == 0x17:
            m['v'] = [struct.unpack_from('>3f', d, 4 + 12 * i) for i in range(struct.unpack_from('>I', d)[0])]
        elif kind == 0x18:
            m['uv'] = [struct.unpack_from('>2f', d, 4 + 8 * i) for i in range(struct.unpack_from('>I', d)[0])]
        elif kind == 0x16:
            pos = 4
            for _ in range(struct.unpack_from('>I', d)[0]):
                m['names'].append(cstring(d, pos))
                pos = d.index(b'\0', pos) + 1
        elif kind == 0x35:
            n = struct.unpack_from('>I', d)[0]
            size = (len(d) - 4) // n
            m['f'] = [struct.unpack_from('>3H', d, 4 + size * i) for i in range(n)]
        elif kind == 0x1a:
            n = struct.unpack_from('>I', d)[0]
            m['fm'] = list(struct.unpack_from('>%dH' % n, d, 8))


def materials(data, out):
    """BRender material file: {material name: colour map name}."""
    name = None
    for kind, d in chunks(data):
        if kind == 0x3c:
            name = cstring(d, 65)
        elif kind == 0x1c and name:
            out[name] = cstring(d)


def pixelmaps(data, out):
    """{name: RGBA image} of a PIXIES.P16; black is the game's transparent colour."""
    header = None
    for kind, d in chunks(data):
        if kind == 0x3d:
            fmt, row_bytes, w, h = struct.unpack_from('>BHHH', d)
            label = cstring(d, 13)
            header = (fmt, row_bytes, w, h, label)
        elif kind == 0x21 and header:
            fmt, row_bytes, w, h, label = header
            pixels = d[len(d) - h * row_bytes:]
            im = Image.new('RGBA', (w, h))
            for y in range(h):
                for x in range(w):
                    v = struct.unpack_from('>H', pixels, y * row_bytes + x * 2)[0]
                    if fmt == 18:  # ARGB4444
                        c = ((v >> 8 & 15) * 17, (v >> 4 & 15) * 17, (v & 15) * 17, (v >> 12) * 17)
                    else:  # RGB565
                        c = ((v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31, 255 if v else 0)
                    im.putpixel((x, y), c)
            out[label] = im
            header = None


def flip(m):
    """Flip3DStoBRaxes of pedestrn.c, on four rows of three."""
    m = [list(r) for r in m]
    m[1], m[2] = m[2], [-v for v in m[1]]
    for r in m:
        r[1], r[2] = r[2], -r[1]
    return m


def normalise(v):
    n = math.sqrt(sum(c * c for c in v)) or 1.0
    return [c / n for c in v]


def cross(a, b):
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]


def orthonormal(m):
    """The rotation of BrMatrix34LPNormalise."""
    x = normalise(m[0])
    z = normalise(cross(x, m[1]))
    return [x, cross(z, x), z, m[3]]


def animation(path):
    """[{bone name: matrix} for each frame] of a .SKL file."""
    b = open(path, 'rb').read()
    bones, count = struct.unpack_from('<2I', b)
    pos, names = 8, []
    for _ in range(bones):
        names.append(b[pos:pos + 33].split(b'\0')[0].decode('latin-1'))
        pos += 33
        pos += 4 + 4 * struct.unpack_from('<I', b, pos)[0]
    frames = []
    for _ in range(count):
        frame = {}
        for name in names:
            v = struct.unpack_from('<12f', b, pos)
            pos += 48
            frame[name] = orthonormal(flip([v[0:3], v[3:6], v[6:9], v[9:12]]))
        frames.append(frame)
    return frames


def parts(text):
    """[(bone name, model names, joint offset)] of a personality file, root first."""
    lines = [l.strip() for l in text.split('START OF BONES')[1].split('END OF BONES')[0].splitlines()]
    lines = [l.split('//')[0].strip() for l in lines]
    lines = [l for l in lines if l]
    out, i = [], 0
    while i < len(lines):
        bone, files = lines[i], lines[i + 1].upper().split(',')
        i += 2
        offset = (0.0, 0.0, 0.0)
        if out:  # the root has none
            offset = tuple(float(v) for v in lines[i].split(','))
            i += 2
        out.append((bone, files, offset))
    return out


def times(v, m):
    return [v[0] * m[0][i] + v[1] * m[1][i] + v[2] * m[2][i] for i in range(3)]


def pose(pack, frame, parents, remaps):
    """Triangles (three (point, uv), colour map) of a pedestrian in one frame.
    The models stand in the rest pose; each bone's own axes are those of the
    form's "general remap", and the animation turns them."""
    parts_, mods, mats, maps = pack
    positions, rotations, out = {}, {}, []

    def local(v, bone):
        return [sign * v[axis] for sign, axis in remaps[bone]]

    for bone, files, offset in parts_:
        rot = frame[bone]
        parent = parents.get(bone)
        if parent is None:
            position = [0.0, 0.0, 0.0]
        else:
            a, c = times(local(offset, parent), rotations[parent]), times(local(offset, bone), rot)
            position = [positions[parent][i] + a[i] - c[i] for i in range(3)]
        positions[bone], rotations[bone] = position, rot
        model = mods.get(files[0])
        if model is None:  # the root's entry names an actor file
            model = mods.get(files[0].replace('.ACT', '.DAT'))
        if model is None:
            raise KeyError(files[0])
        verts = [[p + q for p, q in zip(times(local(v, bone), rot), position)] for v in model['v']]
        for k, face in enumerate(model['f']):
            index = model['fm'][k] - 1 if model['fm'] else 0
            texture = maps.get(mats.get(model['names'][index] if model['names'] else '', ''))
            uv = model['uv'] or [(0.0, 0.0)] * len(verts)
            out.append(([(verts[j], uv[j]) for j in face], texture))
    return out


def turned(v, angle):
    """v turned about the vertical."""
    c, s = math.cos(angle), math.sin(angle)
    return [v[0] * c + v[2] * s, v[1], -v[0] * s + v[2] * c]


def render(triangles, forward, scale):
    """Seen with `forward` pointing right, standing on the bottom edge."""
    side = cross(forward, [0.0, 1.0, 0.0])
    w, h = WIDTH * SS, HEIGHT * SS
    dot = lambda a, b: sum(x * y for x, y in zip(a, b))
    low = min(p[1] for t, _ in triangles for p, _ in t)
    across = [dot(p, forward) for t, _ in triangles for p, _ in t]
    middle = (min(across) + max(across)) / 2
    image = Image.new('RGBA', (w, h))
    px = image.load()
    depth = [-1e9] * (w * h)
    for tri, texture in triangles:
        s = [((dot(p, forward) - middle) * scale + w / 2, h - (p[1] - low) * scale, dot(p, side), uv) for p, uv in tri]
        area = (s[1][0] - s[0][0]) * (s[2][1] - s[0][1]) - (s[2][0] - s[0][0]) * (s[1][1] - s[0][1])
        if abs(area) < 1e-6:
            continue
        normal = normalise(cross([tri[1][0][i] - tri[0][0][i] for i in range(3)],
                                 [tri[2][0][i] - tri[0][0][i] for i in range(3)]))
        light = 0.75 + 0.25 * abs(dot(normal, side))
        for y in range(max(int(min(q[1] for q in s)), 0), min(int(max(q[1] for q in s)) + 1, h)):
            for x in range(max(int(min(q[0] for q in s)), 0), min(int(max(q[0] for q in s)) + 1, w)):
                cx, cy = x + 0.5, y + 0.5
                a = ((s[1][0] - cx) * (s[2][1] - cy) - (s[2][0] - cx) * (s[1][1] - cy)) / area
                b = ((s[2][0] - cx) * (s[0][1] - cy) - (s[0][0] - cx) * (s[2][1] - cy)) / area
                c = 1.0 - a - b
                if a < 0 or b < 0 or c < 0:
                    continue
                z = a * s[0][2] + b * s[1][2] + c * s[2][2]
                if z <= depth[y * w + x]:
                    continue
                colour = (150, 150, 150, 255)
                if texture is not None:
                    u = a * s[0][3][0] + b * s[1][3][0] + c * s[2][3][0]
                    v = a * s[0][3][1] + b * s[1][3][1] + c * s[2][3][1]
                    colour = texture.getpixel((int(math.floor(u * texture.width)) % texture.width,
                                               int(math.floor(v * texture.height)) % texture.height))
                    if colour[3] < 128:
                        continue
                depth[y * w + x] = z
                px[x, y] = tuple(min(int(k * light * 1.3 + 8), 255) for k in colour[:3]) + (255,)
    return image.resize((WIDTH, HEIGHT), Image.LANCZOS)


def flames(figure, frame, seed):
    """Tongues of fire rising from the upper body, a different set each frame."""
    rng = random.Random(seed * 100 + frame)
    box = figure.getbbox()
    fire = Image.new('RGBA', figure.size)
    px, solid = fire.load(), figure.load()
    spots = [(x, y) for x in range(figure.width) for y in range(box[1], box[1] + (box[3] - box[1]) * 2 // 3)
             if solid[x, y][3] > 128]
    for x, y in rng.sample(spots, min(16, len(spots))):
        length = rng.randint(5, 14)
        for i in range(length):
            t = i / length
            colour = (255, int(230 * (1 - t)) + 20, int(80 * (1 - t) ** 2), 255)
            cx = x - i // 2 + rng.randint(-1, 1)  # the wind of the run bends them back
            for dx in range(0, 2 if t < 0.5 else 1):
                if 0 <= cx + dx < figure.width and 0 <= y - i < figure.height:
                    px[cx + dx, y - i] = colour
    return Image.alpha_composite(figure, fire)


def rgb565(image):
    out = bytearray()
    for r, g, b, a in zip(*[iter(image.tobytes())] * 4):
        v = KEY if a < 128 else (r >> 3) << 11 | (g >> 2) << 5 | b >> 3
        if v == KEY and a >= 128:
            v ^= 1  # an opaque pixel must not be the key colour
        out += struct.pack('<H', v)
    return out


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    game, out = sys.argv[1:]
    folder = os.path.join(game, 'DATA', 'PEDS')
    moves = [animation(os.path.join(folder, 'MOVES', name + '.SKL')) for name, _, _ in ANIMATIONS]
    # gives the direction it faces and its size: raised arms do not shrink it
    run = animation(os.path.join(folder, 'MOVES', 'run_fast.SKL'))
    form = open(os.path.join(folder, 'FORMS', 'BIPED1.TXT'), encoding='latin-1').read()
    form = [l.split('//')[0].strip() for l in form.split('START OF BONES')[1].splitlines()]
    form = [l for l in form if l]
    # bone name -> parent name: after each name, mass, shape, flag and the parent's index
    names, parents, i = [], {}, 0
    while i < len(form) and form[i].startswith('Bip01'):
        name = form[i]
        names.append(name)
        i += 1
        while i < len(form) and form[i] != 'NEXT BONE' and not form[i].startswith('END'):
            i += 1
        i += 1
    blocks = open(os.path.join(folder, 'FORMS', 'BIPED1.TXT'), encoding='latin-1').read()
    blocks = blocks.split('START OF BONES')[1].split('NEXT BONE')
    remaps = {}
    for n, block in enumerate(blocks[:len(names)]):
        name = re.search(r'^(Bip01[ \w]*)', block, re.M).group(1).strip()
        if n:
            parents[name] = names[int(re.search(r'(\d+)\s*//\s*Index of parent', block).group(1))]
    # bone name -> the (sign, axis) of the rest pose that is each of the bone's own axes
    text = open(os.path.join(folder, 'REMAPS', 'MAN.TXT'), encoding='latin-1').read()
    for block in text.split('START OF BONES')[1].split('NEXT BONE')[:len(names)]:
        name = re.search(r'^(Bip01[ \w]*)', block, re.M).group(1).strip()
        axes = re.findall(r'^([+-])([XYZ])', block.split('General remap')[1], re.M)[:3]
        remaps[name] = [(1 if sign == '+' else -1, 'XYZ'.index(axis)) for sign, axis in axes]
    assert len(names) == 10 and len(parents) == 9 and sorted(remaps) == sorted(names), (names, parents, remaps)

    # the way it runs: where the root goes over the cycle, level with the ground
    root = names[0]
    move = [run[-1][root][3][i] - run[0][root][3][i] for i in range(3)]
    move[1] = 0.0
    forward = normalise(move) if any(abs(v) > 1e-3 for v in move) else [0.0, 0.0, -1.0]

    people = []
    for pack_name in PACKS:
        files = twt(os.path.join(folder, 'PEEPS', pack_name + '.TWT'))
        mods, mats, maps, text = {}, {}, {}, None
        for name, data in files.items():
            if name.endswith('.DAT'):
                models(data, mods)
            elif name.endswith('.MAT'):
                materials(data, mats)
            elif name == 'PIXIES.P16':
                pixelmaps(data, maps)
            elif name.endswith('.TXT'):
                text = data.decode('latin-1')
        pack = (parts(text), mods, mats, maps)
        views, scale = [], None
        for move, (_, span, turn) in zip([run] + moves, (('run_fast', None, 0.0),) + ANIMATIONS):
            first, end = span or (0, len(move))
            poses = [pose(pack, move[first + k * (end - first) // FRAMES], parents, remaps) for k in range(FRAMES)]
            view = turned(forward, turn)
            points = [[p for t, _ in tris for p, _ in t] for tris in poses]
            tall = max(max(p[1] for p in f) - min(p[1] for p in f) for f in points)
            dot = lambda p: sum(a * b for a, b in zip(p, view))
            wide = max(max(map(dot, f)) - min(map(dot, f)) for f in points)
            # one size for all of a pedestrian: the running one, which leaves empty
            # rows on top; raised arms may use those
            room = HEIGHT - 8 if scale is None else HEIGHT
            fits = min(room * SS / tall, (WIDTH - 2) * SS / wide)
            if scale is None:
                first_fit = fits
            scale = fits if scale is None else min(scale, fits)
            views.append((poses, view))
        people.append([[render(tris, view, scale) for tris in poses] for poses, view in views[1:]])
        print(pack_name, 'scale %.0f of %.0f' % (scale, first_fit))
    burning = [[flames(f, k, n) for k, f in enumerate(people[n][0])] for n in range(BURNING)]

    os.makedirs(out, exist_ok=True)
    everyone = [frames for person in people for frames in person] + burning
    data = bytearray(struct.pack('<6H', len(people), len(burning), len(ANIMATIONS), FRAMES, WIDTH, HEIGHT))
    sheet = Image.new('RGBA', (WIDTH * FRAMES, HEIGHT * len(everyone)), (0, 0, 0, 255))
    for row, frames in enumerate(everyone):
        for col, frame in enumerate(frames):
            data += rgb565(frame)
            sheet.alpha_composite(frame, (col * WIDTH, row * HEIGHT))
    assert len(data) == 12 + len(everyone) * FRAMES * WIDTH * HEIGHT * 2
    with open(os.path.join(out, 'RUNNERS.BIN'), 'wb') as f:
        f.write(data)
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(os.path.join(out, 'RUNNERS.png'))


if __name__ == '__main__':
    main()
