# Writes tests/s5/random.in: seeded random cases that FTLC accepts (a format with matching braces and arguments).
# usage: python3 ref/gen_random.py > tests/s5/random.in   (the expected output comes from the reference harness)
import random

rng = random.Random(20260630)
CHARS = [b"a", b"Z", b" ", b"-", b"+", b"0", b"~", b"\\\\", b"\\t", b"\\n", b"\\x01", b"\\x7f", b"\\xff", b"\\x20",
         b"%", b"}", b"{", b"x"]
# literal chunks never hold a brace: a brace is written as {{ or }} or as {}
def literal():
    out = b""
    for _ in range(rng.randint(0, 4)):
        c = rng.choice(CHARS)
        if c in (b"{", b"}", b"%"):
            c = b"a"
        out += c
    return out

def num(kind):
    lo, hi = {"i": (-2**31, 2**31 - 1), "u": (0, 2**32 - 1), "l": (-2**63, 2**63 - 1), "L": (0, 2**64 - 1),
              "c": (-128, 127)}[kind]
    v = rng.choice([lo, hi, 0, -1 if lo < 0 else 1, rng.randint(lo, hi), rng.randint(max(lo, -1000), min(hi, 1000))])
    return str(v).encode()

TOKENS = [b"a", b"x", b" ", b"\\\\", b"\\t", b"\\n", b"\\x00", b"\\xff"]  # escapes whole

def text():
    return b"".join(rng.choice(TOKENS) for _ in range(rng.randint(0, 6)))

out = []
for _ in range(1500):
    fmt = b""
    args = []
    for _ in range(rng.randint(0, 5)):
        fmt += literal()
        r = rng.random()
        if r < 0.1:
            fmt += b"{{"
        elif r < 0.15:
            fmt += b"}}"
        else:
            fmt += b"{}"
            kind = rng.choice(["i", "u", "l", "L", "c", "s", "p", "n"])
            if kind == "n":
                args.append(b"n")
            elif kind == "s":
                args.append(b"s:" + text())
            elif kind == "p":
                args.append(b"p:" + text())
            else:
                args.append(kind.encode() + b":" + num(kind))
    fmt += literal()
    out.append(b"\t".join([fmt] + args))
import sys
sys.stdout.buffer.write(b"\n".join(out) + b"\n")
