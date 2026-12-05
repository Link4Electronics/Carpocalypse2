"""Patches INTRFACE/options.txt of the disc: the Music on/off radio buttons become a slider
under the effects one (interface-options.c has the matching spec).
usage: options.py <options.txt in> <options.txt out>"""
import re
import sys

text = open(sys.argv[1], 'rb').read().decode('latin-1').replace('\r\n', '\n')

# the effects slider: its backdrop, label and bar, up to the Music label
start = text.index('XXX\t// BACKDROP START')
music = text.index('Music\n')
ok = text.index('OK\n')
slider = text[start:music]
assert slider.count('298') >= 7, 'unexpected effects slider'
slider = slider.replace('298', '324').replace('Effects\n', 'Music\n')
assert '\nMusic\n' in slider
# its own group, or going down from the effects slider would skip it
old_group = '\n0\n1\n1\n1\t// level bar id'
assert slider.count(old_group) == 3
slider = slider.replace(old_group, '\n0\n1\n2\n1\t// level bar id')

text = text[:music] + slider + text[ok:]
text = re.sub(r'(?m)^18(\t\t// number of elements)', r'22\1', text, count=1)
# no radio buttons any more
head, tail = text.split('//Radio Button specs\n')
tail = tail[tail.index('//Level Bar specs'):]
text = head + '//Radio Button specs\n0\t// # of radio button groups\n\n' + tail

open(sys.argv[2], 'wb').write(text.replace('\n', '\r\n').encode('latin-1'))
print('options.txt ok')
