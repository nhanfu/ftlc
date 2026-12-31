#!/usr/bin/env python3
# rux/ccpe/tests/extract.py: the image that ccpe takes, read back from a PE file that FTLC wrote.
#
#   python3 -I extract.py REF.exe IMAGE
#
# It parses the headers of REF.exe (an x86-64 Windows executable written by FTLC's write_pe) and writes the image of
# ccpe (format in ../README.md): the sections .text, .rdata and .data as write_pe was given them, the imports as the
# import directory gives them, and the local symbols of the COFF table. The .idata section is not part of the image;
# ccpe makes it. Only test tooling: the port itself does not read PE files.
import struct
import sys

MAGIC = b"CCPEIMG1"


def cstr(b):
    return b.split(b"\0", 1)[0]


def main():
    src, dst = sys.argv[1], sys.argv[2]
    d = open(src, "rb").read()
    if d[:2] != b"MZ":
        sys.exit("extract: not a PE file")
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    if d[pe:pe + 4] != b"PE\0\0":
        sys.exit("extract: no PE signature")
    mach, nsec, _ts, symoff, nsyms, optsz, _chars = struct.unpack_from("<HHIIIHH", d, pe + 4)
    if mach != 0x8664:
        sys.exit("extract: not x86-64")
    o = pe + 24
    magic = struct.unpack_from("<H", d, o)[0]
    if magic != 0x20B:
        sys.exit("extract: not PE32+")
    code_size = struct.unpack_from("<I", d, o + 4)[0]
    base = struct.unpack_from("<Q", d, o + 24)[0]
    ndd = struct.unpack_from("<I", d, o + 108)[0]
    dirs = [struct.unpack_from("<II", d, o + 112 + 8 * i) for i in range(ndd)]
    gui = struct.unpack_from("<H", d, o + 68)[0] == 2
    secs = []
    so = o + optsz
    for i in range(nsec):
        h = so + 40 * i
        name = cstr(d[h:h + 8]).decode()
        vsize, va, rawsize, rawptr = struct.unpack_from("<IIII", d, h + 8)
        flags = struct.unpack_from("<I", d, h + 36)[0]
        secs.append((name, va, vsize, flags, d[rawptr:rawptr + rawsize]))
    by = {s[0]: s for s in secs}
    for need in (".text", ".rdata", ".data"):
        if need not in by:
            sys.exit("extract: no section " + need)
    out = bytearray()
    out += MAGIC

    def u64(v):
        out.extend(struct.pack("<Q", v))

    def blob(b):
        u64(len(b))
        out.extend(b)

    def rva_bytes(rva, n):
        for s in secs:
            if s[1] <= rva < s[1] + max(len(s[4]), s[2]):
                off = rva - s[1]
                return s[4][off:off + n]
        sys.exit("extract: rva outside the sections")

    u64(base)
    u64(1 if gui else 0)
    u64(code_size)
    keep = [s for s in secs if s[0] in (".text", ".rdata", ".data")]
    u64(len(keep))
    for name, va, vsize, flags, raw in keep:
        blob(name.encode())
        u64(base + va)
        u64(vsize)
        u64(flags)
        blob(raw)
    # imports: the descriptors of the import directory (rva of the table, dll, names)
    imp_rva, imp_size = dirs[1] if ndd > 1 else (0, 0)
    libs = []
    if imp_rva:
        k = 0
        while True:
            raw = rva_bytes(imp_rva + 20 * k, 20)
            ilt, _ts, _fc, name_rva, iat_rva = struct.unpack("<IIIII", raw)
            if ilt == 0 and name_rva == 0 and iat_rva == 0:
                break
            dll = cstr(rva_bytes(name_rva, 256)).decode()
            names = []
            e = 0
            while True:
                entry = struct.unpack("<Q", rva_bytes(ilt + 8 * e, 8))[0]
                if entry == 0:
                    break
                nm = cstr(rva_bytes(entry + 2, 256))
                names.append(nm)
                e += 1
            libs.append((dll, base + iat_rva, names))
            k += 1
    u64(len(libs))
    for dll, table, names in libs:
        blob(dll.encode())
        u64(table)
        u64(len(names))
        for nm in names:
            blob(nm)
    # local symbols: the COFF table (value = text position, name in the string table)
    syms = []
    if nsyms:
        strbase = symoff + 18 * nsyms
        for k in range(nsyms):
            so2 = symoff + 18 * k
            _z, strx, value, sect, typ, cls, aux = struct.unpack_from("<IIIHHBB", d, so2)
            if cls == 2 and sect == 1 and typ == 0x20:
                syms.append((value, cstr(d[strbase + strx:])))
    u64(len(syms))
    for value, nm in syms:
        u64(value)
        blob(nm)
    # exports: the export directory (its names, functions and ordinals); each text position is from the .text RVA
    text_rva = by[".text"][1]
    exports = []
    exp_rva = dirs[0][0] if ndd > 0 else 0
    if exp_rva:
        nfuncs, nnames, aof, aon, aono = struct.unpack("<IIIII", rva_bytes(exp_rva + 20, 20))
        for i in range(nnames):
            name_rva = struct.unpack("<I", rva_bytes(aon + 4 * i, 4))[0]
            ordinal = struct.unpack("<H", rva_bytes(aono + 2 * i, 2))[0]
            func_rva = struct.unpack("<I", rva_bytes(aof + 4 * ordinal, 4))[0]
            exports.append((func_rva - text_rva, cstr(rva_bytes(name_rva, 256))))
    u64(len(exports))
    for pos, nm in exports:
        u64(pos)
        blob(nm)
    open(dst, "wb").write(bytes(out))


if __name__ == "__main__":
    main()
