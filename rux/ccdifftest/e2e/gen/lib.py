import os, subprocess as sp, shutil
D = os.environ.get('FTLC_RUX', '/home/claude/e2e/ftlc/rux/ccdriver/ftlc-rux.sh')
R = os.environ.get('FTLC_REF', '/home/claude/r428/build/stage2')
HOME = '/home/claude/e2e'
ENV = dict(os.environ, RUL_LANG='/home/claude/nhanfu/rul-lang', TMPDIR=HOME + '/tmp', FTLC_RUX_BUILD=os.environ.get('FTLC_RUX_BUILD', HOME + '/build'), FTLC_NOCACHE='1')
UB = ['clang', '-Wno-everything', '-std=gnu17', '-Werror=uninitialized', '-Werror=sometimes-uninitialized', '-Werror=return-type', '-Werror=implicit-function-declaration', '-Werror=int-conversion',
      '-fsanitize=undefined,local-bounds,float-divide-by-zero'.replace(',float-divide-by-zero', ''), '-fsanitize-trap=all', '-O1']

def run(cmd, t=20, **k):
    try:
        p = sp.run(cmd, stdin=sp.DEVNULL, stdout=sp.PIPE, stderr=sp.PIPE, timeout=t, env=ENV, **k)
        return p.returncode, p.stdout, p.stderr
    except sp.TimeoutExpired: return 'timeout', b'', b''

def build(kind, src, out, t=60):
    """kind: rux0 rux1 rux2 ref0 ref1 ref2 ub -> ('ok', (rc, stdout)) | ('refuse', rc, msg)"""
    if kind == 'ub': cmd = UB + [src, '-o', out, '-lm']
    elif kind[:3] == 'rux': cmd = ['sh', D, '-O' + kind[3], src, '-o', out]
    else: cmd = [R, '-O' + kind[3], '-w', '-o', out, src, '-lm']
    try: os.unlink(out)
    except OSError: pass
    rc, o, e = run(cmd, t)
    if rc != 0 or not os.path.exists(out): return ('refuse', rc, (e or o)[:300].decode('latin1'))
    rc, o, e = run([out], 10)
    return ('ok', (rc, o))

def cls(got, want):
    if got[0] == 'refuse': return 'refuse:%s:%s' % (got[1], got[2].strip().split('\n')[0][:60])
    if got == want: return 'same'
    rc = got[1][0]
    if rc == 'timeout': return 'hang'
    if rc < 0 and want[1][0] != rc: return 'crash%d' % rc
    return 'diff'
