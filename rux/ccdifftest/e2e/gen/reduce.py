#!/usr/bin/env python3
"""reduce.py IN.c OUT.c [rux0|rux1] [SECONDS] : text reducer.  Keeps: UB-trap build clean, reference == clang, rux result of the same class of failure."""
import sys, os, re, time, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
s = importlib.util.spec_from_file_location('lib', here + '/lib.py'); lib = importlib.util.module_from_spec(s); s.loader.exec_module(lib)
inp, outp, kind = sys.argv[1], sys.argv[2], sys.argv[3]
LIM = time.time() + float(sys.argv[4] if len(sys.argv) > 4 else 300)
w = '%s/tmp/red%d' % (lib.HOME, os.getpid())
seen = {}
def fail(src):
    open(w + '.c', 'w').write(src)
    x = lib.build(kind, w + '.c', w + '.x')
    if x[0] == 'refuse' and want is not None and lib.cls(x, None) != want: return None
    u = lib.build('ub', w + '.c', w + '.u')
    if u[0] != 'ok' or u[1][0] == 'timeout' or u[1][0] < 0: return None
    c = lib.cls(x, u)
    if c == 'same' or (want is not None and c.split(':')[0] != want.split(':')[0]): return None
    for o in '01':
        if lib.build('ref' + o, w + '.c', w + '.r') != u: return None
    if kind == 'rux1' and base0 and lib.build('rux0', w + '.c', w + '.x') != u: return None
    return c
def ok(src):
    if src in seen: return seen[src]
    if time.time() > LIM: return False
    seen[src] = fail(src) is not None
    return seen[src]
want = None; base0 = False
cur = open(inp).read()
want = fail(cur)
if want is None: print('not failing', inp); sys.exit(1)
if kind == 'rux1':
    base0 = True
    if fail(cur) is None: base0 = False
def save(): open(outp, 'w').write(cur)
def lines_pass():
    global cur
    ch = False
    L = cur.split('\n'); n = max(1, len(L) // 2)
    while n:
        i = 0
        while i < len(L):
            t = L[:i] + L[i + n:]
            if ok('\n'.join(t)): L = t; cur = '\n'.join(L); save(); ch = True
            else: i += n
        n //= 2
    return ch
def blocks_pass():
    global cur
    ch = False; i = 0
    while True:
        L = cur.split('\n')
        if i >= len(L): break
        if L[i].rstrip().endswith('{'):
            d = 0
            for j in range(i, len(L)):
                d += L[j].count('{') - L[j].count('}')
                if j > i and L[j].strip().startswith('} else') and d == 1:
                    pass
                if d == 0: break
            done = False
            for t in (L[:i] + L[j + 1:], L[:i] + L[i + 1:j] + L[j + 1:]):
                if ok('\n'.join(t)): cur = '\n'.join(t); save(); ch = done = True; break
            if done: continue
            for j in range(i + 1, len(L)):  # drop else part / then part
                if L[j].strip().startswith('} else'):
                    d = 1; k = j + 1
                    while k < len(L):
                        d += L[k].count('{') - L[k].count('}')
                        if d == 0: break
                        k += 1
                    for t in (L[:j] + L[k:], L[:i] + L[i + 1:j] + L[k + 1:], L[:i] + L[j + 1:k] + L[k + 1:]):
                        if ok('\n'.join(t)): cur = '\n'.join(t); save(); ch = True; break
                    break
        i += 1
    return ch
def groups(t):
    st = []; res = []
    for i, c in enumerate(t):
        if c in '([{': st.append(i)
        elif c in ')]}' and st: res.append((st.pop(), i + 1))
    return sorted(res, key=lambda x: x[0] - x[1])
def expr_pass():
    global cur
    ch = False; i = 0
    while i < len(cur.split('\n')):
        again = True
        while again and time.time() < LIM:
            again = False
            L = cur.split('\n'); l = L[i]
            c = []
            gs = groups(l)
            for a, b in gs:
                inner = [l[x:y] for x, y in gs if a < x and y < b and l[x] == '(']
                c += [l[:a] + r + l[b:] for r in ['', '0', '1'] + inner[:6]]
                g = l[a:b]
                if ',' in g: 
                    parts = g[1:-1].split(',')
                    c += [l[:a + 1] + ','.join(parts[:k] + parts[k + 1:]) + l[b - 1:] for k in range(len(parts))]
                if g[0] == '(' : c.append(l[:a] + g[1:-1] + l[b:])
            for m in re.finditer(r'\s*(<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^<>?:])=?\s*(\w[\w.]*|\([^()]*\))', l): c.append(l[:m.start()] + l[m.end():])
            for m in re.finditer(r'(\w[\w.]*|\([^()]*\))\s*(<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^<>?:,])\s+', l): c.append(l[:m.start()] + l[m.end():])
            for m in re.finditer(r'\b(0x[0-9a-f]+|\d+)(UL|U|L)?\b', l):
                for r in ('0', '1', '2', m.group(1)):
                    if len(r) < len(m.group(0)) or (len(r) == len(m.group(0)) and r < m.group(0)): c.append(l[:m.start()] + r + l[m.end():])
            for m in re.finditer(r'\b(static|const|unsigned|long|short|signed|char)\s+', l): c.append(l[:m.start()] + l[m.end():])
            for m in re.finditer(r'\b(unsigned long|unsigned char|unsigned short|signed char|long|short|unsigned|float|double)\b', l): c.append(l[:m.start()] + 'int' + l[m.end():])
            for m in re.finditer(r'[A-Za-z_][\w.]*(\[[^\]]*\])?', l):
                if m.group(0) not in ('int', 'long', 'return', 'if', 'for', 'while', 'case'): c += [l[:m.start()] + r + l[m.end():] for r in '01']
            c.sort(key=len)
            for x in c:
                if x != l and len(x) <= len(l) + 0 and ok('\n'.join(L[:i] + [x] + L[i + 1:])):
                    cur = '\n'.join(L[:i] + [x] + L[i + 1:]); save(); again = ch = True; break
        i += 1
    return ch
save()
while time.time() < LIM:
    a = lines_pass(); b = blocks_pass(); a2 = lines_pass() if b else False; c = expr_pass()
    if not (a or b or a2 or c): break
print(inp, want, len(cur), 'timeout' if time.time() > LIM else 'done')
