"""Appends to bootorder.txt the data files a race load opens, in the order it
opens them, so the disc holds them in that order and the drive need not seek.

    python loadorder.py <serial log of a -DCARPOCALYPSE2_DC_LOADTIME=ON run> <build>/disc/FILES.LST

The log's [file] lines give the paths as the game spelled them; FILES.LST the
spelling on the disc."""
import os, re, sys

log, files = sys.argv[1], sys.argv[2]
here = os.path.dirname(os.path.abspath(__file__))
order_file = os.path.join(here, 'bootorder.txt')
real = {}
for line in open(files, encoding='latin-1').read().splitlines():
    real[line.lower()] = line
order = open(order_file).read().splitlines()
seen = {name.lower() for name in order}
added = 0
for line in open(log, encoding='latin-1', errors='replace'):
    m = re.match(r'\[file\] .*: /cd/(DATA/.*?)\s*$', line)
    if not m:
        continue
    name = real.get(m.group(1).lower())
    if name and name.lower() not in seen:
        seen.add(name.lower())
        order.append(name)
        added += 1
open(order_file, 'w', newline='\n').write('\n'.join(order) + '\n')
print(added, 'files added;', len(order), 'in all')
