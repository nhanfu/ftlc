#!/usr/bin/env python3
"""Random inputs for ccdwarf, compared with the reference.

usage: fuzz.py PORT REFERENCE COUNT [SEED]

Even numbers are well-formed inputs, with values at the edges of the encodings; odd numbers are such inputs with one
damage. The port and the reference must end with the same status, and with the same sections when it is 0. An input
that differs is kept in $TMPDIR (or /tmp).
"""
import os
import random
import subprocess
import sys
import tempfile

U32 = [0, 1, 63, 64, 127, 128, 255, 256, 65535, 65536, 0x7FFFFFFF, 0x80000000, 0xF0000000, 0xF0000001, 0xFFFFFFFF]
S32 = [0, 1, -1, 7, 8, 63, 64, -64, -65, 127, 128, 8191, 8192, -8192, -8193, 2147483647, -2147483647, -2147483648]
FRAME = [v for v in S32 if abs(v) <= 1 << 30] + [1 << 30, -(1 << 30)]
S16 = [0, -8, -16, -24, -1, -7, 8, 7, 15, -32768, 32767, -1024, -1032]
BIG = [0, 1, 4194304, 5368709120, 999999999999999999]
TEXTS = [b"", b"a", b"int", b"f@12", b"f@12g@3", b"@", b"x@", b"@@7y", b"a@b", b"9@9@", b"T<a, b>", b"l\\tm\\nn\\\\o",
         b"z\\0z", b"\xc3\xa9t\xc3\xa9", b"\xff", b"@1\\t2", b"basic_string", b"s" * 200]
PATHS = [b"", b"a.c", b"b.c", b"dir/a.c", b"<input>", b"<command line>", b"a.c ", b"x\\\\y.h", b"\xc3\xa9.h", b"p" * 130]


def make(rng):
    pick = rng.choice

    def u32():
        return pick(U32) if rng.random() < 0.4 else rng.randrange(0, pick([4, 300, 70000, 1 << 32]))

    def join(*v):
        return b"\t".join(x if isinstance(x, bytes) else str(int(x)).encode() for x in v)

    def flag(p=0.5):
        return rng.random() < p

    out = [join(b"img", pick(BIG), pick(BIG), flag()), join(b"cwd", pick(PATHS))]
    if flag(0.8):
        out.append(join(b"input", pick(PATHS)))
    if flag(0.7):
        out.append(join(b"file", pick(PATHS)))
    lines = sorted(rng.randrange(0, 400) for _ in range(rng.randrange(0, 8)))
    if flag(0.1):
        lines += sorted(v for v in U32 if v > 400)
    for v in lines:
        out.append(join(b"map", v, pick([1, 1, rng.randrange(0, 300), u32()]), pick(PATHS)))
    marks = sorted(rng.randrange(0, 400) for _ in range(rng.randrange(0, 6)))
    if flag(0.1):
        marks += sorted(v for v in U32 if v > 400)
    for v in marks:
        out.append(join(b"mark", v, pick([0, -3, 64, -500, 1000, 5000000000, -999999999999999999]),
                        pick([b""] + PATHS)))
    for _ in range(rng.randrange(0, 3)):
        out.append(join(b"foreign", u32(), pick(PATHS)))
    ntypes = rng.randrange(0, 12)

    def ty():
        return -1 if not ntypes or flag(0.2) else rng.randrange(0, ntypes)

    for _ in range(ntypes):
        lib = flag(0.3)
        kind = 3 if lib else rng.randrange(0, 7)
        out.append(join(b"type", kind, rng.randrange(0, 256), 24 if lib else u32(), ty(),
                        pick([-1, 0, 1, 23, 65536, 5000000000, 999999999999999999, -999999999999999999]), lib,
                        pick(TEXTS)))
        for _ in range(3 if lib and flag(0.9) else rng.randrange(0, 5)):
            out.append(join(b"mem", ty(), u32(), pick([0, 0, 1, 7, 255]), rng.randrange(0, 256), flag(0.2), pick(TEXTS)))
    for _ in range(rng.randrange(0, 5)):
        start = pick([0, 16, rng.randrange(0, 1 << 20), u32()])
        end = pick([start, max(start - 5, 0), start + 1, start + 300, start + 70000, u32()]) & 0xFFFFFFFF
        entry = pick([start, start, start + 1 & 0xFFFFFFFF, u32()])
        has = flag(0.9)
        row = [b"fn", start, entry, end, flag(0.7), flag(0.2)]
        if has:
            row += [pick([0, rng.randrange(1, 450), rng.randrange(1, 450), u32()]), flag(), pick(TEXTS)]
        out.append(join(*row))
        body = []
        at = start
        nv = rng.randrange(0, 6)
        if has:
            for _ in range(pick([0, 1, 3, 12])):
                body.append(join(b"ln", at if flag(0.95) else u32(), pick([0, u32()]) if flag(0.1) else
                                 rng.randrange(1, 450) + (0x80000000 if flag(0.2) else 0)))
                at = at + pick([0, 1, 5, 130, 20000]) & 0xFFFFFFFF
            for _ in range(nv):
                name = pick(TEXTS)
                body.append(join(b"var", ty(), pick([0, 0, 0, 16, 64, 1 << 30, -4, 1]), pick(S32), flag(), flag(0.3),
                                 flag(0.8) if name else flag(0.2), name))
        for _ in range(pick([nv, nv, nv, rng.randrange(0, 7)])):
            body.append(join(b"vo", b"-" if flag(0.2) else pick(FRAME)))
        at = start
        for _ in range(pick([0, 1, 4, 10])):
            body.append(join(b"cf", at if flag(0.95) else u32(), pick([8, 16, 24, pick(S32)]), pick([7, 7, 6, 255]),
                             pick([0, 1, 2, 3, 6, 255])))
            at = at + pick([0, 1, 63, 64, 255, 256, 65535, 65536]) & 0xFFFFFFFF
        for _ in range(rng.randrange(0, 5)):
            body.append(join(b"sv", pick([6, 3, 12, 15, 63, 64, 200, 255]), pick(S16)))
        if flag(0.5):
            rng.shuffle(body)
        out += body
    nglob = rng.randrange(0, 5)
    known = rng.randrange(0, nglob + 1)
    for g in range(nglob):
        out.append(join(b"glob", pick(BIG) if g < known else b"-", pick(TEXTS)))
    for _ in range(rng.randrange(0, 4) if nglob else 0):
        out.append(join(b"dbg", rng.randrange(0, nglob), ty()))
    return [b"ftlc-dwarf-in\t1"] + out


def damage(rng, rows):
    rows = list(rows)
    k = rng.randrange(0, len(rows))
    what = rng.randrange(0, 9)
    if what == 0:
        del rows[k]
    elif what == 1:
        rows.insert(rng.randrange(0, len(rows) + 1), rows[k])
    elif what == 2:
        rows[k] += b"\t0"
    elif what == 3:
        rows[k] = rows[k].rsplit(b"\t", 1)[0]
    elif what == 4:
        j = rng.randrange(0, len(rows))
        rows[k], rows[j] = rows[j], rows[k]
    elif what == 5:
        f = rows[k].split(b"\t")
        f[rng.randrange(0, len(f))] = rng.choice([b"-", b"-1", b"", b"2", b"12", b"256", b"4294967296", b"-2147483649",
                                                  b"1000000000000000000", b"+1", b"1x", b"\\", b"\\q", b"\\0", b"007"])
        rows[k] = b"\t".join(f)
    elif what == 6:
        rows.insert(k, rng.choice([b"", b"#", b"lines\t1\t2", b"foreigns\t1\ta", b"var", b"type"]))
    else:
        data = bytearray(b"\n".join(rows))
        data[rng.randrange(0, len(data))] = rng.choice(b"\0\t\n\\-0129azAZ\xff")
        return bytes(data) + (b"\n" if what == 7 or rng.random() < 0.9 else b"")
    return b"\n".join(rows) + b"\n"


def main():
    port, ref, count = sys.argv[1], sys.argv[2], int(sys.argv[3])
    seed = int(sys.argv[4]) if len(sys.argv) > 4 else 1
    tally = {}
    failed = 0
    with tempfile.TemporaryDirectory() as tmp:
        path, out = os.path.join(tmp, "in"), os.path.join(tmp, "out")
        for n in range(count):
            rng = random.Random(seed * 1000003 + n)
            rows = make(rng)
            data = damage(rng, rows) if n % 2 else b"\n".join(rows) + b"\n"
            with open(path, "wb") as f:
                f.write(data)
            if os.path.exists(out):
                os.remove(out)
            with open(path, "rb") as f:
                a = subprocess.run([port], stdin=f, capture_output=True, timeout=60)
            b = subprocess.run([ref, path, out], capture_output=True, timeout=60)
            want = b""
            if b.returncode == 0:
                with open(out, "rb") as f:
                    want = f.read()
            tally[b.returncode] = tally.get(b.returncode, 0) + 1
            if a.returncode != b.returncode or a.stdout != want or (n % 2 == 0 and b.returncode != 0):
                failed += 1
                keep = os.path.join(os.environ.get("TMPDIR", "/tmp"), "ccdwarf-fuzz-%d-%d.in" % (seed, n))
                with open(keep, "wb") as f:
                    f.write(data)
                print("DIFFERENT (status %d, reference %d) %s" % (a.returncode, b.returncode, keep))
                print("  port:", a.stderr.decode("latin-1").strip(), "| reference:", b.stderr.decode("latin-1").strip())
    print("fuzz: %d inputs, %d different; by status of the reference: %s" % (count, failed, dict(sorted(tally.items()))))
    return 1 if failed else 0


sys.exit(main())
