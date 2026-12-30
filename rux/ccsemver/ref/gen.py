# Seeded random cases for ccsemver: python3 -I gen.py SEED COUNT > cases.txt
# Each line is V<TAB>VERSION or C<TAB>A<TAB>B. Versions are built from the grammar of semver.org (core, pre-release,
# build metadata) and then mutated: bad characters, leading zeros, extra dots, dashes and pluses, empty parts, long
# strings, and bytes outside ASCII. Tabs and newlines never appear inside a version.
import random
import sys

ALNUM = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-"
JUNK = "_ .+/\\:*\x01\x7f\xe9\xc3\xa9"


def ident(r, numeric_ok):
    if numeric_ok and r.random() < 0.4:
        n = r.choice([0, 1, 9, 10, 99, 100, 123, 65535, 4294967296, 18446744073709551615])
        s = str(n) if r.random() < 0.97 else "0" + str(n)
        if r.random() < 0.1:
            s = r.choice("123456789") + "".join(r.choice("0123456789") for _ in range(r.randint(0, 24)))
        return s
    n = r.randint(1, 6)
    s = "".join(r.choice(ALNUM) for _ in range(n))
    if r.random() < 0.15:
        s = s.replace("-", "")
    return s or "a"


def core_part(r):
    # a numeric identifier without leading zeros, as the core of a version needs
    n = r.choice([0, 1, 2, 9, 10, 99, 100, 123, 65535, 4294967296, 18446744073709551615])
    if r.random() < 0.1:
        return r.choice("123456789") + "".join(r.choice("0123456789") for _ in range(r.randint(0, 24)))
    if r.random() < 0.03:
        return "0" + str(n)
    return str(n)


def version(r):
    core = ".".join(core_part(r) for _ in range(3))
    v = core
    if r.random() < 0.5:
        v += "-" + ".".join(ident(r, True) for _ in range(r.randint(1, 3)))
    if r.random() < 0.3:
        v += "+" + ".".join(ident(r, False) for _ in range(r.randint(1, 2)))
    return v


def mutate(r, v):
    k = r.randint(0, 9)
    p = r.randint(0, len(v))
    if k == 0:
        return v[:p] + r.choice(JUNK) + v[p:]
    if k == 1:
        return v[:p] + "." + v[p:]
    if k == 2:
        return v[:p] + "-" + v[p:]
    if k == 3:
        return v[:p] + "+" + v[p:]
    if k == 4:
        return v[:p] + v[p + 1:]
    if k == 5:
        return ""
    if k == 6:
        return v + "x" * r.randint(30, 60)
    if k == 7:
        return v.replace(".", "..", 1)
    if k == 8:
        return "0" + v
    return v[:p]


def field(r):
    v = version(r)
    if r.random() < 0.15:
        v = mutate(r, v)
        if r.random() < 0.2:
            v = mutate(r, v)
    if r.random() < 0.02:
        v = "".join(r.choice(ALNUM) for _ in range(r.randint(41, 200)))
    return v.replace("\t", "").replace("\n", "")


def main():
    seed = int(sys.argv[1])
    count = int(sys.argv[2])
    r = random.Random(seed)
    out = []
    for _ in range(count):
        if r.random() < 0.4:
            out.append("V\t" + field(r))
        elif r.random() < 0.3:
            # equal or build-metadata-only differences: compare gives 0 on these
            a = version(r)
            b = a.split("+")[0]
            if r.random() < 0.5:
                b += "+" + ".".join(ident(r, False) for _ in range(r.randint(1, 3)))
            out.append("C\t" + a + "\t" + (b if r.random() < 0.8 else a))
        else:
            out.append("C\t" + field(r) + "\t" + field(r))
    sys.stdout.buffer.write(("\n".join(out) + "\n").encode("latin-1"))


main()
