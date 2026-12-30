// Reference for rux/ccsemver: FTLC's own src/driver/semver.h, included unchanged, run on the same cases.
// Input and output are those of ccsemver.rux (see its header); the line and input limits and the exit statuses are the
// same too, so the two programs can be compared byte for byte, status included.
#include "driver/semver.h"

#include <cstdio>
#include <iostream>
#include <iterator>
#include <string>

int main() {
    std::string in((std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>());
    if (in.size() > 1000000) return 3;
    std::string out;
    std::size_t ls = 0;
    while (ls < in.size()) {
        std::size_t le = in.find('\n', ls);
        if (le == std::string::npos) le = in.size();
        std::string_view line(in.data() + ls, le - ls);
        if (line.size() > 1024) return 3;
        if (line.size() < 2 || line[1] != '\t') return 2;
        if (line[0] == 'V') {
            out += Ftl::Semver::valid(line.substr(2)) ? "valid 1\n" : "valid 0\n";
        } else if (line[0] == 'C') {
            std::string_view rest = line.substr(2);
            std::size_t t = rest.find('\t');
            if (t == std::string_view::npos) return 2;
            int c = Ftl::Semver::compare(rest.substr(0, t), rest.substr(t + 1));
            out += "compare " + std::to_string(c) + "\n";
        } else {
            return 2;
        }
        ls = le + 1;
    }
    std::fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
