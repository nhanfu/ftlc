// Reference listing: FTLC's own AsmListing::make (src/driver/asm_listing.cpp, unmodified) run on one input
// file of the format documented in rux/cclisting/README.md. The ELF bytes of the input are written to a temporary
// file, and make() runs objdump on that file itself, as the -S option of FTLC does (the lines D, R
// and T of the input, which hold objdump's output for the Rux program, are not used). The listing goes to stdout;
// an error of make() goes to stderr with status 1; a malformed input ends with status 2.
// The FTLC driver's main is renamed so this file provides main instead. Build it with ref/build.sh.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>
#include <unistd.h>

using namespace Ftl;

static int hexval(char c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    String text;
    {
        std::FILE* f = std::fopen(argv[1], "rb");
        if (!f) return 2;
        char buf[65536];
        usize n;
        while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) text.append(buf, n);
        std::fclose(f);
    }
    String header, elf;
    StringSet names;
    bool first = true;
    usize pos = 0;
    while (pos < text.size()) {
        usize nl = text.find('\n', pos);
        if (nl == String::npos) nl = text.size();
        String ln = text.substr(pos, nl - pos);
        pos = nl + 1;
        if (first) {
            if (ln != "asmlisting 1") return 2;
            first = false;
            continue;
        }
        if (ln.size() < 2 || ln[1] != ' ') return 2;
        char tag = ln[0];
        String payload = ln.substr(2);
        if (tag == 'H') header = payload + "\n";
        else if (tag == 'N') names.insert(payload);
        else if (tag == 'E') {
            if (payload.size() % 2) return 2;
            for (usize k = 0; k < payload.size(); k += 2) {
                int hi = hexval(payload[k]), lo = hexval(payload[k + 1]);
                if (hi < 0 || lo < 0) return 2;
                elf += char(hi * 16 + lo);
            }
        } else if (tag != 'D' && tag != 'R' && tag != 'T') return 2;
    }
    String tmp_s = temp_root() + "/asmlisting-ref-XXXXXX";
    std::vector<char> tmpl(tmp_s.begin(), tmp_s.end());
    tmpl.push_back(0);
    int fd = mkstemp(tmpl.data());
    if (fd < 0) return 1;
    usize done = 0;
    while (done < elf.size()) {
        ssize_t w = write(fd, elf.data() + done, elf.size() - done);
        if (w <= 0) return 1;
        done += usize(w);
    }
    close(fd);
    String error;
    String listing = AsmListing().make(String(tmpl.data()), names, header, error);
    unlink(tmpl.data());
    if (!error.empty()) {
        std::fprintf(stderr, "%s\n", error.c_str());
        return 1;
    }
    std::fwrite(listing.data(), 1, listing.size(), stdout);
    return 0;
}
