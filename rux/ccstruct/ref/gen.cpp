// Random control-flow graphs in the format of rux/ccstruct/README.md, from a fixed seed. Only the generator's own
// splitmix64 is used, so the same SEED gives the same files on every machine.
//
// usage: gen SEED COUNT MAXBLOCKS OUTDIR
//   writes OUTDIR/gNNNN.graph for NNNN = 0 .. COUNT-1 (OUTDIR must exist)
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

uint64_t state;

uint64_t next() {
    uint64_t z = (state += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return z ^ (z >> 31);
}

// a number in 0 .. n-1
unsigned below(unsigned n) { return unsigned(next() % n); }

}  // namespace

int main(int argc, char** argv) {
    if (argc != 5) {
        std::fprintf(stderr, "usage: gen SEED COUNT MAXBLOCKS OUTDIR\n");
        return 2;
    }
    state = std::strtoull(argv[1], nullptr, 10);
    unsigned count = unsigned(std::strtoul(argv[2], nullptr, 10));
    unsigned maxb = unsigned(std::strtoul(argv[3], nullptr, 10));
    std::string dir = argv[4];
    for (unsigned g = 0; g < count; ++g) {
        unsigned n = 1 + below(maxb);
        char name[64];
        std::snprintf(name, sizeof name, "/g%04u.graph", g);
        std::FILE* f = std::fopen((dir + name).c_str(), "wb");
        if (!f) {
            std::fprintf(stderr, "gen: cannot write %s%s\n", dir.c_str(), name);
            return 2;
        }
        std::fprintf(f, "# random graph %u of seed %s\n", g, argv[1]);
        for (unsigned b = 0; b < n; ++b) {
            // the kind: mostly branches, some returns and switches
            unsigned r = below(100);
            const char* kind;
            unsigned arity;
            if (r < 30) kind = "br", arity = 1;
            else if (r < 62) kind = "condbr", arity = 2;
            else if (r < 75) kind = "switch", arity = 1 + below(4);
            else if (r < 93) kind = "ret", arity = 0;
            else kind = "unreachable", arity = 0;
            bool phi = below(4) == 0;
            std::fprintf(f, "block %u %s%s", b, kind, phi ? " phi" : "");
            for (unsigned k = 0; k < arity; ++k) {
                // half of the targets are close to the block (loops and breaks), half anywhere
                unsigned t = below(2) ? below(n) : (b + n + below(7) - 3) % n;
                std::fprintf(f, " %u", t);
            }
            std::fprintf(f, "\n");
        }
        std::fclose(f);
    }
    return 0;
}
