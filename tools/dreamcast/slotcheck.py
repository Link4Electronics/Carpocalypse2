"""Fails on SH4 illegal slot instructions in the .S files: a branch, mova or a
PC relative load right after a delayed branch. A console raises exception 1a0
there; the assembler and Flycast let it through.

usage: slotcheck.py <source dir>
"""
import pathlib
import re
import sys

DELAYED = re.compile(r'(bra|bsr|braf|bsrf|jmp|jsr|rts|rte|bt[./]s|bf[./]s)(\s|$)')
BAD = re.compile(r'(bra|bsr|braf|bsrf|jmp|jsr|rts|rte|bt|bf|bt[./]s|bf[./]s|trapa|mova)(\s|$)'
                 r'|mov\.[lw]\s+(?!r\d+\s*,)[\w.\\]+\s*,'
                 r'|mov\.[lw]\s+@\([^)]*\bpc\)')


def check(lines):
    """(line number, branch, slot) of each fault."""
    prev = None
    for n, line in enumerate(lines, 1):
        s = re.sub(r'!.*|/\*.*?\*/', '', line).strip()
        s = re.sub(r'^[\w.]+:\s*', '', s)
        if not s or s.startswith(('#', '.align')):
            continue
        if prev and BAD.match(s):
            yield n, prev, s
        prev = s if DELAYED.match(s) else None


assert list(check(['jsr @r0', '! x', 'mov.l 6f, r4'])) and list(check(['rts', 'mova 1f, r0']))
assert not list(check(['jmp @r2', 'mov.l r1, @(4,r15)', 'bf/s 1b', 'mov.l @r1+, r4', 'mov.l 1f, r4']))

faults = 0
for path in pathlib.Path(sys.argv[1]).rglob('*.S'):
    for n, branch, slot in check(path.read_text(encoding='latin-1').splitlines()):
        print(f'{path}:{n}: illegal slot instruction: {branch} -> {slot}')
        faults += 1
sys.exit(1 if faults else 0)
