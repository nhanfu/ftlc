# make_records.py DIR: writes the synthetic --rtmemo records that check.sh gives both mkembeds: one key with two codes
# (left out), one code in two keys (kept once), a name- record in two directories, and a digest.
import os
import sys

d = sys.argv[1]


def put(rel, data):
    with open(os.path.join(d, rel), 'wb') as f:
        f.write(data)


k1, k2, k3 = 'a' * 32, 'b' * 32, 'c' * 32
c1, c2 = '1' * 32, '2' * 32
put('digest', b'abc\n')
put(f'{k1}.{c1}', b'code-one')
put(f'sub/{k2}.{c1}', b'code-two')
put(f'{k2}.{c2}', b'code-three')
put(f'sub2/{k3}.{c1}', b'code-one')
put('name-alpha', b'')
put('sub/name-alpha', b'')
put('name-beta', b'')
