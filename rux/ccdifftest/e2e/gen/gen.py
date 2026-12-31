#!/usr/bin/env python3
"""Seeded random generator of UB-free deterministic C programs.  usage: gen.py SEED > prog.c"""
import os, random, sys
# comma list of known bugs to generate around: neg (unary - on narrow unsigned), bf (unsigned bit-field promotion), sparam (struct argument aliasing)
AVOID = os.environ.get('GEN_AVOID', '').split(',')

T = {'signed char': (8, 1), 'unsigned char': (8, 0), 'short': (16, 1), 'unsigned short': (16, 0),
     'int': (32, 1), 'unsigned': (32, 0), 'long': (64, 1), 'unsigned long': (64, 0)}
IT = list(T)
FT = ['float', 'double']
UNS = {32: 'unsigned', 64: 'unsigned long'}
SGN = {32: 'int', 64: 'long'}


def isf(t): return t in FT
def prom(t):
    return 'int' if T[t][0] < 32 else t
def common(a, b):
    a, b = prom(a), prom(b)
    if a == b: return a
    (wa, sa), (wb, sb) = T[a], T[b]
    if wa != wb: return a if wa > wb else b
    return a if not sa else b


class V:  # lvalue
    def __init__(s, txt, t, bits=None, ro=False): s.txt, s.t, s.bits, s.ro = txt, t, bits, ro


class Fn:
    def __init__(s, name, ret, params, pure, cost): s.name, s.ret, s.params, s.pure, s.cost = name, ret, params, pure, cost


class G:
    def __init__(s, seed):
        s.r = random.Random(seed)
        r = s.r
        s.floats = r.random() < .45
        s.maxd = r.choice([1, 2, 2, 3, 3, 4])
        s.size = r.choice([2, 4, 6, 9]) * int(os.environ.get('GEN_SCALE', '1'))
        s.bias = r.choice([None, None, None, 'int', 'unsigned', 'long', 'unsigned long', 'signed char', 'unsigned char', 'short', 'unsigned short'])
        s.f = dict((k, r.random() < p) for k, p in dict(struct=.6, bf=.4, union=.3, fp=.35, va=.25, ptr=.6, sw=.6, stat=.4, mem=.4, rec=.35, goto=.3, twod=.3, pr=.3, inc=.5).items())
        s.out = []
        s.ind = 0
        s.n = 0
        s.fns = []
        s.structs = {}
        s.garr = []
        s.gv = []
        s.gsv = []
        s.budget = 0

    def uid(s, p):
        s.n += 1
        return p + str(s.n)

    def w(s, t): s.out.append('  ' * s.ind + t)

    def ty(s):
        if s.bias and s.r.random() < .5: return s.bias
        return s.r.choice(IT)

    def konst(s, t):
        r = s.r
        b, sg = T[t]
        k = r.random()
        if k < .45: v = r.randint(0, 9)
        elif k < .6: v = r.choice([-1, -2, -7, -128, -100, 127, 128, 255, 256])
        elif k < .75: v = (1 << r.randrange(b)) + r.choice([-1, 0, 1])
        else: v = r.getrandbits(b)
        v &= (1 << b) - 1
        if sg and v >> (b - 1): v -= 1 << b
        if t == 'long':
            return '(-9223372036854775807L - 1)' if v == -(1 << 63) else ('%dL' % v if v >= 0 else '(%dL)' % v)
        if t == 'unsigned long': return r.choice(['%dUL', '0x%xUL']) % v
        if t == 'unsigned': return r.choice(['%dU', '0x%xU']) % v
        if t == 'int':
            if v == -(1 << 31): return '(-2147483647 - 1)'
            return '%d' % v if v >= 0 else '(%d)' % v
        return '((%s)%d)' % (t, v) if v < 0 else '(%s)%d' % (t, v)

    def fk(s, t):
        v = s.r.choice(['0.0', '1.0', '0.5', '2.0', '-1.5', '3.25', '100.0', '0.1', '1e10', '-0.0', '7.0', '1e-3', '123456.789'])
        v += 'f' if t == 'float' else ''
        return '(%s)' % v if v[0] == '-' else v

    # integer lvalues in scope
    def lvs(s): return [v for v in s.scope if not isf(v.t)]

    def leaf(s):
        r = s.r
        c = s.lvs()
        if c and r.random() < .75:
            v = r.choice(c)
            t = v.t
            if v.bits:
                bw, sg = v.bits, T[v.t][1]
                # bitfield promotes to int when it fits
                if bw < 32 or (bw == 32 and sg): return ('(int)' + v.txt if 'bf' in AVOID else v.txt), 'int'
                if T[v.t][0] == 64: return '(%s)%s' % (v.t, v.txt), v.t
            return v.txt, t
        if s.arrs and r.random() < .6:
            return s.elt(r.choice(s.arrs))
        t = s.ty()
        return s.konst(t), t

    def elt(s, a, depth=0):
        name, t, n, dims = a
        def ix(m):
            c = [v for v in s.lvs() if not v.bits]
            if s.idx and s.r.random() < .5:
                i, hi = s.r.choice(s.idx)
                if hi <= m: return i
                return '%s & %d' % (i, m - 1)
            if c and s.r.random() < .7: return '%s & %d' % (s.r.choice(c).txt, m - 1)
            return str(s.r.randrange(m))
        if dims: return '%s[%s][%s]' % (name, ix(dims[0]), ix(dims[1])), t
        return '%s[%s]' % (name, ix(n)), t

    def e(s, d=None):
        """integer expression -> (text, type)"""
        r = s.r
        if d is None: d = r.randint(0, s.maxd)
        if d <= 0: return s.leaf()
        k = r.random()
        if k < .30:
            a, ta = s.e(d - 1); b, tb = s.e(d - 1)
            op = r.choice(['+', '-', '*', '+', '-'])
            t = common(ta, tb)
            if not T[t][1]: return '(%s %s %s)' % (a, op, b), t
            if T[ta][0] < 32 and T[tb][0] < 32 and not (op == '*' and ta == tb == 'unsigned short'):
                return '(%s %s %s)' % (a, op, b), t
            u = UNS[T[t][0]]
            j = r.random()
            if j < .3:
                m = '0xfff' if op == '*' else '0xffffff'
                return '((%s & %s) %s (%s & %s))' % (a, m, op, b, m), t
            x = '((%s)%s %s (%s)%s)' % (u, a, op, u, b)
            return ('(%s)%s' % (t, x), t) if j < .8 else (x, u)
        if k < .42:
            a, ta = s.e(d - 1); b, tb = s.e(d - 1)
            return '(%s %s %s)' % (a, r.choice('&|^'), b), common(ta, tb)
        if k < .54:
            a, ta = s.e(d - 1); t = prom(ta); bits = T[t][0]
            if r.random() < .6: c = str(r.randrange(bits))
            else: c = '(%s & %d)' % (s.e(d - 1)[0], r.choice([bits - 1, 7]))
            if r.random() < .5: return '(%s >> %s)' % (a, c), t
            if not T[t][1]: return '(%s << %s)' % (a, c), t
            return '(%s)((%s)%s << %s)' % (t, UNS[bits], a, c), t
        if k < .63:
            a, ta = s.e(d - 1); op = r.choice('/%')
            j = r.random()
            if j < .55:
                c = r.choice([1, 2, 3, 4, 5, 7, 8, 10, 16, 60, 100, 255, 256, 1000, 641, 65536, 1000003, 2147483647, -2, -3, -8, -10])
                tc = r.choice(['int', 'long', 'unsigned', 'unsigned long'])
                if c < 0 and not T[tc][1]: c = -c
                x = {'int': '', 'long': 'L', 'unsigned': 'U', 'unsigned long': 'UL'}[tc]
                return '(%s %s %s)' % (a, op, '%d%s' % (c, x) if c > 0 else '(%d%s)' % (c, x)), common(ta, tc)
            b, tb = s.e(d - 1); t = common(ta, tb)
            if not T[t][1]: return '(%s %s (%s | 1))' % (a, op, b), t
            return '(%s %s ((%s & %d) + 1))' % (a, op, b, r.choice([7, 127, 1023])), common(ta, tb)
        if k < .73:
            a, _ = s.e(d - 1); b, _ = s.e(d - 1)
            return '(%s %s %s)' % (a, r.choice(['<', '>', '<=', '>=', '==', '!=']), b), 'int'
        if k < .79:
            a, _ = s.e(d - 1); b, _ = s.e(d - 1)
            return '(%s %s %s)' % (a, r.choice(['&&', '||']), b), 'int'
        if k < .84:
            a, ta = s.e(d - 1); op = r.choice('~!-')
            if op == '!': return '(!%s)' % a, 'int'
            if op == '-':
                t = prom(ta)
                if T[t][1] and T[ta][0] >= 32: return '(%s)(-(%s)%s)' % (t, UNS[T[t][0]], a), t
                return '(-%s%s)' % ('(int)' if 'neg' in AVOID and T[ta][0] < 32 else '', a), t
            return '(~%s)' % a, prom(ta)
        if k < .91:
            c = s.cond(d - 1); a, ta = s.e(d - 1); b, tb = s.e(d - 1)
            return '(%s ? %s : %s)' % (c, a, b), common(ta, tb)
        if k < .97:
            a, _ = s.e(d - 1); t = s.ty()
            return '(%s)%s' % (t, a if a[0] == '(' or a.replace('_', 'a').isalnum() else '(%s)' % a), t
        if s.floats: 
            f = s.fe(d - 1)[0]
            return 'D2I(%s)' % f, 'int'
        p = [f for f in s.fns if f.pure and not isf(f.ret) and not any('struct' in x for x in [f.ret] + f.params) and s.callok(f)]
        if p:
            f = r.choice(p); return s.call(f, d - 1), f.ret
        return s.leaf()

    def callok(s, f): return f.cost * s.mult + s.cost < s.lim

    def call(s, f, d=0):
        s.cost += f.cost * s.mult
        s._ct = f.ret
        a = []
        for p in f.params:
            if isf(p): a.append(s.fe(min(d, 1))[0])
            elif p.startswith('struct'):
                x = s.r.choice([x for x in s.svars if x[1] == p])[0]; a.append('({ %s q = %s; q; })' % (p, x) if 'sparam' in AVOID else x)
            else: a.append(s.e(min(d, 2))[0])
        t = '%s(%s)' % (f.name, ', '.join(a))
        s._ct = f.ret
        return t

    def cond(s, d=1):
        k = s.r.random()
        if s.floats and k < .12:
            return '(%s %s %s)' % (s.fe(1)[0], s.r.choice(['<', '>', '<=', '>=', '==', '!=']), s.fe(1)[0])
        if k < .55:
            a, _ = s.e(max(d, 0)); b, _ = s.e(0)
            return '(%s %s %s)' % (a, s.r.choice(['<', '>', '<=', '>=', '==', '!=']), b)
        if k < .7: return '(%s & %d)' % (s.e(max(d, 0))[0], 1 << s.r.randrange(8))
        return s.e(max(d, 1))[0]

    def fe(s, d=None):
        r = s.r
        if d is None: d = r.randint(0, s.maxd)
        fv = [v for v in s.scope if isf(v.t)]
        k = r.random()
        if d <= 0 or k < .2:
            if fv and r.random() < .7:
                v = r.choice(fv); return v.txt, v.t
            t = r.choice(FT); return s.fk(t), t
        if k < .7:
            a, ta = s.fe(d - 1); b, tb = s.fe(d - 1)
            t = 'double' if 'double' in (ta, tb) else 'float'
            return '(%s %s %s)' % (a, r.choice('+-*/'), b), t
        if k < .82:
            t = r.choice(FT); return '(%s)%s' % (t, '(%s)' % s.e(d - 1)[0]), t
        if k < .88:
            t = r.choice(FT); return '(%s)%s' % (t, '(%s)' % s.fe(d - 1)[0]), t
        if k < .94:
            a, ta = s.fe(d - 1); return '(-%s)' % a, ta
        a, ta = s.fe(d - 1); b, tb = s.fe(d - 1)
        return '(%s ? %s : %s)' % (s.cond(0), a, b), ('double' if 'double' in (ta, tb) else 'float')

    # ---- statements
    def block(s, n, depth):
        sv = (len(s.scope), len(s.arrs), len(s.svars), len(s.idx), len(s.ptrs))
        s.ind += 1
        for _ in range(n): s.stmt(depth)
        s.ind -= 1
        for l, k in zip((s.scope, s.arrs, s.svars, s.idx, s.ptrs), sv): del l[k:]

    def lval(s):
        c = [v for v in s.scope if not v.ro]
        r = s.r
        if s.arrs and r.random() < .3:
            a = r.choice([a for a in s.arrs if not a[0].startswith('ct')] or [None])
            if a:
                x, t = s.elt(a); return V(x, t)
        return r.choice(c) if c else None

    def assign(s):
        r = s.r
        v = s.lval()
        if not v: return
        if isf(v.t):
            j = r.random()
            if j < .3: s.w('%s %s= %s;' % (v.txt, r.choice('+-*'), s.fe()[0]))
            else: s.w('%s = %s;' % (v.txt, s.fe()[0]))
            return
        j = r.random()
        if j < .55 or v.bits: s.w('%s = %s;' % (v.txt, s.e()[0])); return
        b, sg = T[v.t]
        if j < .85:
            op = r.choice(['+', '-', '*', '&', '|', '^', '<<', '>>', '/', '%'])
            if op in '&|^': s.w('%s %s= %s;' % (v.txt, op, s.e()[0])); return
            if op in ('<<', '>>'):
                pb = max(b, 32)
                if op == '<<' and T[prom(v.t)][1]: op = '>>'
                s.w('%s %s= %s;' % (v.txt, op, r.choice([str(r.randrange(pb)), '(%s & %d)' % (s.e(1)[0], pb - 1)]))); return
            if op in '/%':
                s.w('%s %s= %s;' % (v.txt, op, r.choice([str(r.choice([2, 3, 7, 8, 10, 100])), '((%s & 15) + 1)' % s.e(1)[0]]))); return
            if b >= 32 and sg: s.w('%s %s= (unsigned long)%s;' % (v.txt, op, s.e(1)[0]))
            else:
                x, tx = s.e()
                if T[common(v.t, tx)][1]: x = '(unsigned)(%s)' % x
                s.w('%s %s= %s;' % (v.txt, op, x))
            return
        if b < 32 or not sg: s.w(r.choice(['%s++;', '%s--;', '++%s;', '--%s;']) % v.txt)
        else: s.w('%s = %s;' % (v.txt, s.e()[0]))

    def decl(s):
        r = s.r
        k = r.random()
        if s.floats and k < .3:
            t = r.choice(FT); n = s.uid('d'); s.w('%s %s = %s;' % (t, n, s.fe()[0])); s.scope.append(V(n, t)); return
        if k < .42:
            t = s.ty(); n = s.uid('a'); z = r.choice([2, 4, 8, 16])
            if r.random() < .5: s.w('%s %s[%d] = {%s};' % (t, n, z, ', '.join(s.konst(t) for _ in range(r.randint(1, z)))))
            else: s.w('%s %s[%d];' % (t, n, z)); s.w('for (int q = 0; q < %d; q++) %s[q] = (%s)(q * %d);' % (z, n, t, r.randint(1, 50)))
            s.arrs.append((n, t, z, None)); return
        if s.structs and k < .6:
            st = r.choice(list(s.structs)); n = s.uid('s')
            o = [x for x in s.svars if x[1] == st]
            if o and r.random() < .5: s.w('%s %s = %s;' % (st, n, r.choice(o)[0]))
            else: s.w('%s %s = %s;' % (st, n, s.sinit(st)))
            s.addsv(n, st, '.'); return
        if s.f['ptr'] and k < .75:
            c = [v for v in s.scope if not v.bits and not v.ro and not v.txt.startswith('i_')]
            if c:
                v = r.choice(c); n = s.uid('p')
                s.w('%s *%s = &%s;' % (v.t, n, v.txt)); s.scope.append(V('*' + n, v.t) if 0 else V('(*%s)' % n, v.t))
                s.ptrs.append((n, v.t)); return
        t = s.ty(); n = s.uid('v'); s.w('%s%s %s = %s;' % ('static ' if s.f['stat'] and s.mult == 1 and r.random() < .0 else '', t, n, s.e()[0])); s.scope.append(V(n, t))

    def sinit(s, st):
        r = s.r
        out = []
        for (n, t, b, arr) in s.structs[st]:
            if arr: out.append('{%s}' % ', '.join((s.fk(t) if isf(t) else s.konst(t)) for _ in range(r.randint(1, arr))))
            elif t.startswith('struct'): out.append(s.sinit(t))
            elif isf(t): out.append(s.fk(t))
            elif b: out.append(str(r.randrange(1 << min(b - 1, 30)) if b > 1 else 0))
            else: out.append(s.konst(t))
        return '{%s}' % ', '.join(out[:r.randint(1, len(out))])

    def fields(s, n, st, sep):
        res = []
        for (f, t, b, arr) in s.structs[st]:
            x = n + sep + f
            if t.startswith('struct'): res += s.fields(x, t, '.')
            elif arr: res.append((x, t, b, arr))
            else: res.append((x, t, b, None))
        return res

    def addsv(s, n, st, sep):
        for x, t, b, arr in s.fields(n, st, sep):
            if arr: s.arrs.append((x, t, arr, None))
            else: s.scope.append(V(x, t, b))
        s.svars.append((n if sep == '.' else '(*%s)' % n, st))

    def idiom(s):
        r = s.r; c = [v for v in s.lvs() if not v.ro and not v.bits]
        if not c: return s.assign()
        v = r.choice(c); k = r.randrange(9); n = s.uid('k')
        ba = [a for a in s.arrs if T.get(a[1], (0, 0))[0] == 8 and a[2] >= 8 and not a[3]]
        ar = [a for a in s.arrs if not isf(a[1]) and not a[3]]
        wa = [a for a in ar if not a[0].startswith('ct')]
        if k == 0 and ba:
            a = r.choice(ba)[0]; w = r.choice([2, 4, 8]); o = r.randint(0, 8 - w); idx = list(range(w))
            if r.random() < .5: idx.reverse()
            t = 'unsigned long' if w == 8 else 'unsigned'
            s.w('%s = (%s)(%s);' % (v.txt, v.t, ' | '.join('(%s)(unsigned char)%s[%d] << %d' % (t, a, o + j, 8 * i) for i, j in enumerate(idx)))); return
        if k == 1 and ba:
            a = r.choice(ba)[0]
            if not a.startswith('ct'):
                w = r.choice([2, 4, 8]); rev = r.random() < .5; e, _ = s.e(1)
                s.w('unsigned long %s = (unsigned long)%s;' % (n, e))
                for i in range(w): s.w('%s[%d] = %s >> %d;' % (a, i, n, 8 * (w - 1 - i if rev else i)))
                return
        if k == 2 and ar:
            a = r.choice(ar); s.w('{ const %s *%s = %s, *%se = %s + %d; unsigned long t = 0; while (%s < %se) t = t * %d + *%s++; %s = (%s)t; }' % (a[1], n, a[0], n, a[0], a[2], n, n, r.choice([1, 3, 31, 10]), n, v.txt, v.t)); return
        if k == 3 and wa:
            a = r.choice(wa); s.w('{ %s *%s = %s + %d; do { --%s; *%s = (%s)(*%s %s %d); } while (%s != %s); }' % (a[1], n, a[0], a[2], n, n, a[1], n, r.choice('^&|'), r.randint(0, 200), n, a[0])); return
        if k == 4:
            t = r.choice(['unsigned', 'unsigned long']); b = T[t][0]; q = r.randint(1, b - 1); x, _ = s.e(1)
            s.w('{ %s t = (%s)%s; %s = (%s)((t << %d) | (t >> %d)); }' % (t, t, x, v.txt, v.t, q, b - q)); return
        if k == 5:
            lo, hi = r.choice([(-128, 127), (0, 255), (0, 9), (-32768, 32767)]); t = r.choice(['int', 'long']); x, _ = s.e(1)
            s.w('{ %s t = (%s)%s; %s = (%s)(t < %d ? %d : t > %d ? %d : t); }' % (t, t, x, v.txt, v.t, lo, lo, hi, hi)); return
        if k == 6 and wa:
            a = r.choice(wa); i = s.uid('j')
            s.w('for (int %s = 0, %sb = %d; %s < %sb; %s++, %sb--) { %s t = %s[%s]; %s[%s] = %s[%sb]; %s[%sb] = t; }' % (i, i, a[2] - 1, i, i, i, i, a[1], a[0], i, a[0], i, a[0], i, a[0], i)); return
        if k == 7:
            l = s.uid('L'); x, _ = s.e(1)
            s.w('{ int t = %d; %s:; %s = (%s)((unsigned long)%s * 5 + (unsigned long)%s + t); if (t-- > 0) goto %s; }' % (r.randint(0, 5), l, v.txt, v.t, v.txt, x, l)); return
        if k == 8 and wa:
            a = r.choice(wa); x, _ = s.e(1); s.w('{ int t = 0; %s[t++] = (%s)%s; %s[t++] = %s[0]; %s = (%s)(%s[--t] + t); }' % (a[0], a[1], x, a[0], a[0], v.txt, v.t, a[0])); return
        s.assign()

    def stmt(s, depth):
        r = s.r
        s.cost += s.mult
        k = r.random()
        if s.cost > s.lim: k = .1
        if k < .33:
            if s.cost <= s.lim and r.random() < .3: s.idiom()
            else: s.assign()
            return
        if k < .48: s.decl(); return
        if k < .60 and depth > 0:
            s.w('if (%s) {' % s.cond()); s.block(r.randint(1, 3), depth - 1)
            if r.random() < .5:
                s.w('} else {'); s.block(r.randint(1, 3), depth - 1)
            s.w('}'); return
        if k < .74 and depth > 0 and s.mult <= 100: s.loop(depth); return
        if k < .79 and depth > 0 and s.f['sw']: s.switch(depth); return
        if k < .87:
            fs = [f for f in s.fns if (f.pure or not s.inpure) and s.callok(f) and all(not p.startswith('struct') or any(x[1] == p for x in s.svars) for p in f.params)]
            if fs:
                f = r.choice(fs); c = s.call(f, 1)
                if f.ret.startswith('struct'):
                    o = [x for x in s.svars if x[1] == f.ret]
                    if o and r.random() < .6: s.w('%s = %s;' % (r.choice(o)[0], c)); return
                    n = s.uid('s'); s.w('%s %s = %s;' % (f.ret, n, c)); s.addsv(n, f.ret, '.'); return
                if isf(f.ret):
                    n = s.uid('d'); s.w('%s %s = %s;' % (f.ret, n, c)); s.scope.append(V(n, f.ret)); return
                if s.f['fp'] and r.random() < .3:
                    n = s.uid('fp'); s.w('%s (*%s)(%s) = %s;' % (f.ret, n, ', '.join(f.params) or 'void', f.name)); c = n + c[len(f.name):]
                if r.random() < .3: s.w('H(%s);' % c)
                else: n = s.uid('v'); s.w('%s %s = %s;' % (f.ret, n, c)); s.scope.append(V(n, f.ret))
                return
        if k < .89 and s.svars:
            a = r.choice(s.svars); o = [x for x in s.svars if x[1] == a[1]]
            s.w('%s = %s;' % (a[0], r.choice(o)[0])); return
        if k < .92 and s.f['mem'] and len(s.arrs) > 1:
            a, b = r.choice(s.arrs), r.choice(s.arrs)
            if a[0] != b[0] and not a[0].startswith('ct') and not isf(a[1]) and not isf(b[1]) and '.' not in a[0] + b[0] and '>' not in a[0] + b[0]:
                if not (s.pn and (a[0] in s.pn or b[0] in s.pn)):
                    m = min(a[2] * T[a[1]][0] // 8, b[2] * T[b[1]][0] // 8)
                    s.w('memcpy(%s, %s, %d);' % (a[0], b[0], r.randint(0, m))); return
            if not a[0].startswith('ct') and not isf(a[1]):
                s.w('memset(%s, %d, %d);' % (a[0], r.choice([0, 0, 1, 255, 0x5a]), r.randint(0, a[2] * T[a[1]][0] // 8))); return
        if k < .94 and s.f['va'] and not s.inpure:
            n = r.randint(0, 7); s.w('H(vsum(%d%s));' % (n, ''.join(', (%s)(%s)' % (['int', 'long', 'double'][i % 3], (s.fe(1)[0] if s.floats and i % 3 == 2 else (s.e(1)[0]))) for i in range(n)))); return
        if k < .96 and s.f['pr'] and not s.inpure:
            t = r.choice(['int', 'long', 'unsigned', 'unsigned long'])
            s.w('printf("%s %s\\n", (%s)%s, (int)(%s));' % (r.choice(['%d', '%5d|', '%-6d|', '%x']).replace('d', {'int': 'd', 'long': 'ld', 'unsigned': 'u', 'unsigned long': 'lu'}[t]).replace('x', 'x' if t in ('int', 'unsigned') else 'lx'), '%d', t, '(%s)' % s.e(1)[0], s.e(1)[0])); return
        if k < .98 and s.loopd and depth >= 0:
            s.w('if (%s) %s;' % (s.cond(), r.choice(s.loopd[-1]))); return
        if not s.inpure and r.random() < .5:
            s.w('H(%s);' % s.e()[0]); return
        s.assign()

    def loop(s, depth):
        r = s.r
        n = r.choice([1, 2, 3, 4, 5, 7, 8, 8, 13, 16, 20]); i = s.uid('i_')
        j = r.random()
        hi = 32
        sv = s.mult; s.mult *= n
        if j < .55:
            t = r.choice(['int', 'int', 'int', 'unsigned', 'long', 'unsigned long', 'signed char', 'unsigned char', 'short', 'unsigned short'])
            st = r.choice([1, 1, 1, 2, 3]); h = 'for (%s %s = 0; %s %s %d; %s) {' % (t, i, i, '<' if r.random() < .8 else '<=', n, r.choice([i + '++', '++' + i]) if st == 1 else '%s += %d' % (i, st))
            tail = '}'; s.loopd.append(['break', 'continue'])
            hi = n if '<=' not in h else n + 1
        elif j < .75:
            t = r.choice(['int', 'long', 'signed char', 'short'])
            h = 'for (%s %s = %d; %s >= 0; %s--) {' % (t, i, n - 1, i, i); tail = '}'; s.loopd.append(['break', 'continue'])
            hi = n
        elif j < .88:
            t = 'int'; s.w('int %s = %d;' % (i, n)); h = 'while (%s-- > 0) {' % i; tail = '}'; s.loopd.append(['break', 'continue']); hi = n
        else:
            t = 'unsigned'; s.w('unsigned %s = 0;' % i); h = 'do {'; tail = '} while (++%s < %dU);' % (i, n); s.loopd.append(['break', 'continue']); hi = n
        s.w(h)
        m = [len(x) for x in (s.scope, s.idx)]
        s.scope.append(V(i, t, None, True))
        p = 1
        while p < hi: p *= 2
        s.idx.append((i, hi))
        if r.random() < .5:  # reduction style line
            v = s.lval()
            if v and not isf(v.t) and not v.bits:
                s.ind += 1; x, tx = s.e(); s.w('%s = (%s)((unsigned long)%s %s %s);' % (v.txt, v.t, v.txt, r.choice('+-^*|'), x)); s.ind -= 1
        s.block(r.randint(1, 3), depth - 1)
        s.w(tail)
        del s.scope[m[0]:]; del s.idx[m[1]:]
        s.loopd.pop(); s.mult = sv

    def switch(s, depth):
        r = s.r
        x, t = s.e(1)
        j = r.random()
        if j < .4: x = '(%s & 7)' % x; cs = r.sample(range(8), r.randint(1, 8))
        elif j < .6: x = '(%s %% 5)' % x; cs = r.sample(range(-4, 5) if T[prom(t)][1] else range(5), r.randint(1, 5))
        else:
            bt, sg = T[prom(t)]
            cs = [r.choice([r.randint(-3, 3), r.randint(-200, 200), r.getrandbits(31), 1 << r.randrange(31)]) for _ in range(r.randint(1, 6))]
            if not sg: cs = [abs(c) for c in cs]
            cs = list(dict.fromkeys(cs))
        s.w('switch (%s) {' % x)
        lab = [['case %d:' % c] for c in cs]
        if r.random() < .8: lab.insert(r.randrange(len(lab) + 1), ['default:'])
        s.loopd.append(['break'])
        i = 0
        while i < len(lab):
            s.w(lab[i][0])
            if r.random() < .85:
                s.ind += 1; s.w('{'); s.block(r.randint(1, 2), depth - 1); s.w('}')
                if r.random() < .75: s.w('break;')
                s.ind -= 1
            elif i == len(lab) - 1: s.w('  ;')
            i += 1
        s.loopd.pop(); s.w('}')

    def ret(s, t):
        if t.startswith('struct'):
            o = [x[0] for x in s.svars if x[1] == t]
            return s.r.choice(o)
        if isf(t): return s.fe()[0]
        return s.e()[0]

    def func(s, name, main=False):
        r = s.r
        pure = not main and r.random() < .5
        s.inpure = pure
        s.scope, s.arrs, s.svars, s.idx, s.ptrs, s.loopd, s.pn = [], [], [], [], [], [], []
        s.mult = 1; s.cost = 1; s.lim = 400 if not main else 20000
        tys = [s.ty() for _ in range(r.randint(0, 5 if r.random() < .9 else 9))]
        if s.floats: tys = [r.choice(FT) if r.random() < .3 else t for t in tys]
        if s.structs: tys = [r.choice(list(s.structs)) if r.random() < .15 else t for t in tys]
        ret = s.ty()
        if s.floats and r.random() < .25: ret = r.choice(FT)
        if s.structs and r.random() < .15: ret = r.choice(list(s.structs))
        ps = []
        if not main:
            for t in tys:
                n = s.uid('x'); ps.append('%s %s' % (t, n))
                if t.startswith('struct'): s.addsv(n, t, '.')
                else: s.scope.append(V(n, t))
        if not pure:
            s.scope += s.gv
            s.arrs += s.garr
            for n, st in s.gsv: s.addsv(n, st, '.')
        else: s.arrs += [a for a in s.garr if a[0].startswith('ct')]
        s.w('%s%s %s(%s) {' % ('static ' if not main and r.random() < .7 else '', 'int' if main else ret, name, ', '.join(ps) or 'void'))
        s.ind = 1
        if ret.startswith('struct') and not main:
            n = s.uid('s'); s.w('%s %s = %s;' % (ret, n, s.sinit(ret))); s.addsv(n, ret, '.')
        if s.f['stat'] and not pure and r.random() < .6:
            t = s.ty(); n = s.uid('st'); s.w('static %s %s = %s;' % (t, n, s.konst(t))); s.scope.append(V(n, t))
        if s.f['struct'] and s.f['ptr'] and s.svars and r.random() < .5:
            v = r.choice(s.svars)
            n = s.uid('sp'); s.w('%s *%s = &%s;' % (v[1], n, v[0])); s.addsv(n, v[1], '->')
        s.ind = 0
        s.ind = 1
        for _ in range(s.size if not main else s.size + 3): s.stmt(r.choice([1, 2, 2, 3]))
        if main:
            for v in s.scope:
                s.w('%s(%s);' % ('HF' if isf(v.t) else 'H', v.txt))
            for a in s.arrs:
                if a[0].startswith('ct'): continue
                h = 'HF' if isf(a[1]) else 'H'
                if a[3]: s.w('for (int i = 0; i < %d; i++) for (int j = 0; j < %d; j++) %s(%s[i][j]);' % (a[3][0], a[3][1], h, a[0]))
                else: s.w('for (int i = 0; i < %d; i++) %s(%s[i]);' % (a[2], h, a[0]))
            s.w('printf("%lx\\n", chk);'); s.w('return (int)(chk & 63);')
        else: s.w('return %s;' % s.ret(ret))
        s.ind = 0; s.w('}')
        if not main: s.fns.append(Fn(name, ret, tys, pure, s.cost))

    def prog(s):
        r = s.r
        s.w('#include <stdio.h>\n#include <string.h>\n#include <stdarg.h>')
        s.w('static unsigned long chk = 5381;')
        s.w('static void H(unsigned long v) { chk = (chk ^ v) * 1099511628211UL; chk ^= chk >> 29; }')
        if s.floats:
            s.w('static void HF(double d) { unsigned long u; if (d != d) { H(99); return; } memcpy(&u, &d, 8); H(u); }')
            s.w('#define D2I(d) ((d) > -1e9 && (d) < 1e9 ? (int)(d) : 7)')
        if s.f['va']:
            s.w('static unsigned long vsum(int n, ...) {\n  va_list ap; unsigned long t = 0; va_start(ap, n);\n  for (int i = 0; i < n; i++) {\n    if (i % 3 == 0) t = t * 31 + va_arg(ap, int);\n    else if (i % 3 == 1) t = t * 31 + va_arg(ap, long);\n    else { double d = va_arg(ap, double); t += d > 0.5 ? 3 : 1; }\n  }\n  va_end(ap); return t;\n}')
        if s.f['struct']:
            for i in range(r.randint(1, 3)):
                n = 'struct S%d' % i; fs = []
                for j in range(r.randint(1, 6)):
                    fn = 'f%d' % j; k = r.random()
                    if s.f['bf'] and k < .4:
                        t = r.choice(['int', 'unsigned', 'unsigned', 'int', 'unsigned char', 'unsigned short', 'long', 'unsigned long'])
                        fs.append((fn, t, r.randint(1, min(T[t][0], 40)), None))
                    elif k < .55: fs.append((fn, s.ty(), None, r.choice([2, 4, 8])))
                    elif k < .65 and s.structs: fs.append((fn, r.choice(list(s.structs)), None, None))
                    elif s.floats and k < .75: fs.append((fn, r.choice(FT), None, None))
                    else: fs.append((fn, s.ty(), None, None))
                s.w('%s { %s };' % (n, ' '.join('%s %s%s%s;' % (t, f, ':%d' % b if b else '', '[%d]' % a if a else '') for f, t, b, a in fs)))
                s.structs[n] = fs
        for i in range(r.randint(1, 5)):
            t = s.ty(); n = 'g%d' % i; s.w('%s%s %s = %s;' % (r.choice(['', 'static ', 'static ']), t, n, s.konst(t))); s.gv.append(V(n, t))
        if s.floats: s.w('static double gd = %s;' % s.fk('double')); s.gv.append(V('gd', 'double'))
        for i in range(r.randint(0, 3)):
            t = s.ty(); n = 'ga%d' % i; z = r.choice([4, 8, 16, 32])
            s.w('static %s %s[%d]%s;' % (t, n, z, r.choice(['', ' = {%s}' % ', '.join(s.konst(t) for _ in range(r.randint(1, z)))]))); s.garr.append((n, t, z, None))
        if s.f['twod']:
            t = s.ty(); a, b = r.choice([2, 4]), r.choice([2, 4, 8]); s.w('static %s gm[%d][%d];' % (t, a, b)); s.garr.append(('gm', t, a * b, (a, b)))
        if r.random() < .5:
            t = s.ty(); z = r.choice([8, 16]); s.w('static const %s ct[%d] = {%s};' % (t, z, ', '.join(s.konst(t) for _ in range(z)))); s.garr.append(('ct', t, z, None))
        for st in list(s.structs):
            if r.random() < .6:
                n = 'gs' + st[-1]; s.w('static %s %s = %s;' % (st, n, s.sinit(st))); s.gsv.append((n, st))
        if s.f['rec']:
            t = s.ty(); u = r.choice(['unsigned', 'int'])
            s.scope = [V('x', t), V('acc', 'unsigned long')]; s.arrs, s.svars, s.idx, s.ptrs = [], [], [], []; s.cost = 0; s.lim = 0; s.mult = 1
            k = r.random()
            x = '(%s)(%s)' % (t, s.e(2)[0]); y = s.e(2)[0]
            if k < .5: s.w('static unsigned long rec(int n, %s x, unsigned long acc) {\n  if (n <= 0) return acc + x;\n  acc = acc * 3 + (unsigned long)(%s);\n  return rec(n - 1, %s, acc);\n}' % (t, y, x))
            else: s.w('static unsigned long rec(int n, %s x, unsigned long acc) {\n  if (n <= 0) return acc ^ x;\n  unsigned long a = rec(n - 1, %s, acc + 1);\n  return a * 7 + rec(n - 2, x, a ^ (unsigned long)(%s));\n}' % (t, x, y))
        for i in range(r.randint(0, 5)): s.func('fn%d' % i)
        if s.f['rec']:
            pass
        s.func('main', True)
        if s.f['rec']:
            i = max(j for j, l in enumerate(s.out) if 'printf("%lx' in l)
            s.out.insert(i, '  H(rec(%d, %s, 1UL));' % (r.randint(0, 10), s.gv[0].txt))
        return '\n'.join(s.out) + '\n'


if __name__ == '__main__':
    sys.stdout.write(G(int(sys.argv[1])).prog())
