// Reference of the include report: FTLC's own include_report (src/driver/include_report.cpp, reached through
// src/unity.cpp, unmodified) run on the input described in INPUT.md, with the diagnostics printed by FTLC's own
// renderer to stderr. The driver's main is renamed so that this file provides main instead.
// Build it with ref/build.sh, which passes the FTLC source tree as FTLC_SRC.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>
#include <string>

using namespace Ftl;

namespace {

// reads all of stdin
std::string read_all() {
    std::string s;
    char buf[65536];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) s.append(buf, n);
    return s;
}

// a cursor over the input; every read that runs past the end, or a malformed number, exits with status 3
struct Cur {
    std::string s;
    size_t p = 0;
    void bad() {
        std::fprintf(stderr, "report reference: malformed input at byte %zu\n", p);
        std::exit(3);
    }
    void expect(const char* w) {
        size_t n = std::strlen(w);
        if (s.compare(p, n, w) != 0) bad();
        p += n;
    }
    long num() {
        size_t b = p;
        if (p < s.size() && s[p] == '-') ++p;
        while (p < s.size() && s[p] >= '0' && s[p] <= '9') ++p;
        if (p == b || p - b > 18) bad();
        return std::strtol(s.substr(b, p - b).c_str(), nullptr, 10);
    }
    void sp() {
        if (p >= s.size() || s[p] != ' ') bad();
        ++p;
    }
    void nl() {
        if (p >= s.size() || s[p] != '\n') bad();
        ++p;
    }
    std::string raw(size_t n) {
        if (p + n > s.size()) bad();
        std::string r = s.substr(p, n);
        p += n;
        return r;
    }
};

}  // namespace

int main() {
    Cur c{read_all()};
    c.expect("ftlc-include-report 1\n");
    c.expect("cxx ");
    bool cxx = c.num() == 1;
    c.nl();
    c.expect("files ");
    long nf = c.num();
    c.nl();
    if (nf < 1) c.bad();
    Vec<IncludeFile> files;
    for (long i = 0; i < nf; ++i) {
        c.expect("file ");
        long hdr = c.num();
        c.sp();
        long pl = c.num();
        c.sp();
        long tl = c.num();
        c.nl();
        IncludeFile f;
        f.header = hdr == 1;
        f.path = String(c.raw(size_t(pl)).c_str(), size_t(pl));
        f.text = String(c.raw(size_t(tl)).c_str(), size_t(tl));
        c.nl();
        files.push_back(std::move(f));
    }
    c.expect("edges ");
    long ne = c.num();
    c.nl();
    Vec<IncludeEdge> edges;
    for (long i = 0; i < ne; ++i) {
        c.expect("edge ");
        long a = c.num();
        c.sp();
        long b = c.num();
        c.sp();
        long l = c.num();
        c.nl();
        edges.push_back({u32(a), u32(b), u32(l)});
    }
    c.expect("map ");
    long nm = c.num();
    c.nl();
    Vec<LineMapEntry> map;
    for (long i = 0; i < nm; ++i) {
        c.expect("entry ");
        long first = c.num();
        c.sp();
        long orig = c.num();
        c.sp();
        long pl = c.num();
        c.nl();
        LineMapEntry e;
        e.first = u32(first);
        e.orig_line = u32(orig);
        e.file = String(c.raw(size_t(pl)).c_str(), size_t(pl));
        c.nl();
        map.push_back(std::move(e));
    }
    if (c.p != c.s.size()) c.bad();

    // the diagnostic state of the driver under -Winclude: colour off, the warning on, and the text of each output
    // line from the map (see INPUT.md)
    diag_set_color(ColorMode::Never);
    diag_set_source("", 0);
    diag_set_warning("include", true);
    diag_resolve_warning_groups(cxx);
    if (map.empty()) {
        set_diag_file(files[0].path.c_str());
        set_line_map(nullptr);
        u32 line = 1;
        for (usize a = 0; a < files[0].text.size(); ++line) {
            usize e = files[0].text.find_first_of("\r\n", a);
            if (e == String::npos) e = files[0].text.size();
            diag_set_line_text(line, files[0].text.substr(a, e - a));
            usize nl = files[0].text.find('\n', a);
            a = nl == String::npos ? files[0].text.size() : nl + 1;
        }
    } else {
        set_diag_file(files[0].path.c_str());
        set_line_map(&map);
        for (usize k = 0; k < map.size(); ++k) {
            u32 end = k + 1 < map.size() ? map[k + 1].first : ~u32{0};
            const IncludeFile* src = nullptr;
            for (const IncludeFile& f : files)
                if (f.path == map[k].file) {
                    src = &f;
                    break;
                }
            if (!src) continue;
            for (u32 out = map[k].first; out < end; ++out) {
                u64 orig = u64{map[k].orig_line} + (out - map[k].first);
                usize a = 0;
                for (u64 l = 1; l < orig && a != String::npos; ++l) {
                    usize e = src->text.find('\n', a);
                    a = e == String::npos ? e : e + 1;
                }
                if (a == String::npos || a > src->text.size()) break;
                usize e = src->text.find_first_of("\r\n", a);
                if (e == String::npos) e = src->text.size();
                diag_set_line_text(out, src->text.substr(a, e - a));
            }
        }
    }
    include_report(files, edges, map.empty() ? nullptr : &map, cxx);
    diag_finish();
}
