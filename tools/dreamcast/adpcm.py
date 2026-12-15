"""DATA\\SOUND for the disc: every WAV as mono 4-bit AICA ADPCM, so the console only copies it
into sound RAM (dc_audio.c takes bits_per_sample 4 as ready; same encoder as there).
usage: adpcm.py <source SOUND dir> <disc SOUND dir>"""
import os
import shutil
import struct
import sys

MAX_SAMPLES = 65534  # one AICA channel
SCALE = (230, 230, 230, 230, 307, 409, 512, 614)


def encode(pcm):
    history, step = 0, 127
    out = bytearray(len(pcm) // 2)
    for i, value in enumerate(pcm):
        delta = value - history
        rest = abs(delta) * 4
        code = 0
        if rest >= step * 4:
            code = 4
            rest -= step * 4
        if rest >= step * 2:
            code |= 2
            rest -= step * 2
        if rest >= step:
            code |= 1
        diff = step * (code * 2 + 1) // 8
        history += -diff if delta < 0 else diff
        history = max(-32768, min(32767, history))
        step = max(127, min(24576, (step * SCALE[code]) >> 8))
        if delta < 0:
            code |= 8
        out[i >> 1] |= code << (4 * (i & 1))
    return bytes(out)


def convert(wav):
    """The converted file, or None to keep the original."""
    if wav[:4] != b'RIFF' or wav[8:12] != b'WAVE':
        return None
    fmt = data = None
    pos = 12
    while pos + 8 <= len(wav):
        tag, size = struct.unpack_from('<4sI', wav, pos)
        body = wav[pos + 8:pos + 8 + size]
        if tag == b'fmt ' and fmt is None:
            fmt = body
        if tag == b'data' and data is None:
            data = body
        pos += 8 + size + (size & 1)
    if fmt is None or data is None or len(fmt) < 16:
        return None
    kind, channels, rate, _, _, bits = struct.unpack_from('<HHIIHH', fmt)
    if kind != 1 or channels < 1 or bits not in (8, 16):
        return None
    frame = channels * bits // 8
    frames = len(data) // frame
    step = frames // MAX_SAMPLES + 1  # long sounds are decimated
    count = (frames // step) & ~1
    if count == 0:
        return None
    if bits == 8:  # first channel only
        pcm = [(data[i * step * frame] - 128) * 256 for i in range(count)]
    else:
        pcm = [struct.unpack_from('<h', data, i * step * frame)[0] for i in range(count)]
    body = encode(pcm)
    # the block align field carries the decimation step
    head = struct.pack('<HHIIHH', 0x20, 1, rate, rate // (2 * step), step, 4)
    chunks = b'fmt ' + struct.pack('<I', len(head)) + head + b'data' + struct.pack('<I', len(body)) + body
    chunks += b'\0' * (len(body) & 1)
    return b'RIFF' + struct.pack('<I', 4 + len(chunks)) + b'WAVE' + chunks


def main(source, out):
    made = os.path.getmtime(__file__)
    for root, _, files in os.walk(source):
        target = os.path.join(out, os.path.relpath(root, source))
        os.makedirs(target, exist_ok=True)
        for name in files:
            src, dst = os.path.join(root, name), os.path.join(target, name)
            # a converted file is shorter than its source, so a plain copy (equal size) is redone
            if (os.path.exists(dst) and os.path.getsize(dst) != os.path.getsize(src)
                    and os.path.getmtime(dst) >= max(made, os.path.getmtime(src))):
                continue
            new = None
            if name.lower().endswith('.wav'):
                with open(src, 'rb') as f:
                    new = convert(f.read())
            if new is None:
                shutil.copyfile(src, dst)
            else:
                with open(dst, 'wb') as f:
                    f.write(new)


if __name__ == '__main__':
    if sys.argv[1:] == ['--test']:
        wav = b'RIFF\0\0\0\0WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, 1, 22050, 22050, 1, 8)
        out = convert(wav + b'data' + struct.pack('<I', 5) + bytes((128, 255, 0, 128, 128)))
        assert out[20:36] == struct.pack('<HHIIHH', 0x20, 1, 22050, 11025, 1, 4)
        assert out[36:44] == b'data' + struct.pack('<I', 2), out
        print('ok')
    else:
        main(sys.argv[1], sys.argv[2])
