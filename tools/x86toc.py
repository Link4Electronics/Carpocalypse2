#!/usr/bin/env python3
"""Mechanical translation of a retail function (the __asm block next to it) into C for the SH4.

    python tools/x86toc.py <file.c> <Function> [...]      write the C into the non-matching branch
    python tools/x86toc.py --print <file.c> <Function>    only print it

The registers, the stack and the x87 stack are modelled literally, so the result behaves like
the retail code. It relies on game structures having the retail layout (32 bit, static asserts
in the headers); BRender structures that differ on the Dreamcast (br_vertex, br_face) must not
be accessed by the translated function. Unknown instructions or callees abort the translation.
Set CARMA2_EXE to the retail CARMA2_HW.EXE: constants named after their address are read from it.
"""
import os, re, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.environ.get('CARMA2_EXE', 'G:/Carmageddon 2 Carpocalypse Now/CARMA2_HW.EXE')
REGS = ('eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp', 'esp')
SUB16 = {'ax': 'eax', 'bx': 'ebx', 'cx': 'ecx', 'dx': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp'}
SUB8 = {'al': ('eax', 0), 'bl': ('ebx', 0), 'cl': ('ecx', 0), 'dl': ('edx', 0),
        'ah': ('eax', 8), 'bh': ('ebx', 8), 'ch': ('ecx', 8), 'dh': ('edx', 8)}


def read(path):
    return open(path, encoding='latin-1').read().replace('\r\n', '\n')


_exe = None


def exe_bytes(va, n):
    global _exe
    if _exe is None:
        _exe = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', _exe, 0x3c)[0]
    tab = pe + 24 + struct.unpack_from('<H', _exe, pe + 20)[0]
    for i in range(struct.unpack_from('<H', _exe, pe + 6)[0]):
        name = _exe[tab + 40 * i:tab + 40 * i + 8].rstrip(b'\0')
        vs, v, rs, raw = struct.unpack_from('<IIII', _exe, tab + 40 * i + 8)
        r = va - 0x400000 - v
        if 0 <= r < rs:
            return name, _exe[raw + r:raw + r + n]
    return None, None


def constant(sym, size, is_float):
    """literal for a read-only constant whose name carries its retail address, else None"""
    m = re.search(r'_(00[45][0-9a-fA-F]{5})$', sym)
    if not m:
        return None
    sec, b = exe_bytes(int(m.group(1), 16), size)
    if sec != b'.rdata' or len(b) != size:
        return None
    if is_float:
        v = struct.unpack('<f' if size == 4 else '<d', b)[0]
        return '%.17g' % v if ('.' in '%.17g' % v or 'e' in '%.17g' % v) else '%.17g.0' % v
    return '0x%xu' % int.from_bytes(b, 'little')


def string_literal(sym):
    """the C literal for a string that the listing only names by its retail address, else None"""
    m = re.match(r'gMatch\w*?_(00[45][0-9a-fA-F]{5})$', sym)
    if not m:
        return None
    b = exe_bytes(int(m.group(1), 16), 256)[1]
    b = b[:b.index(0)]
    if len(b) < 2 or any(not (32 <= c < 127) for c in b):
        return None
    return '"%s"' % b.decode().replace('\\', '\\\\').replace('"', '\\"')


# ---------------------------------------------------------------- prototypes

_protos = None


def prototypes():
    """name -> (convention, return type, [parameter types])"""
    global _protos
    if _protos is not None:
        return _protos
    _protos = {}
    files = subprocess.run(['git', '-C', ROOT, 'ls-files', '-co', '--exclude-standard', 'src'],
                           capture_output=True, text=True).stdout.split('\n')
    pat = re.compile(r'^(?!\s*(?:return|else|typedef|extern[ \t]+"C")\b)[ \t]*(?:BR_RESIDENT_ENTRY[ \t]+)?'
                     r'((?:(?:extern|static|__inline|const|unsigned|signed|struct)[ \t]+)*[A-Za-z_]\w*[ \t\*]+)'
                     r'((?:(?:C2_NAKED|C2_NORETURN|C2_HOOK_\w+|BR_\w+|__cdecl|__stdcall)[ \t]+)*)'
                     r'\*?([A-Za-z_]\w*)[ \t]*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)[ \t]*[;{]', re.M)
    for f in sorted(files, key=lambda f: not f.endswith('.h')):
        if not f.endswith(('.c', '.h')):
            continue
        for m in pat.finditer(read(os.path.join(ROOT, f))):
            ret, attrs, name, params = m.groups()
            params = ' '.join(params.split())
            if params == '' and m.group(0).rstrip().endswith(';'):
                continue   # old style declaration without parameters
            conv = ('fastcall' if 'FASTCALL' in attrs else
                    'thiscall' if 'THISCALL' in attrs else
                    'stdcall' if 'STDCALL' in attrs or '__stdcall' in attrs else 'cdecl')
            ps = []
            if params not in ('', 'void'):
                for p in re.split(r',(?![^()]*\))', params):
                    p = p.strip()
                    if p == '...':
                        ps.append('...')
                        continue
                    mm = re.match(r'^(.*?[\s\*])([A-Za-z_]\w*)(\s*\[[^\]]*\])?$', p)
                    if mm and mm.group(1).strip() not in ('const', 'unsigned', 'signed', 'struct'):
                        t = mm.group(1).strip() + ('*' if mm.group(3) else '')
                    else:
                        t = p
                    ps.append(t)
            ret = re.sub(r'\b(extern|static|__inline)\b', '', ret).strip()
            if '*' in m.group(0).split(name)[0] and not ret.endswith('*'):
                ret += '*'
            _protos.setdefault(name, (conv, ret, ps))
    return _protos


def is_float_type(t):
    return bool(re.search(r'\b(float|br_scalar|double|br_float)\b', t)) and '*' not in t


def is_double_type(t):
    return bool(re.search(r'\bdouble\b', t)) and '*' not in t


# ---------------------------------------------------------------- asm source

def asm_of(src, name):
    m = re.search(r'^[^\n;]*\b%s\([^;\n]*\)\s*\{' % re.escape(name), src, re.M)
    if not m:
        raise SystemExit('no definition of ' + name)
    end = m.start() + re.search(r'^\}', src[m.start():], re.M).end()
    body = src[m.start():end]
    a = body.index('__asm {')
    b = body.rindex('}', 0, body.rindex('#endif'))
    return m, end, body[a + 7:b]


def emit_length(b):
    """number of bytes of the instruction that starts with these _emit bytes"""
    if len(b) < 2:
        return 2
    mod, rm = b[1] >> 6, b[1] & 7
    return 2 + (1 if mod != 3 and rm == 4 else 0) + (4 if mod == 0 and rm == 5 else 0)


def emitted(bytes_):
    """decode the few instructions that the listing carries as raw _emit bytes (x87 with [reg])"""
    if bytes_ == [0xdd, 0x1c, 0x24]:
        return 'fstp qword ptr [esp]'
    op, modrm = bytes_[0], bytes_[1]
    mod, ext, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    if mod == 0 and rm == 5 and op == 0xd8:
        address = int.from_bytes(bytes(bytes_[2:]), 'little')
        names = ('fadd', 'fmul', 'fcom', 'fcomp', 'fsub', 'fsubr', 'fdiv', 'fdivr')
        return '%s dword ptr [gEmitted_%08x]' % (names[ext], address)
    if mod != 0 or rm in (4, 5) or op not in (0xd8, 0xd9):
        raise SystemExit('cannot decode _emit %s' % bytes_)
    reg = ('eax', 'ecx', 'edx', 'ebx', None, None, 'esi', 'edi')[rm]
    names = ('fadd', 'fmul', 'fcom', 'fcomp', 'fsub', 'fsubr', 'fdiv', 'fdivr') if op == 0xd8 else ('fld', None, 'fst', 'fstp', None, None, None, None)
    return '%s dword ptr [%s]' % (names[ext], reg)


def instructions(asm):
    out, pending = [], []
    for line in asm.split('\n'):
        line = line.split('//')[0].strip().rstrip(';')
        if not line:
            continue
        m = re.match(r'_emit (0x[0-9a-fA-F]+)$', line)
        if m:
            pending.append(int(m.group(1), 16))
            if len(pending) == emit_length(pending):
                out.append(emitted(pending))
                pending = []
            continue
        if pending:
            raise SystemExit('odd _emit')
        out.append(line)
    while out and out[-1] == 'nop':
        out.pop()
    return out


# ---------------------------------------------------------------- translation

# functions that call through a pointer: name -> (type of the pointer, arguments)
DRONE_STATE = ('tDrone_state_function*', '((tDrone_spec*)PTR(ecx), (tDroneStateFuncState)edx)')
INDIRECT = {f: DRONE_STATE for f in ('MoveThisDroneCar', 'MoveThisDronePlane', 'DroneStateFuncReset',
                                     'DroneStateFuncStationaryPassive', 'DoDronePerGameFrameStuff', 'ProcessThisDrone',
                                     'InitDrones')}
# calls through a table, "call dword ptr [reg*4 + table]": table -> type of a __fastcall(vector) -> int
TABLES = {'gDrone_form_within_%s_distance_functions' % w: 'tDrone_form_within_%s_distance_cbfn*' % w
          for w in ('rendering', 'processing')}


class Translator:
    def __init__(self):
        self.symbols = set()

    def address(self, expr):
        """'[esi + eax*4 + sym+0x4]' -> C expression of type uint32_t"""
        parts = []
        for sign, term in re.findall(r'([+-])?\s*([^+\-]+)', expr.strip()[1:-1]):
            term = term.strip()
            if term in REGS:
                t = term
            elif re.match(r'^(\w+)\*(\d)$', term):
                r, k = term.split('*')
                t = '%s * %su' % (r, k)
            elif re.match(r'^(\d)\*(\w+)$', term):
                k, r = term.split('*')
                t = '%s * %su' % (r, k)
            elif re.match(r'^(0x[0-9a-fA-F]+|\d+)$', term):
                t = term + 'u'
            elif re.match(r'^[A-Za-z_]\w*$', term):
                t = 'ADDR(%s)' % term
                self.symbols.add(term)
            else:
                raise SystemExit('address term ' + term)
            parts.append((' - ' if sign == '-' else ' + ') + t)
        s = ''.join(parts)
        return s[3:] if s.startswith(' + ') else '0u' + s

    def width(self, op):
        m = re.match(r'^(byte|word|dword|qword) ptr ', op)
        if m:
            return {'byte': 1, 'word': 2, 'dword': 4, 'qword': 8}[m.group(1)]
        if op in SUB8:
            return 1
        if op in SUB16:
            return 2
        if op in REGS:
            return 4
        return None

    def mem(self, op):
        m = re.match(r'^(?:(?:byte|word|dword|qword) ptr )?(?:[cdefgs]s:)?(\[.*\])$', op)
        if m:
            return m.group(1)
        m = re.match(r'^(?:byte|word|dword|qword) ptr ([A-Za-z_]\w*(?:\s*\+\s*\w+)?)$', op)
        return '[%s]' % m.group(1) if m else None

    def get(self, op, w=None):
        """integer value of an operand"""
        op = op.strip()
        w = self.width(op) or w or 4
        if op in REGS:
            return op
        if op in SUB16:
            return '(uint16_t)%s' % SUB16[op]
        if op in SUB8:
            r, s = SUB8[op]
            return '(uint8_t)(%s >> %d)' % (r, s)
        if self.mem(op):
            inner = self.mem(op)
            m = re.match(r'^\[([A-Za-z_]\w*)\]$', inner)
            if m and m.group(1) not in REGS:
                c = constant(m.group(1), w, False)
                if c:
                    return c
            return 'M%d(%s)' % (w * 8, self.address(inner))
        if re.match(r'^-?(0x[0-9a-fA-F]+|\d+)$', op):
            v = int(op, 0) & 0xffffffff
            return '0x%xu' % v
        m = re.match(r'^offset ([A-Za-z_]\w*)((?:\s*\+\s*\w+)?)$', op)
        if m:
            text = None if m.group(2) else string_literal(m.group(1))
            if text is not None:
                return '((uint32_t)(uintptr_t)%s)' % text
            self.symbols.add(m.group(1))
            return '(ADDR(%s)%s)' % (m.group(1), m.group(2))
        if re.match(r'^[A-Za-z_]\w*$', op):
            c = constant(op, w, False)
            if c:
                return c
            self.symbols.add(op)
            return 'M%d(ADDR(%s))' % (w * 8, op)
        raise SystemExit('operand ' + op)

    def put(self, op, value):
        op = op.strip()
        if op in REGS:
            return '%s = %s;' % (op, value)
        if op in SUB16:
            r = SUB16[op]
            return '%s = (%s & 0xffff0000u) | (uint16_t)(%s);' % (r, r, value)
        if op in SUB8:
            r, s = SUB8[op]
            return '%s = (%s & ~(0xffu << %d)) | ((uint32_t)(uint8_t)(%s) << %d);' % (r, r, s, value, s)
        if self.mem(op):
            w = self.width(op) or 4
            return 'M%d(%s) = %s;' % (w * 8, self.address(self.mem(op)), value)
        if re.match(r'^[A-Za-z_]\w*$', op):
            self.symbols.add(op)
            return 'M32(ADDR(%s)) = %s;' % (op, value)
        raise SystemExit('destination ' + op)

    def fget(self, op, integer=False):
        m = re.match(r'^st\((\d)\)$', op)
        if m:
            return 'ST(%s)' % m.group(1)
        if not self.mem(op) and re.match(r'^[A-Za-z_]\w*$', op):
            op = 'dword ptr [%s]' % op
        w = self.width(op)
        inner = self.mem(op)
        if inner is None or w is None:
            raise SystemExit('float operand ' + op)
        if integer:
            return '(double)(int%d_t)M%d(%s)' % (w * 8, w * 8, self.address(inner))
        m = re.match(r'^\[([A-Za-z_]\w*)\]$', inner)
        if m and m.group(1) not in REGS:
            c = constant(m.group(1), w, True)
            if c:
                return c
        return '%s(%s)' % ('FD' if w == 8 else 'FS', self.address(inner))

    def call(self, target):
        if target == 'DoNotDprintf':
            return []   # empty in retail; its arguments are cleaned by the caller
        simple = {
            '_ftol': ['{ int64_t t_ = (int64_t)ST(0); FPOP(); eax = (uint32_t)t_; edx = (uint32_t)(t_ >> 32); }'],
            '_CIacos': ['ST(0) = acosf(ST(0));'], '_CIasin': ['ST(0) = asinf(ST(0));'],
            '_CIsqrt': ['ST(0) = sqrtf(ST(0));'],
            '_CIpow': ['ST(1) = powf(ST(1), ST(0)); FPOP();'], '_CIatan2': ['ST(1) = atan2f(ST(1), ST(0)); FPOP();'],
            '_CIfmod': ['ST(1) = fmodf(ST(1), ST(0)); FPOP();'],
        }
        if target in simple:
            return simple[target]
        if target not in prototypes():
            raise SystemExit('no prototype for ' + target)
        conv, ret, params = prototypes()[target]
        args, offset, regs = [], 0, {'fastcall': ['ecx', 'edx'], 'thiscall': ['ecx']}.get(conv, [])[:]
        variadic = '...' in params
        for i, t in enumerate(params):
            if t == '...':
                for _ in range(4):
                    args.append('M32(esp + %du)' % offset)
                    offset += 4
                break
            if regs and not is_float_type(t) and not re.search(r'\b(br_int_64|tU64)\b', t):
                src = regs.pop(0)
                args.append('(%s)%s' % (t, 'PTR(%s)' % src if '*' in t else src))
                continue
            if is_double_type(t):
                args.append('FD(esp + %du)' % offset)
                offset += 8
                continue
            if is_float_type(t):
                args.append('FS(esp + %du)' % offset)
            elif '*' in t:
                args.append('(%s)PTR(M32(esp + %du))' % (t, offset))
            elif '(' in t:
                args.append('(void*)PTR(M32(esp + %du))' % offset)
            else:
                args.append('(%s)M32(esp + %du)' % (t, offset))
            offset += 4
        expr = '%s(%s)' % (target, ', '.join(args))
        if is_float_type(ret):
            line = 'FPUSH(%s);' % expr
        elif ret == 'void':
            line = expr + ';'
        else:
            line = 'eax = (uint32_t)(uintptr_t)%s;' % expr
        out = [line]
        if conv != 'cdecl' and offset and not variadic:
            out.append('esp += %du;' % offset)
        return out

    def one(self, text, labels):
        m = re.match(r'^(L\w+):\s*(.*)$', text)
        if m:
            return ['%s:;' % m.group(1)] + (self.one(m.group(2), labels) if m.group(2) else [])
        parts = text.split(None, 1)
        op = parts[0]
        a = [x.strip() for x in parts[1].split(',')] if len(parts) > 1 else []
        w = None
        for x in a:
            w = w or self.width(x)
        g = lambda i: self.get(a[i], w)
        bits = (w or 4) * 8

        if op == 'nop':
            return []
        if op == 'mov':
            return [self.put(a[0] if self.width(a[0]) or not self.mem(a[0]) else '%s ptr %s' % ({1: 'byte', 2: 'word', 4: 'dword'}[w], a[0]), g(1))]
        if op in ('movsx', 'movzx'):
            sw = self.width(a[1])
            cast = '(uint32_t)(int32_t)(int%d_t)' if op == 'movsx' else '(uint32_t)(uint%d_t)'
            return [self.put(a[0], (cast % (sw * 8)) + self.get(a[1]))]
        if op == 'lea':
            return [self.put(a[0], self.address(self.mem(a[1])))]
        if op == 'push':
            return ['{ uint32_t t_ = %s; esp -= 4u; M32(esp) = t_; }' % self.get(a[0], 4)]
        if op == 'pop':
            return ['{ uint32_t t_ = M32(esp); esp += 4u; %s }' % self.put(a[0], 't_')]
        if op in ('add', 'sub', 'and', 'or', 'xor', 'adc', 'sbb'):
            c = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^', 'adc': '+', 'sbb': '-'}[op]
            if op in ('xor', 'sub', 'sbb') and a[0] == a[1] and op != 'sbb':
                return [self.put(a[0], '0u'), 'FLAGS_RESULT(0u, 32);']
            extra = ' %s (uint32_t)cf' % c if op in ('adc', 'sbb') else ''
            if op == 'sbb' and a[0] == a[1]:
                return [self.put(a[0], '0u - (uint32_t)cf'), 'FLAGS_RESULT(%s, %d);' % (g(0), bits)]
            lines = []
            if op in ('add', 'sub'):
                lines.append('cf = %s;' % ('(uint%d_t)%s < (uint%d_t)%s' % (bits, g(0), bits, g(1)) if op == 'sub'
                                           else '(uint%d_t)(%s + %s) < (uint%d_t)%s' % (bits, g(0), g(1), bits, g(0))))
            if a[0] == 'esp':
                return ['esp %s= %s;' % (c, g(1))]
            return lines + [self.put(a[0], '%s %s %s%s' % (g(0), c, g(1), extra)), 'FLAGS_RESULT(%s, %d);' % (g(0), bits)]
        if op in ('inc', 'dec'):
            return [self.put(a[0], '%s %s 1u' % (g(0), '+' if op == 'inc' else '-')), 'FLAGS_RESULT(%s, %d);' % (g(0), bits)]
        if op == 'neg':
            return ['cf = %s != 0;' % g(0), self.put(a[0], '0u - %s' % g(0)), 'FLAGS_RESULT(%s, %d);' % (g(0), bits)]
        if op == 'not':
            return [self.put(a[0], '~%s' % g(0))]
        if op in ('shl', 'sal', 'shr', 'sar'):
            n = self.get(a[1]) if len(a) > 1 else '1u'
            if op == 'sar':
                v = '(uint32_t)((int%d_t)%s >> (%s & 31u))' % (bits, g(0), n)
            else:
                v = '(uint32_t)%s %s (%s & 31u)' % (g(0), '>>' if op == 'shr' else '<<', n)
            return [self.put(a[0], v), 'FLAGS_RESULT(%s, %d);' % (g(0), bits)]
        if op == 'cmp':
            return ['FLAGS_CMP(%s, %s, %d);' % (g(0), g(1), bits)]
        if op == 'test':
            return ['FLAGS_RESULT(%s & %s, %d);' % (g(0), g(1), bits)]
        if op == 'cdq':
            return ['edx = (uint32_t)((int32_t)eax >> 31);']
        if op == 'cwd':
            return ['edx = (edx & 0xffff0000u) | (uint16_t)((int16_t)eax >> 15);']
        if op == 'imul':
            if len(a) == 1:
                return ['{ int64_t t_ = (int64_t)(int32_t)eax * (int32_t)%s; eax = (uint32_t)t_; edx = (uint32_t)(t_ >> 32); }' % g(0)]
            x, y = (g(0), g(1)) if len(a) == 2 else (g(1), g(2))
            return [self.put(a[0], '(uint32_t)((int32_t)%s * (int32_t)%s)' % (x, y))]
        if op == 'mul':
            return ['{ uint64_t t_ = (uint64_t)eax * %s; eax = (uint32_t)t_; edx = (uint32_t)(t_ >> 32); }' % g(0)]
        if op in ('idiv', 'div'):
            if op == 'idiv':
                return ['{ int64_t n_ = (int64_t)(((uint64_t)edx << 32) | eax); int32_t d_ = (int32_t)%s; eax = (uint32_t)(int32_t)(n_ / d_); edx = (uint32_t)(int32_t)(n_ %% d_); }' % g(0)]
            return ['{ uint64_t n_ = ((uint64_t)edx << 32) | eax; uint32_t d_ = %s; eax = (uint32_t)(n_ / d_); edx = (uint32_t)(n_ %% d_); }' % g(0)]
        if op == 'jmp':
            if a[0] not in labels:
                raise SystemExit('indirect or external jump: ' + text)
            return ['goto %s;' % a[0]]
        cc = {'je': 'CC_E', 'jz': 'CC_E', 'jne': '!CC_E', 'jnz': '!CC_E', 'jl': 'CC_L', 'jge': '!CC_L', 'jle': 'CC_LE', 'jg': '!CC_LE',
              'jb': 'CC_B', 'jae': '!CC_B', 'jbe': 'CC_BE', 'ja': '!CC_BE', 'js': 'CC_S', 'jns': '!CC_S'}
        if op in cc:
            return ['if (%s) goto %s;' % (cc[op], a[0])]
        if op.startswith('set') and 'j' + op[3:] in cc:
            return [self.put(a[0], cc['j' + op[3:]])]
        if op == 'call':
            if a[0] in REGS and self.name in INDIRECT:
                return ['((%s)PTR(%s))%s;' % (INDIRECT[self.name][0], a[0], INDIRECT[self.name][1])]
            for table, ptype in TABLES.items():
                if table in a[0]:
                    self.symbols.add(table)
                    return ['eax = (uint32_t)((%s)PTR(%s))((const br_vector3*)PTR(ecx));' % (ptype, self.get(a[0]))]
            if a[0] in REGS or self.mem(a[0]):
                raise SystemExit('indirect call: ' + text)
            return self.call(a[0])
        if op == 'ret':
            return ['goto done;']
        if text == 'rep movsd' or text == 'rep movsb':
            n = 4 if text.endswith('d') else 1
            return ['while (ecx != 0) { M%d(edi) = M%d(esi); esi += %du; edi += %du; ecx--; }' % (n * 8, n * 8, n, n)]
        if text == 'rep stosd' or text == 'rep stosb':
            n = 4 if text.endswith('d') else 1
            return ['while (ecx != 0) { M%d(edi) = eax; edi += %du; ecx--; }' % (n * 8, n)]
        if text == 'repne scasb':
            return ['while (ecx != 0) { uint8_t c_ = M8(edi); edi++; ecx--; if (c_ == (uint8_t)eax) break; }']

        # ---- x87
        if op in ('fld', 'fild'):
            return ['FPUSH(%s);' % self.fget(a[0], op == 'fild')]
        if op == 'fldz':
            return ['FPUSH(0.0);']
        if op == 'fld1':
            return ['FPUSH(1.0);']
        if op in ('fst', 'fstp'):
            pop = ['FPOP();'] if op == 'fstp' else []
            m = re.match(r'^st\((\d)\)$', a[0])
            if m:
                return ['ST(%s) = ST(0);' % m.group(1)] + pop
            o = a[0] if self.mem(a[0]) else 'dword ptr [%s]' % a[0]
            return ['%s(%s) = ST(0);' % ('FD' if self.width(o) == 8 else 'FS', self.address(self.mem(o)))] + pop
        if op in ('fist', 'fistp'):
            ww = self.width(a[0])
            return ['M%d(%s) = (uint%d_t)(int%d_t)lrintf(ST(0));' % (ww * 8, self.address(self.mem(a[0])), ww * 8, ww * 8)] + (['FPOP();'] if op == 'fistp' else [])
        if op == 'fxch':
            i = re.match(r'^st\((\d)\)$', a[0]).group(1) if a else '1'
            return ['{ double t_ = ST(0); ST(0) = ST(%s); ST(%s) = t_; }' % (i, i)]
        arith = {'fadd': '{d} + {s}', 'fsub': '{d} - {s}', 'fmul': '{d} * {s}', 'fdiv': '{d} / {s}',
                 'fsubr': '{s} - {d}', 'fdivr': '{s} / {d}'}
        base = op[:-1] if op.endswith('p') else op
        if base in arith:
            if op.endswith('p'):
                d = re.match(r'^st\((\d)\)$', a[0]).group(1) if a else '1'
                return ['ST(%s) = %s;' % (d, arith[base].format(d='ST(%s)' % d, s='ST(0)')), 'FPOP();']
            if len(a) == 2:
                d, s = self.fget(a[0]), self.fget(a[1])
            else:
                d, s = 'ST(0)', self.fget(a[0])
            return ['%s = %s;' % (d, arith[base].format(d=d, s=s))]
        if op in ('fiadd', 'fisub', 'fimul', 'fidiv', 'fisubr', 'fidivr'):
            return ['ST(0) = %s;' % arith['f' + op[2:]].format(d='ST(0)', s=self.fget(a[0], True))]
        if op in ('fcom', 'fcomp', 'fcompp', 'ficom', 'ficomp', 'ftst'):
            other = '0.0' if op == 'ftst' else self.fget(a[0], op.startswith('fi')) if a else 'ST(1)'
            pops = 2 if op == 'fcompp' else 1 if op.endswith('comp') else 0
            return ['FCOM(%s);' % other] + ['FPOP();'] * pops
        if op in ('fnstsw', 'fstsw'):
            return [self.put(a[0], 'sw')]
        unary = {'fchs': '-ST(0)', 'fabs': 'fabsf(ST(0))', 'fsqrt': 'sqrtf(ST(0))', 'fsin': 'sinf(ST(0))', 'fcos': 'cosf(ST(0))'}
        if op in unary:
            return ['ST(0) = %s;' % unary[op]]
        if op == 'fpatan':
            return ['ST(1) = atan2f(ST(1), ST(0));', 'FPOP();']
        raise SystemExit('instruction ' + text)

    def function(self, src, name):
        self.name = name
        m, end, asm = asm_of(src, name)
        ins = instructions(asm)
        labels = {re.match(r'^(L\w+):', i).group(1) for i in ins if re.match(r'^(L\w+):', i)}
        conv, ret, params = prototypes()[name]
        header = src[m.start():m.end()]
        names = []
        inner = header[header.index(name + '(') + len(name) + 1:header.rindex(')')]
        for p in re.split(r',(?![^()]*\))', inner):
            p = p.strip()
            if p and p != 'void':
                names.append(re.search(r'([A-Za-z_]\w*)\s*(\[[^\]]*\])?$', p).group(1))
        frame = sum(int(x, 16) for x in re.findall(r'^sub esp, (0x[0-9a-f]+|\d+)', '\n'.join(ins), re.M)[:1] for x in [x if x.startswith('0x') else hex(int(x))])
        size = frame + 512
        out = ['    /* translated from the retail code by tools/x86toc.py */',
               '    uint8_t stack[%d] __attribute__((aligned(8)));' % size,
               '    uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, edi = 0, ebp = 0;',
               '    uint32_t esp = (uint32_t)(uintptr_t)(stack + sizeof(stack));',
               '    X87_STATE;', '']
        regs = {'fastcall': ['ecx', 'edx'], 'thiscall': ['ecx']}.get(conv, [])[:]
        pushed = []
        for n, t in zip(names, params):
            if regs and not is_float_type(t):
                out.append('    %s = (uint32_t)%s;' % (regs.pop(0), '(uintptr_t)' + n if '*' in t else n))
            else:
                pushed.append((n, t))
        for n, t in reversed(pushed):
            if is_double_type(t):
                out.append('    esp -= 8u; FD(esp) = %s;' % n)
            elif is_float_type(t):
                out.append('    esp -= 4u; FS(esp) = %s;' % n)
            else:
                out.append('    esp -= 4u; M32(esp) = (uint32_t)%s;' % ('(uintptr_t)' + n if '*' in t else n))
        out.append('    esp -= 4u; /* return address */')
        for i in ins:
            for line in self.one(i, labels):
                out.append(line if re.match(r'^L\w+:;$', line) else '    ' + line)
        out.append('done:;')
        out.append('    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)cf; (void)sw;')
        if is_float_type(ret):
            out.append('    return ST(0);')
        elif ret != 'void':
            out.append('    return (%s)%s;' % (ret, 'PTR(eax)' if '*' in ret else 'eax'))
        return m, end, '\n'.join(out) + '\n'


def install(src, m, end, code):
    """put the translation in the non-matching branch of the function"""
    body = src[m.start():end]
    a = body.index('#ifndef CARPOCALYPSE2_MATCHING\n') + len('#ifndef CARPOCALYPSE2_MATCHING\n')
    b = body.rindex('#else\n', 0, body.index('__asm {'))
    body = body[:a] + code + body[b:]
    return src[:m.start()] + body + src[end:]


def main():
    args = sys.argv[1:]
    show = args and args[0] == '--print'
    if show:
        args = args[1:]
    if len(args) < 2:
        raise SystemExit(__doc__)
    path = args[0]
    raw = open(path, 'rb').read()
    crlf = b'\r\n' in raw
    src = read(path)
    for name in args[1:]:
        t = Translator()
        m, end, code = t.function(src, name)
        if show:
            print(code)
            continue
        src = install(src, m, end, code)
        if '#include "x86toc.h"' not in src:
            at = src.index('#include "')
            src = src[:at] + '#include "x86toc.h"\n' + src[at:]
        print('translated', name, 'symbols:', ' '.join(sorted(t.symbols)))
    if not show:
        if crlf:
            src = src.replace('\n', '\r\n')
        open(path, 'wb').write(src.encode('latin-1'))


if __name__ == '__main__':
    main()
