"""LOD tool of the track models: pick a level, set the LOD levels, look at them, save, regenerate.

    python lodtool.py [game folder] [--port 8766]       (then open http://127.0.0.1:8766)

The settings of a level go to lod_cfg/<LEVEL>.json (commit them): lod.py --gen reads them, so make-cdi.ps1
uses them on its own. "Regenerar" writes the pack with the far models to work/lod/<LEVEL>.TWT (the retail
pack is never touched) and prints what each level kept. Retail geometry is read from the game folder, never saved.
"""
import contextlib
import http.server
import io
import json
import os
import re
import sys
import tempfile
import threading

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lod  # noqa: E402
import lodview  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, 'work', 'lod')
LOCK = threading.Lock()  # lod.MIN_AREAS / lod.GROUND are module globals
DEFAULT = {'areas': [4.0, 12.0], 'ground': True}
args = [a for a in sys.argv[1:] if not a.startswith('--') and not a.isdigit()]
GAME = args[0] if args else os.environ.get('C2_GAME', r'G:\Carmageddon 2 Carpocalypse Now')
PORT = int(sys.argv[sys.argv.index('--port') + 1]) if '--port' in sys.argv else 8766
RACES = os.path.join(GAME, 'DATA', 'RACES')


def is_level(path):
    """A race pack with a track model: a .DAT with column models (the other packs are screens, cars...)."""
    try:
        return any(k.endswith('.DAT') and not k.startswith('&') and not k.endswith(('_SMSH.DAT', 'L.DAT'))
                   and sum(1 for m in lod.chunk_stream(d) if lod.COLUMN.match(m[0])) >= 4
                   for k, d in lod.twt(path).items())
    except Exception:
        return False


_levels = []


def levels():
    if not _levels and os.path.isdir(RACES):  # read once: opening every pack takes a few seconds
        _levels.extend(sorted(f[:-4].upper() for f in os.listdir(RACES) if f.upper().endswith('.TWT')
                              and is_level(os.path.join(RACES, f))))
    return _levels


def cfg_file(level):
    return os.path.join(lod.CFG_DIR, level + '.json')


def read_cfg(level):
    try:
        return json.load(open(cfg_file(level)))
    except OSError:
        return DEFAULT


def pack(level):
    return os.path.join(RACES, level + '.TWT')


def with_cfg(cfg, fn, *a):
    """Runs fn with the settings of cfg, returns (result, what it printed)."""
    out = io.StringIO()
    with LOCK, contextlib.redirect_stdout(out):
        old = lod.MIN_AREAS, lod.GROUND
        lod.MIN_AREAS, lod.GROUND = tuple(float(x) for x in cfg['areas']), bool(cfg['ground'])
        try:
            return fn(*a), out.getvalue()
        finally:
            lod.MIN_AREAS, lod.GROUND = old


def view(level, cfg):
    path = os.path.join(tempfile.gettempdir(), 'c2lod_%s.html' % level)
    with_cfg(cfg, lodview.main, pack(level), path)
    return open(path, 'rb').read()


def regenerate(level, cfg):
    """Writes work/lod/<LEVEL>.TWT. lod.gen takes the settings from lod_cfg/<LEVEL>.json, so that file is saved first."""
    os.makedirs(OUT, exist_ok=True)
    os.makedirs(lod.CFG_DIR, exist_ok=True)
    json.dump(cfg, open(cfg_file(level), 'w'), indent=1)
    dst = os.path.join(OUT, level + '.TWT')
    if os.path.exists(dst):
        os.remove(dst)
    ok, log = with_cfg(cfg, lod.gen, pack(level), dst)
    return log + ('-> ' + dst if ok else 'no far models written\n')


class H(http.server.BaseHTTPRequestHandler):
    def send(self, code, body=b'', kind='application/json'):
        self.send_response(code)
        self.send_header('Content-Type', kind)
        self.send_header('Content-Length', str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def level(self, prefix):
        m = re.fullmatch(prefix + r'/([A-Za-z0-9_]+)(?:\?.*)?', self.path)
        return m and m.group(1).upper() in levels() and m.group(1).upper()

    def cfg_from_query(self):
        q = dict(p.split('=') for p in self.path.split('?', 1)[1].split('&')) if '?' in self.path else {}
        return {'areas': [float(q.get('l', 4)), float(q.get('m', 12))], 'ground': q.get('g', '1') == '1'}

    def do_GET(self):
        if self.path == '/':
            return self.send(200, PAGE.replace('@LEVELS@', json.dumps(levels())).encode(), 'text/html; charset=utf-8')
        level = self.level('/cfg')
        if level:
            return self.send(200, json.dumps(read_cfg(level)).encode())
        level = self.level('/view')
        if level:
            try:
                return self.send(200, view(level, self.cfg_from_query()), 'text/html; charset=utf-8')
            except (Exception, SystemExit) as ex:  # lodview.main exits on a level without columns  # a level without column models
                return self.send(500, str(ex).encode(), 'text/plain')
        self.send(404)

    def do_POST(self):
        if self.headers.get('Origin') not in (None, 'http://127.0.0.1:%d' % PORT, 'http://localhost:%d' % PORT):
            return self.send(403)
        body = json.loads(self.rfile.read(int(self.headers.get('Content-Length', 0))) or b'{}')
        cfg = {'areas': [float(a) for a in body['areas']], 'ground': bool(body['ground'])}
        if len(cfg['areas']) != 2 or not 0 <= cfg['areas'][0] <= cfg['areas'][1] <= 1e6:
            return self.send(400, b'L must be <= M (a farther level never has more faces)', 'text/plain')
        level = self.level('/save')
        if level:
            os.makedirs(lod.CFG_DIR, exist_ok=True)
            json.dump(cfg, open(cfg_file(level), 'w'), indent=1)
            return self.send(204)
        level = self.level('/gen')
        if level:
            try:
                return self.send(200, regenerate(level, cfg).encode(), 'text/plain; charset=utf-8')
            except (Exception, SystemExit) as ex:  # lodview.main exits on a level without columns
                return self.send(500, str(ex).encode(), 'text/plain')
        self.send(404)

    def log_message(self, *a):
        pass


PAGE = """<!doctype html><meta charset="utf-8"><title>C2 LODs</title>
<style>
body{margin:0;background:#223;color:#fff;font:13px sans-serif;display:flex;flex-direction:column;height:100vh}
#bar{padding:8px;display:flex;gap:12px;align-items:center;flex-wrap:wrap;background:#112}
input[type=number]{width:70px}button{padding:4px 10px}pre{margin:0;max-height:90px;overflow:auto;color:#9f9;padding:0 8px}
iframe{flex:1;border:0}
</style>
<div id="bar">
 Nivel <select id="lv"></select>
 L: quitar caras &lt; <input id="l" type="number" step="0.5" min="0"> m&sup2;
 M: quitar caras &lt; <input id="m" type="number" step="0.5" min="0"> m&sup2;
 <label><input id="g" type="checkbox"> conservar el suelo</label>
 <button id="v">Ver</button> <button id="s">Guardar</button> <button id="r">Regenerar</button>
 <span id="st"></span>
</div>
<pre id="log"></pre><iframe id="f"></iframe>
<script>
const $ = i => document.getElementById(i), lv = $('lv');
const q = () => `l=${$('l').value}&m=${$('m').value}&g=${$('g').checked ? 1 : 0}`;
const body = () => JSON.stringify({areas: [+$('l').value, +$('m').value], ground: $('g').checked});
@LEVELS@.forEach(n => lv.add(new Option(n)));
async function load() {
  const c = await (await fetch('/cfg/' + lv.value)).json();
  $('l').value = c.areas[0]; $('m').value = c.areas[1]; $('g').checked = c.ground; show();
}
async function show() {
  $('st').textContent = 'calculando...';
  let r, t;
  try { r = await fetch(`/view/${lv.value}?${q()}`); t = await r.text(); }
  catch (e) { $('st').textContent = 'sin respuesta del servidor (¿sigue corriendo lodtool.py?)'; return; }
  $('st').textContent = r.ok ? '' : t;
  if (r.ok) $('f').srcdoc = t;
}
async function post(kind) {
  $('st').textContent = '...';
  let r, t;
  try { r = await fetch(`/${kind}/${lv.value}`, {method: 'POST', body: body()}); t = await r.text(); }
  catch (e) { $('st').textContent = 'sin respuesta del servidor'; return; }
  $('st').textContent = r.ok ? 'hecho' : t;
  if (kind === 'gen' && r.ok) $('log').textContent = t;
}
lv.onchange = load; $('v').onclick = show; $('s').onclick = () => post('save'); $('r').onclick = () => post('gen');
load();
</script>"""

if __name__ == '__main__':
    if not levels():
        sys.exit('no DATA/RACES/*.TWT in ' + GAME)
    print('http://127.0.0.1:%d  (Ctrl+C to quit); settings in %s' % (PORT, lod.CFG_DIR), flush=True)
    http.server.ThreadingHTTPServer.allow_reuse_address = False  # on Windows it would let a second copy share the port with an old one
    http.server.ThreadingHTTPServer(('127.0.0.1', PORT), H).serve_forever()
