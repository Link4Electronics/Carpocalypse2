"""Which columns of a track can be seen from each column (docs/dc-culling-lod-plan.md, phase B).

    python pvs.py <race pack> <pvs.exe> <work folder>

Reads the level's models and actors from the pack, casts rays (pvs.c) and prints how many columns
the table would leave out. Writes <work folder>/<level>.PVS: "PVS1", uint16 nx, nz, then for each
column a row of nx*nz bits (visible columns, with their neighbours added).
"""
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lod import COLUMN, KEEP, blended_materials, chunk_stream, faces_of  # noqa: E402
from peds import chunks, cstring  # noqa: E402


def pack(path):
    raw = open(path, 'rb').read()
    count = struct.unpack_from('<I', raw, 4)[0]
    out, off = [], 8 + count * 56
    for i in range(count):
        size, name = struct.unpack_from('<I52s', raw, 8 + i * 56)
        out.append((name, raw[off:off + size]))
        off += (size + 3) & ~3
    return out


IDENTITY = [1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0]


def actors(data):
    """The root actors of an actor file: {name, model, m (BRender 3x4, rows), children}."""
    stack = []
    for kind, d in chunks(data):
        if kind == 0x23:
            stack.append({'name': d[2:d.index(b'\0', 2)].decode('latin-1'), 'model': None, 'm': IDENTITY, 'children': []})
        elif kind == 0x24:
            stack[-1]['model'] = cstring(d)
        elif kind == 0x2b:
            stack[-1]['m'] = list(struct.unpack_from('>12f', d))
        elif kind == 0x30:
            stack[-1]['m'] = IDENTITY[:9] + list(struct.unpack_from('>3f', d))
        elif kind == 0x2a:
            child = stack.pop()
            stack[-1]['children'].append(child)
    return stack


def apply(m, p):
    return tuple(p[0] * m[k] + p[1] * m[3 + k] + p[2] * m[6 + k] + m[9 + k] for k in range(3))


def opaque_materials(entries):
    """Materials whose faces hide what is behind: with a colour map that has no key colour or alpha,
    not blended, and not one the game animates (by name)."""
    maps, solid = {}, set()
    for name, data in entries:
        key = name.split(b'\0')[0].upper()
        if key.endswith(b'.P16'):
            header = None
            for kind, d in chunks(data):
                if kind == 0x3d:
                    fmt, row_bytes, w, h = struct.unpack_from('>BHHH', d)
                    header = (fmt, row_bytes, w, h, cstring(d, 13))
                elif kind == 0x21 and header:
                    fmt, row_bytes, w, h, label = header
                    pixels = d[len(d) - h * row_bytes:]
                    if fmt != 18 and all(pixels[y * row_bytes + 2 * x:y * row_bytes + 2 * x + 2] != b'\0\0'
                                         for y in range(h) for x in range(w)):
                        solid.add(label)
                    header = None
    for name, data in entries:
        if name.split(b'\0')[0].upper().endswith(b'.MAT'):
            material = None
            for kind, d in chunks(data):
                if kind == 0x3c:
                    material = cstring(d, 65)
                elif kind == 0x1c and material:
                    maps[material] = cstring(d)
    blended = blended_materials(entries)
    return {m for m, pm in maps.items() if pm in solid and m not in blended and not KEEP.search(m)}


def level_of(entries):
    best = None
    for name, data in entries:
        key = name.split(b'\0')[0].decode('latin-1').upper()
        if key.endswith('.DAT') and not key.startswith('&') and not key.endswith('_SMSH.DAT') and not key.endswith('L.DAT'):
            n = sum(1 for m in chunk_stream(data) if COLUMN.match(m[0]))
            if n >= 4 and (best is None or n > best[2]):
                best = (key[:-4], data, n)
    return best


def triangles(entries):
    """(level name, nx, nz, origin x, z, size x, z, [(9 coordinates, column, occludes)])"""
    level = level_of(entries)
    if level is None:
        return None
    files = {n.split(b'\0')[0].decode('latin-1').upper(): d for n, d in entries}
    solid = opaque_materials(entries)
    models = {}
    for name, parts, _ in chunk_stream(level[1]):
        if 0x17 not in parts or 0x35 not in parts:
            continue
        n = struct.unpack_from('>I', parts[0x17])[0]
        verts = [struct.unpack_from('>3f', parts[0x17], 4 + 12 * i) for i in range(n)]
        names, pos = [], 4
        for _i in range(struct.unpack_from('>I', parts[0x16])[0] if 0x16 in parts else 0):
            end = parts[0x16].index(b'\0', pos)
            names.append(parts[0x16][pos:end].decode('latin-1').upper())
            pos = end + 1
        faces = faces_of(parts[0x35])
        fm = struct.unpack_from('>%dH' % len(faces), parts[0x1a], 8) if 0x1a in parts else [0] * len(faces)
        models[name.upper()] = (verts, faces, [0 < m <= len(names) and names[m - 1] in solid for m in fm])

    found = []  # (column name or None, world vertices, occludes)
    every = []  # every vertex: the game's grid covers the whole track

    def walk(actor, transforms, column):
        transforms = [actor['m']] + transforms
        if COLUMN.match(actor['name']):
            column = actor['name']
        accessory = actor['name'].startswith('&')
        if actor['model'] in models:
            verts, faces, occludes = models[actor['model']]
            world = []
            for v in verts:
                for m in transforms:
                    v = apply(m, v)
                world.append(v)
            every.extend(world)
            if column and not accessory:
                found.extend((column, [world[i] for i in f[:3]], o) for f, o in zip(faces, occludes))
        if not accessory:
            for child in actor['children']:
                walk(child, transforms, column)

    roots = actors(files[level[0] + '.ACT'])
    grid = []

    def find_grid(a):
        if a['name'].startswith('PP01'):
            grid.append(a['name'])
        for c in a['children']:
            find_grid(c)

    for r in roots:
        find_grid(r)
        walk(r, [], None)
    _, nx, nz, extra = grid[0].split()[:4]
    nx, nz, extra = int(nx), int(nz), float(extra)
    lo = [min(v[k] for v in every) for k in (0, 2)]
    hi = [max(v[k] for v in every) for k in (0, 2)]
    size = [(hi[k] - lo[k] + 2 * extra) / (nx, nz)[k] for k in range(2)]
    tris = []
    for column, v, o in found:
        x, z = map(int, column.split())
        tris.append(([c for p in v for c in p], z * nx + x, int(o)))
    return level[0], nx, nz, lo[0] - extra, lo[1] - extra, size[0], size[1], tris


def main(path, exe, work):
    # the textures most tracks share are in a pack of their own (newcity1: NEWC.TWT)
    entries = pack(path)
    shared = os.path.join(os.path.dirname(path), os.path.basename(path)[:4].upper() + '.TWT')
    if os.path.isfile(shared) and not os.path.samefile(shared, path):
        entries += pack(shared)
    res = triangles(entries)
    if res is None:
        print('no level model in', os.path.basename(path))
        return
    level, nx, nz, ox, oz, sx, sz, tris = res
    assert all(0 <= t[1] < nx * nz for t in tris), 'column outside the grid'
    src, dst = os.path.join(work, level + '.tri'), os.path.join(work, level + '.vis')
    with open(src, 'wb') as f:
        f.write(struct.pack('<3i4f', nx, nz, len(tris), ox, oz, sx, sz))
        f.write(b''.join(struct.pack('<9f2i', *v, c, o) for v, c, o in tris))
    subprocess.run([exe, src, dst], check=True)
    raw = open(dst, 'rb').read()
    n = nx * nz
    used = sorted({t[1] for t in tris})
    seen = {s: {t for t in used if raw[s * n + t] & 1} for s in range(n)}
    wide = {}
    for s in range(n):
        wide[s] = {t for t in used if any(
            z * nx + x in seen[s]
            for z in range(max(t // nx - 1, 0), min(t // nx + 2, nz))
            for x in range(max(t % nx - 1, 0), min(t % nx + 2, nx)))}
        assert all(t in wide[s] for t in used if abs(s % nx - t % nx) <= 1 and abs(s // nx - t // nx) <= 1)
    missed = sum(1 for s in used for t in used if raw[s * n + t] & 2 and t not in wide[s])
    check = sum(1 for s in used for t in used if raw[s * n + t] & 2)
    visible = sum(len(wide[s]) for s in used) / len(used)
    far = [(s, t) for s in used for t in used if max(abs(s % nx - t % nx), abs(s // nx - t // nx)) > 2]
    far_hidden = sum(1 for s, t in far if t not in wide[s])
    print(f'{level}: {len(used)} columns, {len(tris)} faces, {sum(t[2] for t in tris)} occluders')
    print(f'  visible per column: {sum(len(seen[s]) for s in used) / len(used):.1f} sampled, {visible:.1f} with neighbours')
    print(f'  far columns (more than 2 away) left out: {100.0 * far_hidden / max(len(far), 1):.1f} %')
    print(f'  independent rays: {missed} of {check} visible pairs not in the table')
    bits = bytearray((n + 7) // 8 * n)
    for s in range(n):
        for t in range(n):
            # an empty cell (no column to stand on) sees everything
            if t in wide[s] or s not in used:
                bits[s * ((n + 7) // 8) + t // 8] |= 1 << (t % 8)
    out = os.path.join(work, level + '.PVS')
    with open(out, 'wb') as f:
        f.write(b'PVS1' + struct.pack('<2H', nx, nz) + bits)
    print(f'  {out}: {8 + len(bits)} bytes')


if __name__ == '__main__':
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
