#!/usr/bin/env python3
"""The tests of cccache.rux. usage: run.py CCCACHE CACHE_REF FTLC_BINARY SCRATCH_DIR

Every check compares cccache with FTLC: with the harness ref/cache_ref.cpp (FTLC's own functions) or with the ftlc
binary itself. Commands that change a cache run on two copies, whose trees must be equal afterwards.
"""
import os, random, shutil, stat, struct, subprocess, sys, time

rux, ref, ftlc, top = [os.path.abspath(a) for a in sys.argv[1:5]]
rnd = random.Random(20261231)
passed, failed = 0, 0
group_counts = {}
group = ""
clean = {k: v for k, v in os.environ.items() if not k.startswith("FTLC_") and k not in ("XDG_CACHE_HOME", "SOURCE_DATE_EPOCH")}


def check(name, good, detail=""):
    global passed, failed
    c = group_counts.setdefault(group, [0, 0])
    if good:
        passed += 1
        c[0] += 1
    else:
        failed += 1
        c[1] += 1
        print("FAIL %s: %s %s" % (group, name, detail[:1500]))


def run(exe, args, data=b"", env=None, cwd=None):
    e = dict(clean)
    e.update(env or {})
    p = subprocess.run([exe] + list(args), input=data, env=e, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=300)
    return p.returncode, p.stdout, p.stderr


def both(name, args, data=b"", env=None, cwd=None, expect=None):
    a = run(ref, args, data, env, cwd)
    b = run(rux, args, data, env, cwd)
    check(name, a == b and (expect is None or a[0] == expect), "ref %r rux %r" % (a, b))
    return a


def mum(x, y):
    r = x * y
    return (r & M) ^ (r >> 64)


M = (1 << 64) - 1


def hash128(b):
    """hash.h again, to seal malformed bodies: a third implementation"""
    k0, k1, k2, k3 = 0xa0761d6478bd642f, 0xe7037ed1a0b428db, 0x8ebc6af09c88c6e3, 0x589965cc75374cc3
    a, c = 0x243f6a8885a308d3, 0x13198a2e03707344
    n = len(b)
    end = n - n % 16
    for i in range(0, end, 16):
        x, y = struct.unpack_from("<QQ", b, i)
        s, t = a ^ x, c ^ y
        r = s * t
        a = ((r & M) + ((t << 23 | t >> 41) & M)) & M
        c = ((r >> 64) + ((s << 37 | s >> 27) & M)) & M
    x, y = struct.unpack("<QQ", (b[end:] + bytes(16))[:16])
    a, c = mum(a ^ x ^ k2, y ^ n ^ k3), mum(c ^ y ^ k0, x ^ (n << 1 & M) ^ k1)
    lo = mum(a ^ k1, c ^ k2)
    return lo, mum(c ^ k3, a ^ lo ^ k0)


def seal(b):
    return b + struct.pack("<QQ", *hash128(b))


def u64(v):
    return struct.pack("<Q", v & M)


def field(b):
    return u64(len(b)) + b


def q(b):
    if isinstance(b, str):
        b = b.encode()
    return '"' + "".join("\\" + chr(c) if c in (34, 92) else chr(c) if 32 <= c < 127 else "\\x%02x" % c for c in b) + '"'


def junk(n):
    return bytes(rnd.randrange(256) for _ in range(n))


def size():
    return rnd.choice([0, 0, 1, 7, 8, 9, 15, 16, 17, 31, 40, 100, 1000])


def rkey():
    return "%032x" % rnd.getrandbits(128)


def fresh(name):
    p = os.path.join(top, name)
    shutil.rmtree(p, ignore_errors=True)
    os.makedirs(p)
    return p


def tree(root, recent=False):
    """every entry: the path, type, mode, bytes; with recent, whether it was written in the last hour"""
    out = []
    now = time.time()
    if not os.path.lexists(root):
        return ["absent"]
    for d, subs, files in os.walk(root):
        for n in subs + files:
            p = os.path.join(d, n)
            s = os.lstat(p)
            e = [os.path.relpath(p, root), stat.filemode(s.st_mode)]
            if stat.S_ISREG(s.st_mode):
                e.append(open(p, "rb").read())
            elif stat.S_ISLNK(s.st_mode):
                e.append(os.readlink(p))
            if recent and not stat.S_ISDIR(s.st_mode):
                e.append(s.st_mtime > now - 3600)
            out.append(tuple(e))
    return sorted(out, key=lambda e: e[0])


class Twins:
    """two copies of a cache directory, one for each program"""

    def __init__(self, name, **env):
        self.base = fresh(name)
        self.dirs = [os.path.join(self.base, x) for x in ("ref", "rux")]
        self.env = env

    def step(self, name, args, data=b"", cwd=None, recent=False):
        rs = []
        for exe, d in zip((ref, rux), self.dirs):
            rs.append(run(exe, args, data, dict(self.env, FTLC_CACHE_DIR=d), cwd))
        ts = [tree(d, recent) for d in self.dirs]
        check(name, rs[0] == rs[1] and ts[0] == ts[1], "ref %r rux %r trees %s\n%s\n%s" % (
            rs[0], rs[1], "same" if ts[0] == ts[1] else "differ", [e[:2] for e in ts[0]], [e[:2] for e in ts[1]]))
        return rs[0]

    def each(self, f):
        for d in self.dirs:
            f(d)


def write(p, b, mtime=None):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "wb") as f:
        f.write(b)
    if mtime is not None:
        os.utime(p, ns=(mtime, mtime))


# ---------------------------------------------------------------- the file formats

def result_records():
    lines = ["err " + q(junk(size())), "plugin_dir " + q(junk(size())), "emitters %d" % rnd.randrange(2)]
    for _ in range(rnd.randrange(5)):
        kind = rnd.choice([b"x", b"f", b"p", b"?", bytes([rnd.randrange(256)])])
        lines.append("output %s %s %s %s" % (q(kind), q(junk(size())), q(junk(size() * 3)), q(junk(size()))))
    return ("\n".join(lines) + "\n").encode()


def dep_line():
    return "dep %s %s %s" % (q(rnd.choice([b"R", b"R", b"P", b"D", b"C", bytes([rnd.randrange(256)])])), q(junk(size())),
                             q(rnd.choice([junk(size()), b"abc@1:2:3", b"@", b"a@b@c"])))


def manifest_records():
    lines = []
    for _ in range(rnd.randrange(6)):
        lines += [dep_line() for _ in range(rnd.randrange(6))] + ["candidate " + rkey()]
    return ("\n".join(lines) + "\n").encode()


def pack_records():
    lines = ["func %s %s %s" % (q(rnd.choice([junk(16), b"same", b"a"])), q(junk(size())), q(junk(size())))
             for _ in range(rnd.randrange(8))]
    return ("\n".join(lines) + "\n").encode()


def formats():
    kinds = [("result", result_records), ("manifest", manifest_records), ("pack", pack_records)]
    for n in range(300):
        what, make = kinds[n % 3]
        rec = make()
        _, data, _ = both("encode %s %d" % (what, n), ["encode-" + what], rec, expect=0)
        both("decode %s %d" % (what, n), ["decode-" + what], data, expect=0)
        cut = rnd.randrange(len(data))
        both("cut %s %d" % (what, n), ["decode-" + what], data[:cut], expect=1)
        flip = bytearray(data)
        flip[rnd.randrange(len(flip))] ^= 1 << rnd.randrange(8)
        both("flip %s %d" % (what, n), ["decode-" + what], bytes(flip), expect=1)
        # malformed bodies under a right seal
        body = bytearray(data[:-16])
        for _ in range(rnd.randrange(1, 4)):
            r = rnd.randrange(4)
            if r == 0 and len(body) > 8:
                del body[rnd.randrange(8, len(body) + 1):]
            elif r == 1:
                body += junk(rnd.randrange(1, 20))
            elif len(body) >= 16:
                at = rnd.randrange(8, len(body) - 7)
                at -= (at % 8) if r == 2 else 0
                body[at:at + 8] = u64(rnd.choice([0, 1, 2, 3, 255, len(body), 1 << 32, 1 << 63, M]))
        both("sealed %s %d" % (what, n), ["decode-" + what], seal(bytes(body)))
        key = rkey()
        both("result-key %d" % n, ["result-key", key], "\n".join(dep_line() for _ in range(rnd.randrange(9))).encode(), expect=0)
    one = lambda b: seal(b"FTLC-R1\n" + b)
    both("emitters 2", ["decode-result"], one(field(b"") + field(b"") + u64(2) + u64(0)), expect=0)
    both("kind of two bytes", ["decode-result"], one(field(b"") * 2 + u64(1) + u64(1) + field(b"xy") + field(b"p") + field(b"b") + field(b"")), expect=0)
    both("count over the end", ["decode-result"], one(field(b"") * 2 + u64(1) + u64(M)), expect=1)
    both("dep kind of two bytes", ["decode-manifest"], seal(b"FTLC-M1\n" + u64(1) + u64(1) + field(b"PP") + field(b"p") + field(b"v") + u64(1) + u64(2)), expect=0)
    both("candidate of 2^63 deps", ["decode-manifest"], seal(b"FTLC-M1\n" + u64(1) + u64(1 << 63)), expect=1)
    both("equal keys", ["decode-pack"], seal(b"FTLC-P1\n" + u64(3) + (field(b"k") + field(b"first")) + (field(b"k") + field(b"second")) + field(b"a") + field(b"")), expect=0)
    both("other magic", ["decode-pack"], seal(b"FTLC-R1\n" + u64(0)), expect=1)
    for n in list(range(0, 40)) + [65535, 65536, 65537, 1000003]:
        b = junk(n) if n < 70000 else bytes(range(256)) * 3907
        r = both("hash %d" % n, ["hash"], b, expect=0)
        lo, hi = hash128(b)
        check("hash %d in Python" % n, r[1] == b"%016x%016x\n" % (hi, lo))


# ---------------------------------------------------------------- the configuration

def configs():
    sizes = ["", "0", "1", "12k", "12K", "3m", "3M", "2g", "2G", "5x", "5kk", "k", "-1", "-1k", "+7", " 9", "\t9m", "1 k",
             "18446744073709551615", "18446744073709551616", "99999999999999999999g", "17179869184g", "17179869183g",
             "18014398509481984k", "0k", "007", "1844674407370955161", "18446744073709551614k", "4096", "k5", "-", "+-3"]
    for s in sizes:
        both("size %r" % s, ["config", "1", "0"], env={"FTLC_CACHE_SIZE": s, "HOME": "/h"}, expect=0)
    for c in (None, "", "1", "on", "0", "off", "yes"):
        for nc in (None, "", "0", "1"):
            for flag in "-01":
                for always in "01":
                    e = {"HOME": "/h"}
                    if c is not None:
                        e["FTLC_CACHE"] = c
                    if nc is not None:
                        e["FTLC_NOCACHE"] = nc
                    both("%r flag %s always %s" % (e, flag, always), ["config", flag, always], env=e, expect=0)
    for d in (None, "", "/d", "rel", "/a b\n\xe9"):
        for x in (None, "", "/x"):
            for h in ("", "/h", "h/"):
                e = {"HOME": h}
                if d is not None:
                    e["FTLC_CACHE_DIR"] = d
                if x is not None:
                    e["XDG_CACHE_HOME"] = x
                both("%r" % e, ["config", "1", "0"], env=e, expect=0)
    for _ in range(20):
        both("entry", ["entry", rnd.choice("mrp"), rkey()], env={"FTLC_CACHE_DIR": "/c"}, expect=0)


# ---------------------------------------------------------------- src/support/track.h and observe

def observing():
    d = fresh("observe")
    write(d + "/f", b"hello")
    write(d + "/empty", b"")
    write(d + "/big", junk(200000))
    write(d + "/sub/B", b"1")
    write(d + "/sub/a", b"2")
    write(d + "/sub/.h", b"3")
    write(d + "/sub/\xff\xfe".encode("latin-1").decode("latin-1"), b"4")
    os.mkdir(d + "/sub/dir")
    os.mkdir(d + "/none")
    os.symlink("a", d + "/sub/link")
    os.symlink("nowhere", d + "/sub/dead")
    os.symlink("sub", d + "/ls")
    os.symlink("loop", d + "/loop")
    os.mkfifo(d + "/fifo")
    write(d + "/" + "n" * 255, b"5")
    for k in range(300):
        write(d + "/many/%d" % rnd.getrandbits(40), b"")
    paths = ["f", "empty", "big", "sub", "none", "ls", "ls/a", "loop", "sub/link", "sub/dead", "missing", "", ".", "..", "/", "//f",
             d + "/f", d + "/../observe/./sub//a", "f/x", "many", "n" * 255, "n" * 256, "/dev/null", "x/" * 3000, "y" * 9000, "sub/"]
    os.utime(d + "/f", ns=(1, 1500000000123456789))
    os.utime(d + "/empty", ns=(1, -5000000001))
    time.sleep(1.2)
    for p in paths + ["fifo"]:
        for k in "RPDC":
            if p == "fifo" and k == "R":
                continue
            both("observe %s %s" % (k, p[:40]), ["observe", k, p], cwd=d, expect=0)
        both("sig 0 %s" % p[:40], ["sig", "0", p], cwd=d, expect=0)
        both("sig 1 %s" % p[:40], ["sig", "1", p], cwd=d, expect=0)
        both("read-value %s" % p[:40], ["read-value", p], b"text", cwd=d, expect=0)
    both("observe an unknown kind", ["observe", "X", "f"], cwd=d, expect=0)
    write(d + "/new", b"new")
    for exe in (ref, rux):
        write(d + "/new", b"new")
        r = run(exe, ["sig", "1", "new"], cwd=d)
        check("a file just written has no settled signature", r == (0, b"\n", b""), repr(r))


# ---------------------------------------------------------------- mark and the atomic write

def marking():
    t = Twins("mark")
    t.step("a new directory", ["mark"])
    t.step("a marked directory", ["mark"])
    t = Twins("mark2")
    t.dirs = [d + "/a/b//c" for d in t.dirs]
    t.step("missing parents", ["mark"])
    t = Twins("mark3")
    t.each(lambda d: os.makedirs(d))
    t.step("an empty directory", ["mark"])
    t = Twins("mark4")
    t.each(lambda d: write(d + "/other", b"x"))
    t.step("a directory with other files", ["mark"])
    t = Twins("mark5")
    t.each(lambda d: write(d, b"x"))
    t.step("a file in its place", ["mark"])
    t.step("the atomic write there", ["evict"])
    for name, path in [("new", "f"), ("deep", "a/b/c/f"), ("again", "f"), ("onto a directory", "a/b"), ("a trailing slash", "z/"),
                       ("under a file", "f/x")]:
        rs = []
        for x, exe in (("ref", ref), ("rux", rux)):
            d = os.path.join(top, "put", x)
            os.makedirs(d, exist_ok=True)
            rs.append((run(exe, ["put", path], name.encode() * 20000, {"FTLC_CACHE_DIR": "/c"}, d), tree(d)))
        check("put " + name, rs[0] == rs[1], repr([r[0] for r in rs]))


# ---------------------------------------------------------------- lookup and store

def deps_of(names, exe=None, cwd=None):
    """the dependencies as the recorder makes them, from the reference"""
    out = []
    for kind, p in names:
        if kind == "R":
            data = open(os.path.join(cwd, p), "rb").read()
            v = run(ref, ["read-value", p], data, cwd=cwd)[1][:-1]
        else:
            v = run(ref, ["observe", kind, p], cwd=cwd)[1][:-1]
        out.append("dep %s %s %s" % (kind, q(p), q(v)))
    rnd.shuffle(out)
    return "\n".join(out) + "\n"


def lookups():
    d = fresh("src")
    for n in ("a.c", "b.h", "c.h"):
        write(d + "/" + n, n.encode() * 50)
    os.mkdir(d + "/inc")
    time.sleep(1.2)
    t = Twins("lookup")
    names = [("R", "a.c"), ("R", "b.h"), ("P", "c.h"), ("P", "missing.h"), ("D", "inc"), ("C", "a.c")]
    res = lambda s: "err %s\nemitters 0\noutput x out %s \"\"\n" % (q("warning " + s), q(s.encode() * 100))
    k1, k2 = rkey(), rkey()
    t.step("miss in no directory", ["lookup", k1], cwd=d)
    t.step("store", ["store", k1], (deps_of(names, cwd=d) + res("one")).encode(), cwd=d)
    old = 10 ** 18
    age = lambda c: [os.utime(os.path.join(x, f), ns=(old, old)) for x, _, fs in os.walk(c) for f in fs]
    t.each(age)
    r = t.step("hit touches both files", ["lookup", k1], cwd=d, recent=True)
    check("it is a hit", r[0] == 0 and b"one" in r[1])
    t.step("miss of another key", ["lookup", k2], cwd=d)
    t.step("the same again", ["store", k1], (deps_of(names, cwd=d) + res("other result, equal inputs")).encode(), cwd=d)
    write(d + "/b.h", b"changed")
    check("miss after a change", t.step("change", ["lookup", k1], cwd=d)[0] == 1)
    t.step("second candidate", ["store", k1], (deps_of(names, cwd=d) + res("two")).encode(), cwd=d)
    check("hit of the second", b"two" in t.step("hit 2", ["lookup", k1], cwd=d)[1])
    write(d + "/b.h", b"b.h" * 50)
    check("hit of the first by its bytes", b"one" in t.step("hit 1", ["lookup", k1], cwd=d)[1])
    for change, undo in [(lambda: write(d + "/missing.h", b""), lambda: os.unlink(d + "/missing.h")),
                         (lambda: write(d + "/inc/x", b""), lambda: os.unlink(d + "/inc/x")),
                         (lambda: write(d + "/c.h", b"1"), lambda: write(d + "/c.h", b"c.h" * 50)),
                         (lambda: os.rename(d + "/a.c", d + "/a2"), lambda: os.rename(d + "/a2", d + "/a.c"))]:
        change()
        check("miss", t.step("an input changed", ["lookup", k1], cwd=d)[0] == 1)
        undo()
        check("hit", t.step("and back", ["lookup", k1], cwd=d)[0] == 0)
    # more than eight candidates: the results of the oldest go
    for n in range(11):
        write(d + "/b.h", b"version %d" % n)
        t.step("candidate %d" % n, ["store", k1], (deps_of(names, cwd=d) + res("v%d" % n)).encode(), cwd=d)
        if n % 4 == 0:
            t.step("hit %d" % n, ["lookup", k1], cwd=d)
    man = "/m/%s/%s" % (k1[:2], k1[2:])
    data = open(t.dirs[0] + man, "rb").read()
    text = run(ref, ["decode-manifest"], data)[1].decode()
    check("eight candidates", text.count("candidate ") == 8)
    first = [l.split()[1] for l in text.split("\n") if l.startswith("candidate")]
    # a damaged result is removed, a missing one skipped
    t.each(lambda c: write(c + "/r/%s/%s" % (first[0][:2], first[0][2:]), b"damaged"))
    check("a damaged result", t.step("damaged result", ["lookup", k1], cwd=d)[0] == 1)
    write(d + "/b.h", b"version 9")
    check("the next one", t.step("version 9", ["lookup", k1], cwd=d)[0] == 0)
    t.each(lambda c: os.unlink(c + "/r/%s/%s" % (first[1][:2], first[1][2:])))
    check("a missing result", t.step("missing result", ["lookup", k1], cwd=d)[0] == 1)
    t.each(lambda c: write(c + man, data[:-1]))
    check("a damaged manifest", t.step("damaged manifest", ["lookup", k1], cwd=d)[0] == 1)
    t.each(lambda c: write(c + man, b""))
    t.step("store over an empty manifest", ["store", k1], (deps_of(names, cwd=d) + res("last")).encode(), cwd=d)
    # hand-made values: an empty signature, signatures of other files, unknown kinds, bytes with an at sign
    for n, dep in enumerate(["dep R nofile " + q("x@"), "dep R a.c " + q("0@1:2:3:4:5"), "dep Q a.c " + q("?"), "dep P a.c " + q("f150@1"),
                             "dep R nofile " + q("-"), "dep R nofile " + q("-@9"), "dep \"\\xf0\" z ?\ndep R z -", ""]):
        k = rkey()
        t.step("store by hand %d" % n, ["store", k], (dep + "\n" + res("h")).encode(), cwd=d)
        t.step("lookup by hand %d" % n, ["lookup", k], cwd=d)
    # random programs of stores, lookups and changes
    for n in range(4):
        env = {} if n < 2 else {"FTLC_CACHE_SIZE": ["", "", "6k", "300k"][n]}
        t = Twins("random%d" % n, **env)
        keys = [rkey() for _ in range(4)]
        for step in range(40):
            k = rnd.choice(keys)
            op = rnd.randrange(4)
            if op == 0:
                write(d + "/" + rnd.choice(["a.c", "b.h", "c.h"]), b"%d" % rnd.randrange(3) * rnd.randrange(1, 3))
            if op == 1:
                time.sleep(0.02)
                chosen = rnd.sample(names, rnd.randrange(1, 6))
                t.step("random store %d.%d" % (n, step), ["store", k],
                       (deps_of(chosen, cwd=d) + res("r%d" % rnd.randrange(1000))).encode(), cwd=d)
            else:
                t.step("random lookup %d.%d" % (n, step), ["lookup", k], cwd=d)


# ---------------------------------------------------------------- evict

def evicting():
    now = time.time_ns()
    hour = 3600 * 10 ** 9
    for n in range(60):
        limit = rnd.choice(["1", "100", "4k", "4k", "20k", "20k", "1g", "0", "18446744073709551615"])
        t = Twins("evict", FTLC_CACHE_SIZE=limit)
        files = []
        for _ in range(rnd.randrange(40)):
            kind = rnd.choice("mrrppi")
            x = rkey()
            name = x[2:]
            if rnd.random() < .1:
                name = ".ftlc-tmp.%d" % rnd.randrange(99)
            files.append(("%s/%s/%s" % (kind, rnd.choice([x[:2], "00", ".hid"]), name), rnd.randrange(3000),
                          now - rnd.choice([1, 2, 3, 5000000000, hour // 2, hour * 2, hour * 9])))

        def build(c):
            if n % 10 != 9:
                write(c + "/CACHEDIR.TAG", b"tag")
            write(c + "/m/file", b"not a directory")
            os.makedirs(c + "/r/00/dir")
            os.symlink("/etc/passwd", c + "/r/00/link")
            for p, s, at in files:
                write(c + "/" + p, b"z" * s, at)

        t.each(build)
        t.step("evict %d (%s, %d files)" % (n, limit, len(files)), ["evict"])


# ---------------------------------------------------------------- the counters

def counting():
    t = Twins("count")
    t.step("no directory", ["count", "0"])
    t.step("mark", ["mark"])
    for w in "012012210":
        t.step("count " + w, ["count", w])
    for total in [b"", b"1 2 3\n", b"1 2", b"x", b" 5\n6\t7 rest", b"-1 2 3", b"18446744073709551616 1 1", b"1 2 3\x00", b"1\x002 3", b"+1 -2 3k",
                  b"9999999999999999999 9999999999999999999 1"]:
        for size in (0, 65534, 65535, 65536, 70000):
            t.each(lambda c: write(c + "/stats-total", total))
            t.each(lambda c: write(c + "/stats", (b"hhmuxm" * 12000)[:size]))
            t.step("fold %r at %d" % (total, size), ["count", rnd.choice("012")])
            t.step("totals", ["totals"])
    t.each(lambda c: os.unlink(c + "/stats-total"))
    t.each(lambda c: write(c + "/stats", b"h" * 65535))
    t.step("the first fold", ["count", "1"])
    # the two programs at the same time on one directory, over a fold: nothing is lost
    d = fresh("race")
    env = dict(clean, FTLC_CACHE_DIR=d)
    write(d + "/stats", b"h" * 65436)
    ps = []
    for n in range(200):
        ps.append(subprocess.Popen([rux if n % 2 else ref, "count", "1"], env=env))
        if len(ps) == 16:
            ps.pop(0).wait()
    for p in ps:
        p.wait()
    h, m, u = [int(x) for x in run(ref, ["totals"], env=env)[1].split()]
    rest = open(d + "/stats", "rb").read()
    check("200 counts at the same time", (h + rest.count(b"h"), m + rest.count(b"m"), u) == (65436, 200, 0), repr((h, m, u, len(rest))))


# ---------------------------------------------------------------- the ftlc binary

def commands(name, args, env, cwd):
    a, b = run(ftlc, args, env=env, cwd=cwd), run(rux, args, env=env, cwd=cwd)
    check(name, a == b, "ftlc %r rux %r" % (a, b))
    return a


def with_ftlc():
    d = fresh("ftlc")
    c = os.path.join(d, "cache")
    write(d + "/a.c", b'#include <stdio.h>\n#include "a.h"\nint main(void) { printf("%d\\n", A); return 0; }\n')
    write(d + "/a.h", b"#define A 42\n")
    write(d + "/b.cpp", b"#include <vector>\nint f(int n) { std::vector<int> v(n, 3); int s = 0; for (int x : v) s += x; return s; }\n"
          b"int unused;\nint main() { return f(3) - 9; }\n")
    write(d + "/w.c", b"int f(void) { int x; return 1; }\nint g(int a) { return a * 7; }\n")
    on = {"FTLC_CACHE_DIR": c}
    show = ["--cache=stats"]
    commands("stats of no directory", show, on, d)
    time.sleep(1.2)
    builds = [(["a.c", "-o", "a"], ["a"]), (["-O0", "a.c", "-o", "a0"], ["a0"]), (["-c", "a.c", "-o", "a.o"], ["a.o"]),
              (["b.cpp", "-o", "b"], ["b"]), (["-Wall", "-c", "w.c", "-MD", "-MF", "w.d", "-o", "w.o"], ["w.o", "w.d"]),
              (["-g", "a.c", "w.o", "-o", "ag"], ["ag"])]
    made, keys, errs = {}, [], []
    for args, outs in builds:
        before = set(p for p, *_ in tree(c + "/m")) if os.path.isdir(c + "/m") else set()
        r = run(ftlc, ["--cache=on"] + args, env=on, cwd=d)
        check("ftlc %s" % " ".join(args), r[0] == 0, repr(r))
        errs.append(r[2])
        new = [p for p, *_ in tree(c + "/m") if p not in before and "/" in p]
        check("one new manifest", len(new) == 1, repr(new))
        keys.append(new[0].replace("/", ""))
        for o in outs:
            made[o] = open(d + "/" + o, "rb").read()
    commands("stats after the compiles", show, on, d)
    # cccache reads what ftlc stored
    for (args, outs), k, err in zip(builds, keys, errs):
        r = both("lookup of ftlc's " + " ".join(args), ["lookup", k], env=on, cwd=d, expect=0)
        got = r[1].decode()
        check("its outputs", all("output" in got and q(made[o]) in got for o in outs))
        check("its messages", ("err " + q(err)) in got)
    files = [os.path.join(x, f) for x, _, fs in os.walk(c) for f in fs]
    for p in sorted(files):
        for what in ("result", "manifest", "pack"):
            if "/%s/" % what[0] in p[len(c):]:
                data = open(p, "rb").read()
                r = both("decode ftlc's %s %s" % (what, p[-6:]), ["decode-" + what], data, expect=0)
                if what != "pack":
                    e = run(rux, ["encode-" + what], r[1])
                    check("and encode it again", e[1] == data)
    # ftlc reads what cccache stores: a new cache with the same keys
    c2 = os.path.join(d, "cache2")
    env2 = {"FTLC_CACHE_DIR": c2}
    for (args, outs), k in zip(builds, keys):
        man = open("%s/m/%s/%s" % (c, k[:2], k[2:]), "rb").read()
        text = run(rux, ["decode-manifest"], man)[1].decode()
        res = run(rux, ["lookup", k], env=on, cwd=d)[1].decode()
        deps = "".join(l + "\n" for l in text.split("\n") if l.startswith("dep "))
        r = run(rux, ["store", k], (deps + res).encode(), env=env2, cwd=d)
        check("store in the new cache", r == (0, b"", b""), repr(r))
    for sub in ("m", "r"):
        check("the new %s/ is ftlc's" % sub, tree(c + "/" + sub) == tree(c2 + "/" + sub))
    run(rux, ["build-id", ftlc], env=dict(env2, FTLC_CACHE="1"), cwd=d)
    check("build-id of ftlc: the name and the id", tree(c + "/id") == tree(c2 + "/id") and len(tree(c2 + "/id")) == 1, repr(tree(c2 + "/id")))
    for (args, outs), err in zip(builds, errs):
        for o in outs:
            os.unlink(d + "/" + o)
        if "ag" in outs:
            write(d + "/w.o", made["w.o"])
        r = run(ftlc, ["--cache=on"] + args, env=env2, cwd=d)
        check("ftlc hits cccache's " + " ".join(args), r == (0, b"", err) and all(open(d + "/" + o, "rb").read() == made[o] for o in outs), repr(r))
    r = commands("stats of the new cache", show, env2, d)
    check("all were hits", b"hits             6 of 6 lookups (100.0%)" in r[1], repr(r))
    # a pack that cccache encodes: ftlc takes every function from it
    c3 = os.path.join(d, "cache3")
    for p, *_ in tree(c + "/p"):
        if "/" in p:
            text = run(rux, ["decode-pack"], open(c + "/p/" + p, "rb").read())[1]
            write(c3 + "/p/" + p, run(rux, ["encode-pack"], text)[1])
    shutil.copytree(c + "/p", d + "/cache4/p")
    said = []
    for x in ("cache4", "cache3"):
        r = run(ftlc, ["--cache=on", "a.c", "-o", "a"], env={"FTLC_CACHE_DIR": d + "/" + x, "FTLC_CACHE_VERIFY": "1"}, cwd=d)
        said.append((r, open(d + "/a", "rb").read()))
    check("ftlc uses cccache's pack as its own", said[0] == said[1] and b"reused (verified)" in r[2] and b": 0 reused" not in r[2], repr([x[0] for x in said]))
    # cccache counts and stores beside ftlc
    run(rux, ["count", "0"], env=on)
    run(rux, ["count", "2"], env=on)
    commands("stats after cccache's counts", show, on, d)
    run(ftlc, ["run", "a.c"], env=on, cwd=d)
    # the options and the environment of the stats command
    for args in (["--cache=on", "--cache=stats"], ["--cache", "--cache=stats"], ["--cache=on", "--cache=off", "--cache=stats"], ["-o", "--cache=clear", "--cache=stats"],
                 ["a.c", "-O2", "--cache=stats", "more"], ["-I", "--cache=on", "--cache=stats"], ["--color", "--cache=on", "--cache=stats"],
                 ["--cache=nope"], ["--cache=", "--cache=stats"], ["--param", "--cache=x", "--cache=stats"], ["", "--cache=stats"], ["-ofoo", "--cache=bad"],
                 ["--", "--cache=stats"]):
        commands("options %s" % " ".join(args), args, on, d)
    for e in ({"FTLC_CACHE": "1"}, {"FTLC_CACHE": "on", "FTLC_NOCACHE": "1"}, {"FTLC_CACHE_SIZE": "5k"}, {"FTLC_CACHE_SIZE": "999999"},
              {"FTLC_CACHE_SIZE": "18446744073709551615"}, {"FTLC_CACHE_SIZE": "1050"}, {"FTLC_CACHE_SIZE": "1049k"}, {"FTLC_FOO": "1"}, {"FTLC_FOO": ""}, {"FTLC_JOBS": "2"},
              {"FTLC_CACHEX": "2", "FTLC_B": "3"}, {"FTLC_JOBS": "1", "FTLC_JOBS2": "1"}, {"FTLC_": "x"}, {"XFTLC_FOO": "x"}):
        commands("environment %r" % e, show, dict(on, **e), d)
    commands("no directory at all", show, {"HOME": ""}, d)
    commands("clear, no directory at all", ["--cache=clear"], {"HOME": ""}, d)
    commands("the default directory", show, {"HOME": d + "/home"}, d)
    # a damaged cache, odd sizes and counters
    for n in range(30):
        c4 = fresh("ftlc/odd")
        for _ in range(rnd.randrange(12)):
            write(c4 + "/%s/%s/%s" % (rnd.choice("mrpi"), rnd.choice(["ab", ".x", "0"]), rnd.choice([rkey()[2:], ".tmp"])), b"y" * rnd.choice([0, 49, 50, 51, 149, 1050, 10000, 999950]))
        write(c4 + "/stats", bytes(rnd.choice(b"hmux") for _ in range(rnd.randrange(50))))
        if n % 2:
            write(c4 + "/stats-total", b"%d %d %d\n" % (rnd.getrandbits(rnd.choice([3, 30, 60])), rnd.getrandbits(rnd.choice([3, 30, 60])), rnd.getrandbits(5)))
        commands("odd stats %d" % n, show, {"FTLC_CACHE_DIR": c4, "FTLC_CACHE_SIZE": str(rnd.getrandbits(rnd.choice([8, 21, 40, 64])))}, d)
    # clear: on copies with the same path
    def foreign(p):
        for name in ("m/README", "m/ab/0f.lock", "m/ab/0f.build", "m/ab/x.lock", "m/ab/.lock", "run/0a-1.build/exe", "run/0a-1.build/ab", "r/zz/00", "p/.hidden/x", "id/1-2.3",
                     "other/ab", "file", "id/.build"):
            write(p + "/" + name, b"1")
        os.symlink(d + "/a.c", p + "/m/ab/00link")
        os.symlink(d, p + "/m/ab/0a")

    def cleared(name, prepare, path=None):
        p = os.path.join(d, "clear")
        seen = []
        for exe in (ftlc, rux):
            if os.path.isdir(p):
                shutil.rmtree(p)
            elif os.path.exists(p):
                os.unlink(p)
            prepare(p)
            seen.append((run(exe, ["--cache=clear"], env={"FTLC_CACHE_DIR": path or p}, cwd=d), tree(p)))
        check("clear " + name, seen[0] == seen[1], repr([s[0] for s in seen]) + repr([[e[:2] for e in s[1]] for s in seen]))
        return seen[0]

    r = cleared("ftlc's cache", lambda p: shutil.copytree(c, p, symlinks=True))
    check("only the tag is left", [e[0] for e in r[1]] == ["CACHEDIR.TAG"], repr(r[1]))
    cleared("a cache with other files", lambda p: (shutil.copytree(c, p, symlinks=True), foreign(p)))
    cleared("no tag", lambda p: foreign(p))
    cleared("no directory", lambda p: None)
    cleared("a file", lambda p: write(p, b"x"))
    cleared("a relative directory", lambda p: shutil.copytree(c, p, symlinks=True), "clear")
    check("the sources are left", os.path.exists(d + "/a.c"))
    r = run(rux, ["build-id"], env={"FTLC_CACHE_DIR": d + "/idc", "FTLC_CACHE": "1"})
    want = run(ref, ["hash"], open(rux, "rb").read())
    check("cccache's own build id", r == want, repr((r, want)))


for f in (formats, configs, observing, marking, lookups, evicting, counting, with_ftlc):
    group = f.__name__
    f()
for g, (a, b) in group_counts.items():
    print("  %-10s %d same, %d different" % (g, a, b))
print("cccache: %d same, %d different" % (passed, failed))
sys.exit(1 if failed else 0)
