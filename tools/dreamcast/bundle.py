"""Joins the small files a load opens into one file, LOAD.BIN, so that the drive
reads them in one run instead of seeking to each.

    python bundle.py <deflated DATA> <bootorder.txt> <LOAD.BIN> [extension]

With an extension (.tif) only the files that end so.

The files are those of bootorder.txt (the order a load opens them) that are at most
256 KB on the disc, as they lie there (deflated or not), each at a multiple of 4.
Layout, 32-bit little-endian: "DCB1", the number of files, the size of the header
(index and names, up to the first file), then per file, sorted by the hash of its
upper-cased name (FNV-1a): hash, offset, size, offset of its name in the names that
follow. platform/dreamcast/dc_cdcache.c reads it."""
import os, struct, sys

MAX = 256 * 1024


def fnv(name):
    h = 2166136261
    for c in name.upper().encode('latin-1'):
        h = ((h ^ c) * 16777619) & 0xffffffff
    return h


def main(root, order, out, ext=''):
    entries = []
    seen = set()
    for line in open(order).read().splitlines():
        name = line.strip()
        if not name.startswith('DATA/') or name.lower() in seen or not name.lower().endswith(ext.lower()):
            continue
        seen.add(name.lower())
        path = os.path.join(root, name[5:])
        if os.path.isfile(path) and os.path.getsize(path) <= MAX:
            entries.append((name, path))
    hashes = [fnv(n) for n, _ in entries]
    assert len(set(hashes)) == len(hashes), 'hash collision'
    names = b''
    name_at = []
    for n, _ in entries:
        name_at.append(len(names))
        names += n.encode('latin-1') + b'\0'
    index_size = 12 + 16 * len(entries)
    header = (index_size + len(names) + 31) & ~31
    offs, pos = [], header
    for _, p in entries:
        offs.append(pos)
        pos += (os.path.getsize(p) + 3) & ~3
    table = sorted(range(len(entries)), key=lambda i: hashes[i])
    head = b'DCB1' + struct.pack('<II', len(entries), header)
    for i in table:
        head += struct.pack('<IIII', hashes[i], offs[i], os.path.getsize(entries[i][1]), index_size + name_at[i])
    head += names
    with open(out, 'wb') as f:
        f.write(head + bytes(header - len(head)))
        for _, p in entries:
            d = open(p, 'rb').read()
            f.write(d + bytes((-len(d)) & 3))
    print('bundle: %d files, %d KB' % (len(entries), pos // 1024))


if __name__ == '__main__':
    main(*sys.argv[1:5])
