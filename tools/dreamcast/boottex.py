"""The textures the console used to compress to VQ while starting, made here instead (pretex.c).
Loose TIFFs keep their name on the disc; loadtif.c knows them by their first bytes.
usage: boottex.py <pretex.exe> <source DATA> <disc DATA>"""
import os
import shutil
import subprocess
import sys

from PIL import Image

PACKS = ['Reg/PIXELMAP.TWT', '64x48x8/POWERUPS.TWT']
# only textures the game uploads and then drops: others have their pixels read
IMAGES = ['COMMON/boom/tiffrgb/' + n for n in ['BING%d' % i for i in range(3, 7)] + ['EX%05d' % i for i in range(8)]]
IMAGES += ['PEDS/GIBLETS/TIFFRGB/' + n for n in ['GIBSLICK', 'GIBS2', 'GIBS3', 'PEDSMEAR']
           + ['BIGBL%02d' % i for i in range(1, 6)] + ['BL%04d' % i for i in range(1, 6)]]
IMAGES += ['PIXELMAP/TIFFRGB/' + n for n in ['SKIDMARK', 'MUD1', 'MUD2']]


def unlzw(data):
    """TIFF's LZW: codes from the top bit, widening one code early."""
    out, table, bits, have, width, last = bytearray(), [], 0, 0, 9, None
    for byte in data:
        bits, have = (bits << 8 | byte) & 0xffffff, have + 8
        if have < width:
            continue
        have -= width
        code = bits >> have & (1 << width) - 1
        if code == 256:
            table, width, last = [bytes([i]) for i in range(256)] + [b'', b''], 9, None
            continue
        if code == 257:
            break
        entry = table[code] if code < len(table) else last + last[:1]
        if last is not None:
            table.append(last + entry[:1])
            if len(table) >= (1 << width) - 1 and width < 12:
                width += 1
        out += entry
        last = entry
    return bytes(out)


def samples(path):
    """(width, height, channels, bytes) as stored, which is what the game reads: Pillow's modes
    drop an unlabelled 4th channel. None for a layout this does not read."""
    tags = Image.open(path).tag_v2
    width, height, channels = tags[256], tags[257], tags.get(277, 1)
    packing, predictor = tags.get(259, 1), tags.get(317, 1)
    if channels not in (3, 4) or packing not in (1, 5) or tags.get(284, 1) != 1 or set(tags[258]) != {8}:
        return None
    with open(path, 'rb') as f:
        data = f.read()
    strips = [data[o:o + n] for o, n in zip(tags[273], tags[279])]
    pixels = bytearray(b''.join(unlzw(s) if packing == 5 else s for s in strips))
    if len(pixels) != width * height * channels or predictor not in (1, 2):
        return None
    if predictor == 2:  # each sample is stored as the difference to the one on its left
        row = width * channels
        for y in range(0, height * row, row):
            for i in range(y + channels, y + row):
                pixels[i] = (pixels[i] + pixels[i - channels]) & 255
    return width, height, channels, bytes(pixels)


def main(pretex, source, out):
    for name in PACKS:
        subprocess.run([pretex, os.path.join(source, name), os.path.join(out, name)], check=True)
    raw = os.path.join(out, '..', 'image.raw')
    for name in IMAGES:
        path = os.path.join(source, name + '.tif')
        image = samples(path)
        if image is None:
            print('boottex: %s left as it is' % name)
            shutil.copyfile(path, os.path.join(out, name + '.tif'))
            continue
        width, height, channels, pixels = image
        with open(raw, 'wb') as f:
            f.write(pixels)
        subprocess.run([pretex, '--image', str(width), str(height), str(channels), raw,
                        os.path.join(out, name + '.tif')], check=True)
    os.remove(raw)


if __name__ == '__main__':
    main(*sys.argv[1:])
