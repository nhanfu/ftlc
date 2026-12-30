#!/usr/bin/env python3
"""minimise.py CHECK FTLC PP SRC KIND OUT

Shrink SRC (a .c or .cpp file) to a smaller file that check.sh still reports as `DIFF <name> KIND`, and write it to OUT.
Passes: remove runs of lines (halving chunk sizes), then remove single characters, repeated until nothing shrinks.
Candidates are written under a temporary directory next to the scratch files (TMPDIR), so the source tree is untouched.
"""
import atexit, os, shutil, subprocess, sys, tempfile

def still_diff(check, ftlc, pp, work, name, data, kind):
    path = os.path.join(work, name)
    with open(path, 'wb') as f:
        f.write(data)
    r = subprocess.run([check, ftlc, pp, path], capture_output=True, timeout=300)
    want = 'DIFF %s %s' % (name, kind)
    return any(line.startswith(want) for line in r.stdout.decode('utf-8', 'replace').splitlines())

def shrink(check, ftlc, pp, work, name, data, kind):
    def ok(d):
        return still_diff(check, ftlc, pp, work, name, d, kind)
    # line chunks
    while True:
        lines = data.splitlines(keepends=True)
        n = len(lines)
        changed = False
        chunk = max(1, n // 2)
        while chunk >= 1:
            i = 0
            while i < len(lines):
                cand_lines = lines[:i] + lines[i + chunk:]
                cand = b''.join(cand_lines)
                if cand != data and ok(cand):
                    lines = cand_lines
                    data = cand
                    changed = True
                else:
                    i += chunk
            chunk //= 2
        # characters
        i = 0
        while i < len(data):
            cand = data[:i] + data[i + 1:]
            if ok(cand):
                data = cand
                changed = True
            else:
                i += 1
        if not changed:
            return data

def main():
    check, ftlc, pp, src, kind, out = sys.argv[1:7]
    with open(src, 'rb') as f:
        data = f.read()
    name = os.path.basename(src)
    work = tmp_dir()
    if not still_diff(check, ftlc, pp, work, name, data, kind):
        sys.exit('not a difference: %s %s' % (name, kind))
    small = shrink(check, ftlc, pp, work, name, data, kind)
    with open(out, 'wb') as f:
        f.write(small)
    print('%s: %d -> %d bytes' % (name, len(data), len(small)))

_TMP = None
def tmp_dir():
    global _TMP
    if _TMP is None:
        base = os.environ.get('TMPDIR') or tempfile.gettempdir()
        _TMP = tempfile.mkdtemp(prefix='min-', dir=base)
        atexit.register(shutil.rmtree, _TMP, True)
        os.symlink(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hand', 'inc'), os.path.join(_TMP, 'inc'))
    return _TMP

if __name__ == '__main__':
    main()
