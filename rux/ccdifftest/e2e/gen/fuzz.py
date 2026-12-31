#!/usr/bin/env python3
"""fuzz.py FIRST COUNT WORKERS SECONDS : generate, compile with both compilers, compare.  Appends to run/log.txt, keeps failures in run/fail/"""
import sys, os, time, importlib.util
from multiprocessing import Pool
here = os.path.dirname(os.path.abspath(__file__))
def load(n):
    s = importlib.util.spec_from_file_location(n, here + '/' + n + '.py'); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
gen, lib = load('gen'), load('lib')
RUN = lib.HOME + '/run'
T0 = time.time()
LIM = float(sys.argv[4])
def one(seed):
    if time.time() - T0 > LIM: return None
    w = '%s/w%d' % (RUN, os.getpid()); src = w + '.c'
    open(src, 'w').write(gen.G(seed).prog())
    ub = lib.build('ub', src, w + '.u')
    if ub[0] != 'ok' or ub[1][0] == 'timeout' or ub[1][0] < 0: return '%d BADGEN %s' % (seed, ub[1])
    if not os.path.exists(lib.R): ref = ub; tag = 'clang'
    else:
        ref = lib.build('ref%d' % (seed % 3), src, w + '.r'); tag = 'ref'
        if ref != ub:
            os.system('mkdir -p %s/reffail; cp %s %s/reffail/%d.c' % (RUN, src, RUN, seed)); return '%d REFBUG O%d %s' % (seed, seed % 3, lib.cls(ref, ub))
    a = lib.cls(lib.build('rux0', src, w + '.0'), ref); b = lib.cls(lib.build('rux1', src, w + '.1'), ref)
    c = lib.cls(lib.build('rux2', src, w + '.2'), ref) if seed % 10 == 0 else b
    if a == b == c == 'same': return '%d ok %s' % (seed, tag)
    os.system('mkdir -p %s/fail; cp %s %s/fail/%d.c' % (RUN, src, RUN, seed))
    return '%d FAIL %d O0=%s O1=%s%s' % (seed, os.path.getsize(src), a, b, '' if b == c else ' O2=' + c)
if __name__ == '__main__':
    a, n, wk = map(int, sys.argv[1:4])
    with Pool(wk) as p, open(RUN + '/log.txt', 'a') as f:
        for x in p.imap_unordered(one, range(a, a + n), 4):
            if x is None: continue
            f.write(x + '\n'); f.flush()
