"""Averages the [lod] lines (dc_lodtest.c) of a serial log by mode.  python lodagg.py <log>"""
import re
import sys

rows = {}
for line in open(sys.argv[1], encoding='utf-8-sig', errors='ignore'):
    m = re.search(r'\[lod\] m(\d) (.*)', line)
    if m:
        a = m.group(2).split()
        rows.setdefault(int(m.group(1)), []).append({k: float(v) for k, v in zip(a[::2], a[1::2])})
n = min(map(len, rows.values()))
print('windows per mode', n)
print('%-8s' % '' + ''.join('%10s' % ('m%d' % i) for i in sorted(rows)))
for k in rows[min(rows)][0]:
    pick = max if k == 'pk' else (lambda v: sum(v) / n)
    print('%-8s' % k + ''.join('%10.1f' % pick([r[k] for r in rows[i][:n]]) for i in sorted(rows)))
