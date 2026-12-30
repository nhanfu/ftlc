// Reference hashes: FTLC's own sha256_hex (src/support/sha256.h) and hash128 / Hash128::hex (src/support/hash.h),
// unchanged, run on the bytes of stdin. The output is the output of cchash:
//   sha256 <HEX> <LF>
//   hash128 <HEX> <LF>
// Built with ref/build.sh, which passes the FTLC source tree. Besides the one shot hash, the 128 bit hash is also
// fed to Hasher::add in pieces of 1, 7 and 16 bytes (and in the whole); a difference is reported on stderr and the
// status is 4, because then the one shot value would not be the value of the streaming port.
// support/common.h brings in the using declarations (std::min) that hash.h uses, as FTLC's own sources do.
#include "support/common.h"
#include "support/hash.h"
#include "support/sha256.h"

#include <cstdio>
#include <string>

using namespace Ftl;

int main() {
    std::string data;
    char buf[65536];
    std::size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) data.append(buf, n);
    std::string_view s(data);
    std::printf("sha256 %s\n", sha256_hex(s).c_str());
    Hash128 whole = hash128(s);
    std::printf("hash128 %s\n", whole.hex().c_str());
    int status = 0;
    for (std::size_t piece : {std::size_t{1}, std::size_t{7}, std::size_t{16}}) {
        Hasher h;
        for (std::size_t at = 0; at < s.size(); at += piece) h.add(s.substr(at, piece));
        if (!(h.finish() == whole)) {
            std::fprintf(stderr, "hashref: pieces of %zu bytes give another hash128\n", piece);
            status = 4;
        }
    }
    return status;
}
