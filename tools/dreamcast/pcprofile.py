"""Where the time went, from the [pc] lines of a LOADTIME run (dc_loadtime.c).

    python pcprofile.py <serial log> <elf> [nm]

Prints the functions the samples fell in, most first."""
import bisect, collections, re, subprocess, sys

log, elf = sys.argv[1], sys.argv[2]
nm = sys.argv[3] if len(sys.argv) > 3 else 'sh-elf-nm'
syms = []
for l in subprocess.run([nm, '-n', '--defined-only', elf], capture_output=True, text=True).stdout.splitlines():
    p = l.split(None, 2)
    if len(p) == 3 and p[1] in 'tTwW':
        syms.append((int(p[0], 16), p[2].lstrip('_')))
addrs = [a for a, _ in syms]
pcs = [int(m.group(1), 16) for l in open(log, 'rb').read().decode('latin1').splitlines() for m in [re.match(r'\[pc\] ([0-9a-f]+)', l)] if m]
c = collections.Counter()
for p in pcs:
    i = bisect.bisect_right(addrs, p) - 1
    c[syms[i][1] if i >= 0 else hex(p)] += 1
print(len(pcs), 'samples')
for n, v in c.most_common(45):
    print('%6d %5.1f%%  %s' % (v, 100 * v / len(pcs), n))
