"""Far models of the track (docs/dc-culling-lod-plan.md, phases 2 and 3).

Report on the models of a level: faces, vertices and material groups of each column and
accessory, how many faces are tiny. Reads the game from a local install; writes nothing.

    python lod.py <game folder> [newcity1]

Generating the far models into a copy of a race pack:

    python lod.py --gen <race pack in> <race pack out>

The pack gets one more file, <LEVEL>L.DAT, with the model "L<name>" of a column "<name>",
without the faces of under the far one of MIN_AREAS (square metres) other than the ground (the vertices do not move, so
neighbours do not open cracks; materials that are animated or blended stay whole). The game loads
it with the rest of the pack and draws it beyond the retail distance (brucetrk.c, which also takes
"M<name>" beyond twice that distance when there is one). Tried and gaining little, because the columns are made of loose polygons: edge
collapse (meshoptimizer), and removing only whole small pieces (14 to 18 % of the faces).
"""
import json
import math
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from peds import chunks, models, twt  # noqa: E402

COLUMN = re.compile(r'^-?\d+ -?\d+$')
KEEP = re.compile(r'wat|^!|lava|slime|fire|glass', re.I)  # materials the game animates or blends: left as they are
# m2: smaller faces are not in the "L" and "M" models
MIN_AREAS = tuple(float(a) for a in os.environ.get('C2_LOD_AREA', '4,12').split(','))
GROUND = True  # keep the faces that look up (road, terrain) whatever their size
CFG_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lod_cfg')


def config(pack):
    """(areas of L and M, keep the ground) of a race pack: lod_cfg/<NAME>.json from lodtool.py, else the defaults."""
    name = os.path.splitext(os.path.basename(pack))[0].upper()
    try:
        cfg = json.load(open(os.path.join(CFG_DIR, name + '.json')))
    except OSError:
        return MIN_AREAS, GROUND
    return (tuple(float(a) for a in cfg['areas']) if 'C2_LOD_AREA' not in os.environ else MIN_AREAS), bool(cfg.get('ground', True))


def area(v, f):
    a, b, c = (v[i] for i in f)
    u = [b[k] - a[k] for k in range(3)]
    w = [c[k] - a[k] for k in range(3)]
    n = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
    return 0.5 * math.sqrt(sum(x * x for x in n))


def report(game, level):
    files = twt(os.path.join(game, 'DATA', 'RACES', level + '.TWT'))
    out = {}
    models(files[level.upper() + '.DAT'], out)
    rows = []
    for name, m in out.items():
        v, f = m['v'], m['f']
        areas = [area(v, face) for face in f]
        groups = len(set(m['fm'])) if m['fm'] else 1
        lo = [min(p[k] for p in v) for k in range(3)] if v else [0] * 3
        hi = [max(p[k] for p in v) for k in range(3)] if v else [0] * 3
        rows.append((name, len(f), len(v), groups, sum(1 for a in areas if a < 0.05),
                     max(hi[0] - lo[0], hi[2] - lo[2]), sum(areas)))
    for kind, sel in (('columns', True), ('accessories', False)):
        part = [r for r in rows if bool(COLUMN.match(r[0])) == sel]
        if not part:
            continue
        faces = sum(r[1] for r in part)
        print(f'{kind}: {len(part)} models, {faces} faces, {sum(r[2] for r in part)} vertices, '
              f'{sum(r[3] for r in part)} material groups, {sum(r[4] for r in part)} faces under 0.05 m2')
        for r in sorted(part, key=lambda r: -r[1])[:8]:
            print('   %-24s faces %4d verts %4d groups %2d tiny %4d extent %6.1f' % r[:6])
    print('all:', len(rows), 'models', sum(r[1] for r in rows), 'faces')


def is_ground(v, f):
    """The face looks up, within 45 degrees of level: road, pavement, terrain (and roofs)."""
    a, b, c = (v[i] for i in f)
    u = [b[k] - a[k] for k in range(3)]
    w = [c[k] - a[k] for k in range(3)]
    n = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
    return n[1] > 0.7 * math.sqrt(sum(x * x for x in n))


def chunk_stream(data):
    """[(model name, {chunk kind: payload}, flags)] of a model file, in file order."""
    out, cur = [], None
    for kind, d in chunks(data):
        if kind == 0x36:
            cur = {}
            out.append((d[2:d.index(b'\0', 2)].decode('latin-1'), cur, d[:2]))
        elif cur is not None and kind != 0:
            cur[kind] = d
    return out


def faces_of(payload):
    """(v0, v1, v2, smoothing, flags) of each face."""
    n = struct.unpack_from('>I', payload)[0]
    return [struct.unpack_from('>3HHB', payload, 4 + 9 * i) for i in range(n)]


def patch_areas(verts, faces, fm):
    """Per face, the area of its patch: the faces of one material on one plane that touch each other (a facade
    made of many small quads is one big patch, so it stays; a window or a sign on its own is a small one)."""
    parent = list(range(len(faces)))

    def find(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    first, areas = {}, []
    for i, f in enumerate(faces):
        a, b, c = (verts[v] for v in f[:3])
        u = [b[k] - a[k] for k in range(3)]
        w = [c[k] - a[k] for k in range(3)]
        n = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
        length = math.sqrt(sum(x * x for x in n))
        areas.append(length / 2)
        if length == 0:
            continue
        n = [x / length for x in n]
        if next(x for x in n if abs(x) > 1e-6) < 0:  # a plane has two sides: one key for both
            n = [-x for x in n]
        plane = (fm[i], *(round(x * 20) for x in n), round(sum(n[k] * a[k] for k in range(3)) / 0.25))
        for v in f[:3]:
            j = first.setdefault((plane, tuple(round(x, 3) for x in verts[v])), i)
            parent[find(i)] = find(j)
    total = {}
    for i, a in enumerate(areas):
        total[find(i)] = total.get(find(i), 0) + a
    return [total[find(i)] for i in range(len(faces))]


def simplify_model(parts, min_area, blended=()):
    """(chunks of the far model, faces before, faces after), or None when nothing is gained.
    The faces under min_area go (windows, signs, kerbs: seen from far in the fog they only cost
    time), except the ground, which would show holes; the vertices stay where they are, so no neighbour opens a crack."""
    count = struct.unpack_from('>I', parts[0x17])[0]
    verts = [struct.unpack_from('>3f', parts[0x17], 4 + 12 * i) for i in range(count)]
    uvs = [struct.unpack_from('>2f', parts[0x18], 4 + 8 * i) for i in range(count)] if 0x18 in parts else None
    names, pos = [], 4
    for _ in range(struct.unpack_from('>I', parts[0x16])[0] if 0x16 in parts else 0):
        end = parts[0x16].index(b'\0', pos)
        names.append(parts[0x16][pos:end].decode('latin-1'))
        pos = end + 1
    faces = faces_of(parts[0x35])
    fm = list(struct.unpack_from('>%dH' % len(faces), parts[0x1a], 8)) if 0x1a in parts else [0] * len(faces)
    patch = patch_areas(verts, faces, fm)
    kept = []  # (v0, v1, v2, smoothing, flags, material)
    for i, (f, m) in enumerate(zip(faces, fm)):
        name = names[m - 1] if 0 < m <= len(names) else ''
        if KEEP.search(name) or name.upper() in blended or (GROUND and is_ground(verts, f[:3])) or patch[i] >= min_area:
            kept.append((*f, m))
    if not kept or len(kept) > 0.9 * len(faces):  # a model with no faces crashes BRender's PrepareGroups on the console
        return None
    used = sorted({v for f in kept for v in f[:3]})
    remap = {v: i for i, v in enumerate(used)}
    new = dict(parts)
    new[0x17] = struct.pack('>I', len(used)) + b''.join(struct.pack('>3f', *verts[v]) for v in used)
    if uvs:
        new[0x18] = struct.pack('>I', len(used)) + b''.join(struct.pack('>2f', *uvs[v]) for v in used)
    new[0x35] = struct.pack('>I', len(kept)) + b''.join(
        struct.pack('>3HHB', remap[f[0]], remap[f[1]], remap[f[2]], f[3], f[4]) for f in kept)
    if 0x1a in parts:
        new[0x1a] = struct.pack('>II', len(kept), 2) + b''.join(struct.pack('>H', f[5]) for f in kept)
    return new, len(faces), len(kept)


def check(old, new):
    """Every face of the far model is a face of the original (same vertices), none is degenerate
    and every index is valid."""
    def tris(parts):
        count = struct.unpack_from('>I', parts[0x17])[0]
        verts = [struct.unpack_from('>3f', parts[0x17], 4 + 12 * i) for i in range(count)]
        return count, {tuple(sorted(verts[v] for v in f[:3])) for f in faces_of(parts[0x35])}

    count, after = tris(new)
    assert after <= tris(old)[1], 'a far face is not in the original'
    for f in faces_of(new[0x35]):
        assert len(set(f[:3])) == 3 and max(f[:3]) < count


def blended_materials(entries):
    """Names of the materials of the pack that are not opaque (alpha < 255)."""
    out = set()
    for name, data in entries:
        if name.split(b'\0')[0].upper().endswith(b'.MAT'):
            for kind, d in chunks(data):
                if kind == 0x3c and d[0] < 255:  # the colour's alpha byte
                    out.add(d[65:d.index(b'\0', 65)].decode('latin-1').upper())
    return out


def write_model(name, flags, parts):
    def chunk(kind, payload):
        return struct.pack('>II', kind, len(payload)) + payload
    body = chunk(0x36, flags + name.encode('latin-1') + b'\0')
    for kind in (0x17, 0x18, 0x35, 0x16, 0x1a, 0x15):
        if kind in parts:
            body += chunk(kind, parts[kind])
    return body + chunk(0, b'')


def gen(src, dst):
    global GROUND
    areas, GROUND = config(src)
    raw = open(src, 'rb').read()
    head, count = raw[:4], struct.unpack_from('<I', raw, 4)[0]
    entries, off = [], 8 + count * 56
    for i in range(count):
        size, name = struct.unpack_from('<I52s', raw, 8 + i * 56)
        entries.append((name, raw[off:off + size]))
        off += (size + 3) & ~3
    level = None
    for name, data in entries:
        key = name.split(b'\0')[0].decode('latin-1').upper()
        if key.endswith('.DAT') and not key.startswith('&') and not key.endswith('_SMSH.DAT') and not key.endswith('L.DAT'):
            cols = [m for m in chunk_stream(data) if COLUMN.match(m[0])]
            if len(cols) >= 4 and (level is None or len(cols) > level[2]):
                level = (key, data, len(cols))
    if level is None:
        print('no level model in', os.path.basename(src))
        return False
    body = struct.pack('>II', 0x12, 8) + struct.pack('>II', 0xface, 2)  # file header of a model file
    blended = blended_materials(entries)
    # ponytail: one level on the disc, at the far area. The second one cost 1.3 MB of RAM on
    # newcity1 and the race ran out of memory; write both again if that much is ever freed.
    areas = areas[-1:]
    total = [[0, 0, 0]]
    for name, parts, flags in chunk_stream(level[1]):
        if not COLUMN.match(name) or 0x35 not in parts or 0x17 not in parts:
            continue
        last = None  # faces of the previous level: a farther one never has more
        for i, (prefix, min_area) in enumerate(zip('L', areas)):
            res = simplify_model(parts, min_area, blended)
            if res is None:
                continue
            new, before, after = res
            check(parts, new)
            assert last is None or after <= last, 'a farther level has more faces'
            last = after
            body += write_model(prefix + name, flags, new)
            total[i] = [total[i][0] + 1, total[i][1] + before, total[i][2] + after]
    for (n, before, after), min_area in zip(total, areas):
        print(f'{os.path.basename(src)}: {n} models without faces under {min_area:g} m2, faces {before} -> {after}')
    if not any(t[0] for t in total):
        return False
    far = (level[0][:-4] + 'L.DAT').encode('latin-1').ljust(52, b'\0')
    entries = [e for e in entries if e[0] != far] + [(far, body)]  # a pack made before is not added to twice
    table = b''.join(struct.pack('<I52s', len(d), n) for n, d in entries)
    data = b''.join(d + b'\0' * (-len(d) & 3) for _, d in entries)
    open(dst, 'wb').write(head + struct.pack('<I', len(entries)) + table + data)
    return True


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == '--gen':
        gen(sys.argv[2], sys.argv[3])
    elif len(sys.argv) >= 2:
        report(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else 'newcity1')
    else:
        sys.exit(__doc__)
