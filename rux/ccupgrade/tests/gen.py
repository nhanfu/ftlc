# gen.py SEED COUNT DIR: random inputs for check.sh: DIR/N.arg, DIR/N.latest and DIR/N.sums for N in 0..COUNT-1
import random, sys
r = random.Random(int(sys.argv[1]))
ids = ["0", "1", "5", "6", "9", "10", "05", "00", "a", "rc", "rc1", "alpha", "beta-2", "-", "X", "", "4", "55"]

def version():
    v = ".".join(r.choice(["0", "0", "5", "5", "4", "6", "1", "10", "05", "x"][:r.choice([7, 8, 8, 8, 10])])
                 for _ in range(r.choice([3, 3, 3, 3, 3, 3, 3, 2, 4])))
    if r.random() < .3:
        v = "0.5.5"
    if r.random() < .5:
        v += "-" + ".".join(r.choice(ids[:14] if r.random() < .8 else ids) for _ in range(r.randint(1, 3)))
    if r.random() < .1:
        v += "+" + r.choice(ids)
    if r.random() < .05:
        v += "." + "1" * r.randint(25, 40)
    if r.random() < .05:
        k = r.randrange(len(v))
        v = v[:k] + r.choice([" ", "\t", "\u00e9", "_", "/", "~", ":"]) + v[k:]
    return v

def hexes(n=64):
    return "".join(r.choice("0123456789abcdef") for _ in range(n))

def line():
    k = r.random()
    h, sep, name = hexes(), "  ", r.choice(["ftlc-x64-linux", "ftlc-x64-linux", "ftlc-a64-linux", "ftlc-a64-macos"])
    if k < .1:
        h = hexes(r.choice([63, 65, 0]))
    elif k < .2:
        h = h[:10] + r.choice("ABgG -") + h[11:]
    elif k < .3:
        sep = r.choice([" ", " *", "\t ", "   ", ""])
    elif k < .4:
        name += r.choice(["\r", " ", "x", ".gz", "\0"])
    elif k < .45:
        return ""
    return h + sep + name

for n in range(int(sys.argv[2])):
    def put(ext, s):
        with open(f"{sys.argv[3]}/{n}.{ext}", "wb") as f:
            f.write(s.encode())
    put("arg", version())
    put("latest", version() + r.choice(["\n"] * 8 + ["", "\r\n", "\n\n", "\0", " \n"]))
    put("sums", "\n".join(line() for _ in range(r.randint(0, 4))) + r.choice(["\n", "\n", ""]))
