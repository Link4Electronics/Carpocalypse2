"""Viewer of the far track models of lod.py: a self-contained HTML page with the original, "L" and "M"
side by side under one camera.

    python lodview.py <race pack .TWT> [out.html]

It simplifies with lod.py itself (same C2_LOD_AREA), so the pack can be the retail one.
Colours are one per material, not textures: it shows holes and what is lost, not texture seams.
"""
import base64
import colorsys
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lod  # noqa: E402


def mesh(parts):
    """[(three vertices, material name)] of a model."""
    verts = [struct.unpack_from('>3f', parts[0x17], 4 + 12 * i) for i in range(struct.unpack_from('>I', parts[0x17])[0])]
    names = parts[0x16][4:].split(b'\0') if 0x16 in parts else []
    faces = lod.faces_of(parts[0x35])
    fm = struct.unpack_from('>%dH' % len(faces), parts[0x1a], 8) if 0x1a in parts else [0] * len(faces)
    return [(tuple(verts[v] for v in f[:3]), names[m - 1] if 0 < m <= len(names) else b'') for f, m in zip(faces, fm)]


def main(src, dst):
    files = lod.twt(src)
    levels = []
    for key, data in files.items():
        if key.endswith('.DAT') and not key.startswith('&') and not key.endswith(('_SMSH.DAT', 'L.DAT')):
            cols = [m for m in lod.chunk_stream(data) if lod.COLUMN.match(m[0]) and 0x35 in m[1] and 0x17 in m[1]]
            if len(cols) >= 4:
                levels.append(cols)
    if not levels:
        sys.exit('no level model in ' + src)
    blended = lod.blended_materials([(k.encode('latin-1'), d) for k, d in files.items()])

    # per triangle: 9 floats of position, 3 bytes of colour, 1 byte with bit 0/1 = removed in L/M
    positions, attributes = bytearray(), bytearray()
    total = [0, 0, 0]
    for _, parts, _ in max(levels, key=len):
        far = []
        for min_area in lod.MIN_AREAS[:2]:
            res = lod.simplify_model(parts, min_area, blended)
            far.append(None if res is None else {tuple(sorted(t)) for t, _ in mesh(res[0])})
        for tri, material in mesh(parts):
            h = zlib.crc32(material)
            rgb = colorsys.hsv_to_rgb(h % 360 / 360, 0.15 + (h >> 9) % 40 / 100, 0.55 + (h >> 17) % 45 / 100)
            removed = sum(1 << i for i, s in enumerate(far) if s is not None and tuple(sorted(tri)) not in s)
            positions += struct.pack('<9f', *(c for v in tri for c in v))
            attributes += bytes([int(c * 255) for c in rgb] + [removed])
            total = [total[0] + 1, total[1] + (not removed & 1), total[2] + (not removed & 2)]
    page = PAGE
    for key, value in (('@NAME@', os.path.basename(src)), ('@L@', '%g' % lod.MIN_AREAS[0]),
                       ('@M@', '%g' % lod.MIN_AREAS[1]), ('@COUNTS@', str(total)),
                       ('@POS@', base64.b64encode(positions).decode()), ('@ATT@', base64.b64encode(attributes).decode())):
        page = page.replace(key, value)
    open(dst, 'w', encoding='utf-8').write(page)
    print('%s: faces original %d, L %d, M %d -> %s' % (os.path.basename(src), *total, dst))


PAGE = """<!doctype html>
<meta charset="utf-8"><title>LOD @NAME@</title>
<style>
body{margin:0;background:#223;color:#fff;font:13px sans-serif;overflow:hidden}
canvas{display:block;width:100vw;height:100vh}
div{position:fixed;top:0;pointer-events:none;text-shadow:0 0 3px #000;padding:6px}
</style>
<canvas></canvas><div id="a"></div><div id="b"></div><div id="c"></div>
<div style="top:auto;bottom:0">@NAME@ — arrastrar: girar · botón derecho o WASD: mover · rueda: acercar ·
R: caras quitadas en rojo · F: alambre · 1/2/3: una sola vista · 0: las tres</div>
<script>
const bytes = s => Uint8Array.from(atob(s), c => c.charCodeAt(0));
const pos = new Float32Array(bytes("@POS@").buffer), att = bytes("@ATT@"), counts = @COUNTS@;
const canvas = document.querySelector('canvas'), gl = canvas.getContext('webgl');
const names = ['Original', 'L (sin caras < @L@ m²)', 'M (sin caras < @M@ m²)'];
const labels = ['a', 'b', 'c'].map(i => document.getElementById(i));
let red = false, wire = false, only = 0;

function program(vs, fs) {
  const p = gl.createProgram();
  for (const [type, src] of [[gl.VERTEX_SHADER, vs], [gl.FRAGMENT_SHADER, fs]]) {
    const s = gl.createShader(type);
    gl.shaderSource(s, src); gl.compileShader(s); gl.attachShader(p, s);
  }
  gl.linkProgram(p); gl.useProgram(p);
  return p;
}
const p = program(
  'attribute vec3 p,c;uniform mat4 m;varying vec3 v;void main(){gl_Position=m*vec4(p,1.);v=c;}',
  'precision mediump float;varying vec3 v;void main(){gl_FragColor=vec4(v,1.);}');
const aP = gl.getAttribLocation(p, 'p'), aC = gl.getAttribLocation(p, 'c'), uM = gl.getUniformLocation(p, 'm');

// buffers of each level, with and without the removed faces in red
const tris = pos.length / 9;
function build(level, showRed) {
  const v = [], c = [], lines = [], lc = [];
  for (let i = 0; i < tris; i++) {
    const gone = level > 0 && (att[4 * i + 3] >> (level - 1) & 1);
    if (gone && !showRed) continue;
    const t = pos.subarray(9 * i, 9 * i + 9);
    const ax = t[3]-t[0], ay = t[4]-t[1], az = t[5]-t[2], bx = t[6]-t[0], by = t[7]-t[1], bz = t[8]-t[2];
    const nx = ay*bz-az*by, ny = az*bx-ax*bz, nz = ax*by-ay*bx;
    const light = 0.45 + 0.55 * Math.abs(0.4*nx + 0.8*ny + 0.45*nz) / (Math.hypot(nx, ny, nz) || 1);
    const col = gone ? [1, 0, 0] : [0, 1, 2].map(k => att[4 * i + k] / 255 * light);
    for (const k of [0, 1, 2]) { v.push(t[3*k], t[3*k+1], t[3*k+2]); c.push(...col); }
    for (const k of [0, 1, 1, 2, 2, 0]) { lines.push(t[3*k], t[3*k+1], t[3*k+2]); lc.push(...col); }
  }
  const buf = a => { const b = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, b);
                     gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(a), gl.STATIC_DRAW); return b; };
  return {v: buf(v), c: buf(c), n: v.length / 3, lv: buf(lines), lc: buf(lc), ln: lines.length / 3};
}
const meshes = [0, 1, 2].map(l => [build(l, false), build(l, true)]);

const lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9];
pos.forEach((x, i) => { lo[i % 3] = Math.min(lo[i % 3], x); hi[i % 3] = Math.max(hi[i % 3], x); });
const target = [0, 1, 2].map(k => (lo[k] + hi[k]) / 2);
const size = Math.hypot(hi[0] - lo[0], hi[2] - lo[2]);
let yaw = 0.6, pitch = 0.8, dist = size * 1.2;

function matrix(aspect) {
  const cy = Math.cos(yaw), sy = Math.sin(yaw), cp = Math.cos(pitch), sp = Math.sin(pitch);
  const x = [cy, 0, -sy], y = [-sy*sp, cp, -cy*sp], z = [sy*cp, sp, cy*cp];
  const eye = target.map((t, k) => t + z[k] * dist);
  const dot = (a, b) => a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
  const f = 1.8, near = Math.max(dist / 200, 0.05), far = dist + size * 2;
  const a = (far + near) / (near - far), b = 2 * far * near / (near - far);
  const m = [];
  for (let k = 0; k < 3; k++) m.push(f / aspect * x[k], f * y[k], a * z[k], -z[k]);
  m.push(-f / aspect * dot(x, eye), -f * dot(y, eye), b - a * dot(z, eye), dot(z, eye));
  return m;
}

function draw() {
  const w = canvas.width = innerWidth, h = canvas.height = innerHeight;
  gl.enable(gl.DEPTH_TEST); gl.enable(gl.SCISSOR_TEST);
  const shown = only ? [only - 1] : [0, 1, 2], vw = Math.floor(w / shown.length);
  labels.forEach(l => l.textContent = '');
  shown.forEach((level, i) => {
    gl.viewport(i * vw, 0, vw, h); gl.scissor(i * vw, 0, vw - 2, h);
    gl.clearColor(0.13, 0.13, 0.2, 1); gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    gl.uniformMatrix4fv(uM, false, matrix(vw / h));
    const m = meshes[level][+red];
    for (const [a, b] of [[aP, wire ? m.lv : m.v], [aC, wire ? m.lc : m.c]]) {
      gl.bindBuffer(gl.ARRAY_BUFFER, b); gl.enableVertexAttribArray(a); gl.vertexAttribPointer(a, 3, gl.FLOAT, false, 0, 0);
    }
    gl.drawArrays(wire ? gl.LINES : gl.TRIANGLES, 0, wire ? m.ln : m.n);
    labels[i].style.left = i * vw + 'px';
    labels[i].textContent = names[level] + ' — ' + counts[level] + ' caras (' + Math.round(100 * counts[level] / counts[0]) + ' %)';
  });
}

function pan(right, forward) {
  const s = dist / 600;
  target[0] += (Math.cos(yaw) * right - Math.sin(yaw) * forward) * s;
  target[2] += (-Math.sin(yaw) * right - Math.cos(yaw) * forward) * s;
}
canvas.onpointerdown = e => canvas.setPointerCapture(e.pointerId);
canvas.onpointermove = e => {
  if (!e.buttons) return;
  if (e.buttons & 2) pan(-e.movementX, e.movementY);
  else { yaw -= e.movementX / 200; pitch = Math.max(-1.55, Math.min(1.55, pitch + e.movementY / 200)); }
  draw();
};
canvas.oncontextmenu = e => e.preventDefault();
canvas.onwheel = e => { dist *= e.deltaY > 0 ? 1.15 : 1 / 1.15; draw(); };
onkeydown = e => {
  const k = e.key.toLowerCase();
  if (k === 'r') red = !red;
  else if (k === 'f') wire = !wire;
  else if ('0123'.includes(k)) only = +k;
  else if (k === 'w') pan(0, 40); else if (k === 's') pan(0, -40);
  else if (k === 'a') pan(-40, 0); else if (k === 'd') pan(40, 0);
  draw();
};
onresize = draw;
draw();
</script>
"""

if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    name = os.path.splitext(os.path.basename(sys.argv[1]))[0]
    main(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else name + '_lod.html')
