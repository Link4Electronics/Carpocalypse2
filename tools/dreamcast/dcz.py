"""Deflates the files of a staged DATA directory, block by block, for the disc.

    python dcz.py <staged DATA> <output DATA>

The output holds every file of the input: deflated where that saves a sector at
least, and otherwise as it is (hard linked). A deflated file is "DCZ1", its size,
the block size (32768), the number of blocks, the start of each block and the end of
the last (all 32-bit, little-endian), then the blocks, raw deflate each; a block that
does not shrink is kept as it is. platform/dreamcast/dc_cdcache.c reads them.
Sound (.wav) is not touched: the audio code asks the disc for its size."""
import os, shutil, struct, sys, zlib
from concurrent.futures import ProcessPoolExecutor

BLOCK = 32768
SKIP = {'.wav', '.smk', '.adp', '.ogg'}


def pack(data):
    blocks = []
    for i in range(0, len(data), BLOCK):
        raw = data[i:i + BLOCK]
        co = zlib.compressobj(9, zlib.DEFLATED, -15)
        z = co.compress(raw) + co.flush()
        blocks.append(z if len(z) < len(raw) else raw)
    n = len(blocks)
    pos = 16 + 4 * (n + 1)
    offs = []
    for b in blocks:
        offs.append(pos)
        pos += len(b)
    offs.append(pos)
    return b'DCZ1' + struct.pack('<III', len(data), BLOCK, n) + struct.pack('<%dI' % (n + 1), *offs) + b''.join(blocks)


def sectors(n):
    return (n + 2047) // 2048


PLAIN = '--plain' in sys.argv


def one(job):
    src, dst = job
    if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(src) and (open(dst, 'rb').read(4) == b'DCZ1') != PLAIN:
        return 0
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst):
        os.remove(dst)
    data = open(src, 'rb').read()
    out = None
    if not PLAIN and len(data) > 2048 and os.path.splitext(src)[1].lower() not in SKIP and not data.startswith(b'DCZ1'):
        out = pack(data)
        if sectors(len(out)) >= sectors(len(data)):
            out = None
    if out is None:
        try:
            os.link(src, dst)
        except OSError:
            shutil.copyfile(src, dst)
    else:
        open(dst, 'wb').write(out)
        os.utime(dst, (os.path.getatime(src), os.path.getmtime(src)))
    return 1


if __name__ == '__main__':
    src_root, dst_root = sys.argv[1], sys.argv[2]
    jobs = []
    wanted = set()
    for d, _, files in os.walk(src_root):
        for f in files:
            src = os.path.join(d, f)
            dst = os.path.join(dst_root, os.path.relpath(src, src_root))
            wanted.add(os.path.normcase(dst))
            jobs.append((src, dst))
    with ProcessPoolExecutor() as pool:
        done = sum(pool.map(one, jobs, chunksize=16))
    for d, _, files in os.walk(dst_root):  # what the input no longer has
        for f in files:
            p = os.path.join(d, f)
            if os.path.normcase(p) not in wanted:
                os.remove(p)
    print('dcz: %d of %d files written' % (done, len(jobs)))
