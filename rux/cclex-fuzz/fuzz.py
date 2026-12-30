#!/usr/bin/env python3
# Seeded random C++ text generator and differential driver for the Rux lexer (rux/cclex/cclex.rux) against the
# reference token dump (rux/cclex/ref/dump.cpp, FTLC's own lexer).
#
#   fuzz.py gen SEED COUNT OUTDIR          write COUNT inputs OUTDIR/s<SEED>_<i>.cpp (deterministic)
#   fuzz.py cmp FILE...                    compare each file; print "CLASS FILE" lines; exit 1 on any non-SAME
#   fuzz.py minimize FILE OUT CLASS        shrink FILE, keeping class CLASS, into OUT
#
# Environment: REFDUMP (reference binary), CCLEX (port binary). Classes:
#   SAME       the port prints exactly the reference output
#   DIFF       the port exits 0 with different output
#   UNSUP      the port exits 3 (its documented "not covered" status)
#   RUXERR     the port exits with any other non-zero status
#   REFERR     the reference fails (not a port bug; such input is skipped)
import os, random, subprocess, sys, tempfile

TIMEOUT = 60

def run(cmd, data=None, path=None):
    try:
        if path is not None:
            p = subprocess.run(cmd + [path], capture_output=True, timeout=TIMEOUT)
        else:
            p = subprocess.run(cmd, input=data, capture_output=True, timeout=TIMEOUT)
        return p.returncode, p.stdout
    except subprocess.TimeoutExpired:
        return 124, b""

def classify_bytes(data):
    """Return (class, ref_out, port_out, port_rc) for a byte string."""
    with tempfile.NamedTemporaryFile(dir=os.environ.get("TMPDIR"), suffix=".cpp", delete=False) as f:
        f.write(data)
        tmp = f.name
    try:
        rrc, ref = run([os.environ["REFDUMP"]], path=tmp)
        prc, port = run([os.environ["CCLEX"]], data=data)
    finally:
        os.unlink(tmp)
    if rrc != 0:
        return "REFERR", ref, port, prc
    if prc == 3:
        return "UNSUP", ref, port, prc
    if prc != 0:
        return "RUXERR", ref, port, prc
    return ("SAME" if ref == port else "DIFF"), ref, port, prc

# ---------------- generator ----------------
KEYWORDS = ["int", "char", "return", "struct", "if", "else", "while", "for", "auto", "constexpr", "u8", "u", "U", "L",
            "R", "LR", "uR", "u8R", "_Foo", "__x", "a1", "L_x", "\u00e9t\u00e9", "\\u00e9", "\\U0001F600", "\\u{41}", "x\\u0041y"]
PUNCT = ["(", ")", "{", "}", "[", "]", ";", ",", ".", "...", "->", "->*", "?", ":", "::", "+", "-", "*", "/", "%", "&",
         "|", "^", "~", "!", "=", "<", ">", "<=", ">=", "==", "!=", "&&", "||", "<<", ">>", "++", "--", "+=", "<<=",
         ">>=", "<=>", "##", "#", "<:", ":>", "<%", "%>", "%:", "%:%:", "@", "$", "`", ".*", "<::", "::>", "<<<=", ">>>="]
INTS = ["0", "1", "42", "0x1F", "0X1f", "0b101", "0B11", "017", "0", "00", "0x", "0b", "08", "1u", "1U", "1l", "1L", "1ll",
        "1LL", "1uLL", "1ULL", "1Ull", "1wb", "1z", "1uz", "1i", "1.", "1.5", "1e5", "1E-5", "1e+5", "0x1p3", "0x1.8p1",
        "0xAp-2", "1'000'000", "0x1'F", "1'", "1''0", "18446744073709551615", "18446744073709551616",
        "0xFFFFFFFFFFFFFFFFF", "9223372036854775808", "1_000", "0x.8p1", ".5", "5.", ".5e3", "1.e", "1e", "1e+", "1ee",
        "0777777777777777777777777", "1.5f", "2.0L", "1.0bf16", "3.14159265358979323846", "1.0e-400", "1e400", "0.1f"]
CHARS = ["'a'", "'\\n'", "'\\0'", "'\\x41'", "'\\x'", "'\\777'", "'\\u0041'", "'ab'", "''", "'\\''", "'\"'", "u'x'", "U'\\n'",
         "L'\\u00e9'", "u8'a'", "u8'\\x7f'", "'\\q'", "'\xc3\xa9'", "'\\U0001F600'", "L'ab'", "'\\\\'", "'\\u{41}'",
         "'\\N{x}'", "'a", "'\\e'", "'\\a'"]
STRS = ['""', '"abc"', '"a\\"b"', '"\\n\\t"', '"unterminated', '"x\\', 'u8"s"', 'L"w"', 'U"w"', 'u"w"', 'R"(a)"',
        'R"x(a)"x"', 'R"(a\nb)"', 'R"(a)"', 'uR"(x)"', 'u8R"()"', 'LR"[]"', 'R"(a', 'R"xx(a)xx"', 'R"()"', 'R"(\\n)"',
        '"\\xZZ"', '"a" "b"', '"\\u00e9"', '"\xff"', '"\\u{1}"', "R\"d(a)d\"", "R\"(\"\")\"", '"a\\\nb"']
WS = [" ", "  ", "\t", "\r", "\f", "\v", "\n", "\n\n", "\\\n", "\\\r\n", "\\ \n", "/* c */", "/**/", "/* ", "// c\n",
      "//c\\\n", "/*\n*/", "/***/", "/*/ */", "\x00", "\x01", "\x7f", "\xc2\xa0", "\xef\xbb\xbf", "\xff"]
DIRS = ["#include <x.h>\n", "#define X 1\n", "# 12 \"f.c\" 1\n", "#line 7 \"a b.c\"\n", "#pragma once\n", "#if 0\n",
        "#endif\n", "# 0 \"x\" 3\n", "#  \n", "#define F(x) x##x\n", "# 4 \"a\\\\b\"\n", "%:define Y\n", "#error\n"]

# atoms the reference accepts (no lexical error): used for most inputs
VALID_CHARS = [c for c in CHARS if c not in ("'\\x'", "'\\777'", "'ab'", "''", "'\\q'", "'\\e'", "'\\a'", "'\\N{x}'", "'a", "'\\u{41}'", "'\\U0001F600'", "'\\''", "'\xc3\xa9'")]
VALID_STRS = [x for x in STRS if "unterminated" not in x and x not in ('"x\\', 'R"(a', '"\\xZZ"', '"\\u{1}"', '"\xff"', 'R"(a)"', '"\xff"') and not x.startswith('"a\\\n')]
VALID_WS = [w for w in WS if w not in ("/* ", "\x00", "\x01", "\x7f", "\xff", "\xc2\xa0", "\xef\xbb\xbf")]
VALID_KW = [k for k in KEYWORDS if "\\" not in k and not any(ord(c) > 127 for c in k)]

VALID_PUNCT = [p for p in PUNCT if p not in ("@", "$", "`", "#", "##", "%:", "%:%:")]

def gen_atoms(rnd, clean=True):
    k = rnd.randrange(11)
    if clean:
        if k in (5, 6): return rnd.choice(VALID_PUNCT)
        if k == 0: return rnd.choice(VALID_KW)
        if k == 3: return rnd.choice(VALID_CHARS)
        if k == 4: return rnd.choice(VALID_STRS)
        if k == 7: return rnd.choice(VALID_WS)
    if k == 0: return rnd.choice(KEYWORDS)
    if k in (1, 2): return rnd.choice(INTS)
    if k == 3: return rnd.choice(CHARS)
    if k == 4: return rnd.choice(STRS)
    if k in (5, 6): return rnd.choice(PUNCT)
    if k == 7: return rnd.choice(WS)
    if k == 8: return rnd.choice(["a", "b", "xyz", "_", "Q9"]) + rnd.choice(["", "1", "_x"])
    if k == 9:
        return "".join(chr(rnd.randrange(0x20, 0x7f)) for _ in range(rnd.randrange(1, 5)))
    return rnd.choice(DIRS) if rnd.random() < 0.3 else rnd.choice(["\n", " ", "x"])

def gen_file(rnd):
    clean = rnd.random() < 0.8
    n = rnd.randrange(1, 60)
    parts = []
    for _ in range(n):
        parts.append(gen_atoms(rnd, clean))
        parts.append(rnd.choice([" ", "", "", "\n", "\t"]))
    text = "".join(parts)
    if not clean and rnd.random() < 0.2:
        text = text.replace(" ", "")  # glue tokens together
    if not clean and rnd.random() < 0.1:
        text += rnd.choice(["\\", "/*", "'", '"', "R\"(", "0x", "1e", "\\u12", "\\U0001"])
    return text.encode("utf-8", "surrogateescape") if rnd.random() < 0.9 else bytes(rnd.randrange(256) for _ in range(rnd.randrange(1, 40)))

def cmd_gen(seed, count, outdir):
    os.makedirs(outdir, exist_ok=True)
    rnd = random.Random(seed)
    for i in range(count):
        with open(os.path.join(outdir, "s%d_%d.cpp" % (seed, i)), "wb") as f:
            f.write(gen_file(rnd))

def cmd_cmp(files):
    bad = 0
    for path in files:
        with open(path, "rb") as f:
            data = f.read()
        cls = classify_bytes(data)[0]
        print("%s %s" % (cls, path))
        if cls != "SAME" and cls != "REFERR":
            bad += 1
    return 1 if bad else 0

def cmd_minimize(path, out, cls):
    with open(path, "rb") as f:
        data = f.read()
    assert classify_bytes(data)[0] == cls, "input is not of class " + cls
    # delta debugging over bytes: try removing chunks of decreasing size
    chunk = max(1, len(data) // 2)
    while chunk >= 1:
        changed = False
        i = 0
        while i < len(data):
            cand = data[:i] + data[i + chunk:]
            if cand != data and classify_bytes(cand)[0] == cls:
                data = cand
                changed = True
            else:
                i += chunk
        if not changed:
            chunk //= 2
    # then every contiguous span, of any length, since a token can need several bytes removed at once
    changed = True
    while changed:
        changed = False
        for length in range(len(data) - 1, 0, -1):
            i = 0
            while i + length <= len(data):
                cand = data[:i] + data[i + length:]
                if cand and classify_bytes(cand)[0] == cls:
                    data = cand
                    changed = True
                else:
                    i += 1
    with open(out, "wb") as f:
        f.write(data)
    return data

def cmd_triage(listfile, casedir, classes, limit):
    """Minimise every input of the given classes listed in LISTFILE (lines "CLASS PATH") into CASEDIR as
    NAME.cpp (minimal input), NAME.expected (reference output), NAME.port (port output, or its exit status)."""
    os.makedirs(casedir, exist_ok=True)
    seen = set()
    picked = []
    with open(listfile) as f:
        for line in f:
            cls, path = line.rstrip("\n").split(" ", 1)
            if cls in classes:
                picked.append((cls, path))
    picked = picked[:limit] if limit else picked
    n = 0
    for cls, path in picked:
        with open(path, "rb") as f:
            data = f.read()
        mini = cmd_minimize(path, os.path.join(casedir, "_tmp.cpp"), cls)
        if mini in seen:
            continue
        seen.add(mini)
        c, ref, port, prc = classify_bytes(mini)
        n += 1
        name = "%s_%03d" % (cls.lower(), n)
        with open(os.path.join(casedir, name + ".cpp"), "wb") as f:
            f.write(mini)
        with open(os.path.join(casedir, name + ".expected"), "wb") as f:
            f.write(ref)
        with open(os.path.join(casedir, name + ".port"), "wb") as f:
            f.write(port if prc == 0 else b"")
        with open(os.path.join(casedir, name + ".status"), "w") as f:
            f.write("%s port_exit=%d\nsource=%s\n" % (c, prc, os.path.basename(path)))
        print(name, c, len(mini), os.path.basename(path))
    try:
        os.unlink(os.path.join(casedir, "_tmp.cpp"))
    except FileNotFoundError:
        pass
    return 0

def main(argv):
    if not argv:
        print(__doc__); return 2
    if argv[0] == "gen":
        cmd_gen(int(argv[1]), int(argv[2]), argv[3]); return 0
    if argv[0] == "cmp":
        return cmd_cmp(argv[1:])
    if argv[0] == "triage":
        return cmd_triage(argv[1], argv[2], argv[3].split(","), int(argv[4]) if len(argv) > 4 else 0)
    if argv[0] == "minimize":
        cmd_minimize(argv[1], argv[2], argv[3]); return 0
    print(__doc__); return 2

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
