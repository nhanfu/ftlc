# gen.py DIR: writes the test inputs of check.sh into DIR. For each case NAME it writes NAME.in (the input) and
# NAME.sha256 (the SHA-256 hex digest of the input, from Python's hashlib, an independent implementation).
# The inputs are seeded, so every run gives the same files. Run it with python3 -I.
import hashlib
import os
import random
import sys

out = sys.argv[1]
cases = {}
# lengths around the 16 byte block of hash.h and the 64 byte block of SHA-256, and the 65536 byte read of cchash
for n in [0, 1, 2, 7, 8, 15, 16, 17, 31, 32, 33, 55, 56, 57, 63, 64, 65, 111, 112, 113, 127, 128, 129, 255, 256,
          257, 1000, 4095, 4096, 4097, 65535, 65536, 65537]:
    cases["len%d" % n] = random.Random(n).randbytes(n)
# seeded random lengths
for seed in range(1, 9):
    n = random.Random(1000 + seed).randrange(0, 5000)
    cases["rand%d" % seed] = random.Random(seed).randbytes(n)
# large inputs: longer than the read chunk several times, and one that is not a multiple of anything
cases["big_rand"] = random.Random(77).randbytes(4 * 1048576 + 7)
cases["zeros1M"] = bytes(1 << 20)
cases["abc"] = b"abc"
cases["nist448"] = b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"
cases["nist1M_a"] = b"a" * 1000000
# the NIST value of one million 'a' is known; the check of hashlib itself
assert hashlib.sha256(cases["nist1M_a"]).hexdigest() == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"
for name, data in cases.items():
    with open(os.path.join(out, name + ".in"), "wb") as f:
        f.write(data)
    with open(os.path.join(out, name + ".sha256"), "w") as f:
        f.write(hashlib.sha256(data).hexdigest() + "\n")
print(len(cases))
