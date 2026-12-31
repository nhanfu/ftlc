#!/usr/bin/env python3
# rux/ccmacho/tests/extract.py: the image that ccmacho takes, read back from a Mach-O that FTLC wrote.
#
#   python3 -I extract.py REF.macho IMAGE
#
# It parses the load commands of REF.macho (an arm64 macOS executable written by FTLC's write_executable) and writes
# the placed image of ccmacho (format in ../README.md). Only test tooling: the port itself does not read Mach-O files.
# The result is what FTLC's writer was given, so ccmacho must write REF.macho back byte for byte.
import re
import struct
import sys

MAGIC = b"CCMACHO1"


def cstr(b):
    return b.split(b"\0", 1)[0]


def uleb(d, p):
    v = 0
    s = 0
    while True:
        b = d[p]
        p += 1
        v |= (b & 0x7F) << s
        s += 7
        if not b & 0x80:
            return v, p


FRAMEWORK = re.compile(r"/System/Library/Frameworks/([^/]+)\.framework/\1")


def framework_name(path):
    """The library name the image carries: FTLC writes a framework name X as its framework path, so the path is X."""
    m = FRAMEWORK.fullmatch(path)
    return m.group(1) if m else path


def trie_exports(d, base):
    """The (name, address) pairs of the export trie at base: the terminal of each node, then its children."""
    out = []

    def walk(p, prefix):
        term = d[p]
        q = p + 1
        if term:
            _flags, q = uleb(d, q)
            addr, _ = uleb(d, q)
            out.append((prefix, addr))
        q = p + 1 + term
        n = d[q]
        q += 1
        for _ in range(n):
            e = q
            while d[e] != 0:
                e += 1
            label = d[q:e]
            q = e + 1
            child, q = uleb(d, q)
            walk(base + child, prefix + label)

    walk(base, b"")
    return out


def main():
    src, dst = sys.argv[1], sys.argv[2]
    d = open(src, "rb").read()
    magic, cpu, sub, ftype, ncmds, sizeofcmds, flags, _ = struct.unpack_from("<8I", d, 0)
    if magic != 0xFEEDFACF or cpu != 0x0100000C or ftype != 2:
        sys.exit("extract: not an arm64 Mach-O executable")
    segs = []  # (name, addr, vmsize, fileoff, filesize, [sections])
    sects = []  # global section list: (name, segname, addr, size, off, align, flags)
    dylibs = []
    dyld = None
    symtab = None
    off = 32
    for _ in range(ncmds):
        cmd, size = struct.unpack_from("<II", d, off)
        if cmd == 0x19:
            name = cstr(d[off + 8:off + 24]).decode()
            addr, vmsz, foff, fsz, _mx, _ip, nsect, _fl = struct.unpack_from("<QQQQiiII", d, off + 24)
            secs = []
            for s in range(nsect):
                so = off + 72 + 80 * s
                sn = cstr(d[so:so + 16]).decode()
                sg = cstr(d[so + 16:so + 32]).decode()
                sa, ss, sf, al, _r, _n, sfl = struct.unpack_from("<QQIIIII", d, so + 32)
                sects.append((sn, sg, sa, ss, sf, al, sfl))
                secs.append(len(sects))
            segs.append((name, addr, vmsz, foff, fsz, secs))
        elif cmd == 0x80000022:
            dyld = struct.unpack_from("<10I", d, off + 8)
        elif cmd == 0x2:
            symtab = struct.unpack_from("<4I", d, off + 8)
        elif cmd == 0xC:
            nameoff = struct.unpack_from("<I", d, off + 8)[0]
            dylibs.append(framework_name(cstr(d[off + nameoff:off + size]).decode()))
        off += size
    if dyld is None or symtab is None:
        sys.exit("extract: no dyld info or symbol table")
    text = next(s for s in sects if s[0] == "__text")
    stubs = next(s for s in sects if s[0] == "__stubs")
    ro = next(s for s in sects if s[0] == "__const" and s[1] == "__TEXT")
    con = next(s for s in sects if s[0] == "__const" and s[1] == "__DATA_CONST")
    data = next(s for s in sects if s[0] == "__data")
    bss = next(s for s in sects if s[0] == "__bss")
    # rebase: the pointer addresses, in the order the opcodes give them
    rb_off, rb_size, bd_off, bd_size = dyld[0], dyld[1], dyld[2], dyld[3]
    ptrs = []
    p = rb_off
    seg = 0
    cur = 0
    end = rb_off + rb_size
    while p < end:
        op = d[p]
        p += 1
        hi, lo = op & 0xF0, op & 0x0F
        if hi == 0x00:
            break
        if hi == 0x10:
            continue  # SET_TYPE_IMM: pointers only
        if hi == 0x20:
            seg = lo
            o, p = uleb(d, p)
            cur = segs[seg][1] + o
        elif hi == 0x60:
            n, p = uleb(d, p)
            for _ in range(n):
                ptrs.append(cur)
                cur += 8
        else:
            sys.exit("extract: unsupported rebase opcode %#x" % op)
    # bind: the imports, in slot order (library ordinal, name)
    imports = []
    p = bd_off
    end = bd_off + bd_size
    lib = 0
    while p < end:
        op = d[p]
        p += 1
        hi, lo = op & 0xF0, op & 0x0F
        if hi == 0x00:
            break
        if hi == 0x50 or hi == 0x70:
            if hi == 0x70:
                _o, p = uleb(d, p)
        elif hi == 0x20:
            lib, p = uleb(d, p)
        elif hi == 0x40:
            e = d.index(b"\0", p)
            name = d[p:e]
            p = e + 1
            imports.append((lib, name))
        elif hi == 0x90:
            pass
        else:
            sys.exit("extract: unsupported bind opcode %#x" % op)
    # the bind opcodes write in slot order: count must match the stubs
    if stubs[3] != 12 * len(imports):
        sys.exit("extract: stub count differs from the bind list")
    # local symbols (n_type 0x0e: a defined local of section n_sect); imports come from the bind list
    symoff, nsyms, stroff, strsize = symtab
    strs = d[stroff:stroff + strsize]
    locals_ = []
    for k in range(nsyms):
        so = symoff + 16 * k
        strx, ntype, nsect, ndesc, nvalue = struct.unpack_from("<IBBHQ", d, so)
        if ntype == 0x0E:
            locals_.append((nsect, nvalue, cstr(strs[strx:])))
    libs = dylibs
    out = bytearray()
    out += MAGIC
    def u64(v):
        out.extend(struct.pack("<Q", v))
    def blob(b):
        u64(len(b))
        out.extend(b)
    u64(1 << text[5])
    blob(d[text[4]:text[4] + text[3]])
    blob(d[ro[4]:ro[4] + ro[3]])
    # the GOT slots come first in __DATA_CONST; the writer makes them itself
    got = 8 * len(imports)
    blob(d[con[4] + got:con[4] + con[3]])
    blob(d[data[4]:data[4] + data[3]])
    u64(bss[3])
    u64(len(ptrs))
    for a in ptrs:
        u64(a)
    u64(len(libs))
    for l in libs:
        blob(l.encode())
    u64(len(imports))
    for lib, name in imports:
        u64(lib)
        blob(name)
    u64(len(locals_))
    for sect, addr, name in locals_:
        u64(sect)
        u64(addr)
        blob(name)
    # exports: the export trie of LC_DYLD_INFO_ONLY; each name without its leading _, at its offset from the text
    exports = []
    if dyld[8] and dyld[9]:
        exports = trie_exports(d, dyld[8])
    u64(len(exports))
    for name, addr in exports:
        u64(addr - text[4])
        blob(name[1:] if name.startswith(b"_") else name)
    open(dst, "wb").write(bytes(out))


if __name__ == "__main__":
    main()
