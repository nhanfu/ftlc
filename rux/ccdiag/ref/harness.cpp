// Reference diagnostic renderer: FTLC's own support code (including src/support/diag_render.cpp, unmodified)
// run on a scenario in the format rux/ccdiag/ccdiag.rux documents. Build with ref/build.sh.
#include "support/support.cpp"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace Ftl;

static int fail(int code, int line, const char* why) {
    std::fprintf(stderr, "ccdiag: line %d: %s\n", line, why);
    std::exit(code);
}

static int hexval(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static std::string parse_text(const std::string& in, std::size_t base, std::size_t end) {
    std::string out;
    std::size_t i = base;
    while (i < end) {
        int c = static_cast<unsigned char>(in[i]);
        if (c == '\\' && i + 1 < end) {
            int d = static_cast<unsigned char>(in[i + 1]);
            if (d == 'n') { out.push_back('\n'); i += 2; }
            else if (d == 't') { out.push_back('\t'); i += 2; }
            else if (d == 'r') { out.push_back('\r'); i += 2; }
            else if (d == '\\') { out.push_back('\\'); i += 2; }
            else if (d == '"') { out.push_back('"'); i += 2; }
            else if (d == '\'') { out.push_back('\''); i += 2; }
            else if (d == '0') { out.push_back('\0'); i += 2; }
            else if (d == 'x' && i + 3 < end) {
                int h1 = hexval(static_cast<unsigned char>(in[i + 2]));
                int h2 = hexval(static_cast<unsigned char>(in[i + 3]));
                if (h1 >= 0 && h2 >= 0) { out.push_back(char(h1 * 16 + h2)); i += 4; }
                else { out.push_back('\\'); i += 1; }
            } else { out.push_back('\\'); i += 1; }
        } else { out.push_back(char(c)); i += 1; }
    }
    return out;
}

static std::string parse_quoted(const std::string& in, std::size_t& p, std::size_t end) {
    while (p < end && (in[p] == ' ' || in[p] == '\t')) ++p;
    if (p >= end || in[p] != '"') fail(2, 0, "bad quoted string");
    ++p;
    std::size_t start = p;
    std::string out;
    bool done = false;
    while (p < end && !done) {
        int c = static_cast<unsigned char>(in[p]);
        if (c == '"') { done = true; ++p; }
        else if (c == '\\' && p + 1 < end) {
            int d = static_cast<unsigned char>(in[p + 1]);
            if (d == 'n') { out.push_back('\n'); p += 2; }
            else if (d == 't') { out.push_back('\t'); p += 2; }
            else if (d == 'r') { out.push_back('\r'); p += 2; }
            else if (d == '\\') { out.push_back('\\'); p += 2; }
            else if (d == '"') { out.push_back('"'); p += 2; }
            else if (d == '\'') { out.push_back('\''); p += 2; }
            else if (d == '0') { out.push_back('\0'); p += 2; }
            else if (d == 'x' && p + 3 < end) {
                int h1 = hexval(static_cast<unsigned char>(in[p + 2]));
                int h2 = hexval(static_cast<unsigned char>(in[p + 3]));
                if (h1 >= 0 && h2 >= 0) { out.push_back(char(h1 * 16 + h2)); p += 4; }
                else { out.push_back('\\'); p += 1; }
            } else { out.push_back('\\'); p += 1; }
        } else { out.push_back(char(c)); p += 1; }
    }
    if (!done) fail(2, 0, "bad quoted string");
    (void)start;
    return out;
}

static std::size_t scan_u32(const std::string& in, std::size_t p, std::size_t end) {
    while (p < end && (in[p] == ' ' || in[p] == '\t')) ++p;
    if (p >= end || in[p] < '0' || in[p] > '9') fail(2, 0, "bad number");
    long long v = 0;
    int n = 0;
    while (p < end && in[p] >= '0' && in[p] <= '9') {
        v = v * 10 + (in[p] - '0');
        ++p;
        if (++n > 10 || v > 2147483647LL) fail(2, 0, "bad number");
    }
    // stash through a global-like pair: return packed? callers use parse_u32 helper
    // unused; kept for clarity (the real parser below uses a lambda)
    (void)v;
    return p;
}

struct Eater {
    const std::string& in;
    std::size_t p;
    std::size_t end;
    long long v = 0;
    std::size_t num() {
        p = scan_u32(in, p, end);
        // rescan digits
        std::size_t q = p;
        while (q > 0 && in[q - 1] >= '0' && in[q - 1] <= '9') --q;
        long long x = 0;
        for (std::size_t k = q; k < p; ++k) x = x * 10 + (in[k] - '0');
        v = x;
        return static_cast<std::size_t>(v);
    }
};

static void set_word(std::string& out, std::string* dst, std::size_t base, std::size_t end) {
    out = parse_text(out, base, end);
    (void)dst;
}

int main() {
    std::string in;
    {
        char buf[65536];
        std::size_t n;
        while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) in.append(buf, n);
    }
    String src;
    bool has_src = false;
    std::string file = "<input>";
    ColorMode cmode = ColorMode::Never;
    set_diag_file(file.c_str());
    diag_set_color(cmode);

    auto render = [&](Diagnostic& g) {
        SrcLoc head = head_loc(g);
        String out = render_text(g, head);
        std::fwrite(out.data(), 1, out.size(), stdout);
    };

    Diagnostic* g = nullptr;
    std::size_t pos = 0;
    int lineno = 1;
    while (pos < in.size()) {
        std::size_t ls = pos;
        std::size_t le = ls;
        while (le < in.size() && in[le] != '\n') ++le;
        std::size_t next = (le < in.size() && in[le] == '\n') ? le + 1 : le;
        std::size_t l2 = (le > ls && in[le - 1] == '\r') ? le - 1 : le;
        pos = next;
        std::size_t p = ls;
        while (p < l2 && (in[p] == ' ' || in[p] == '\t')) ++p;
        if (p >= l2 || in[p] == '#') { ++lineno; continue; }
        std::size_t ce = p;
        while (ce < l2 && in[ce] != ' ' && in[ce] != '\t') ++ce;
        std::string cmd = in.substr(p, ce - p);
        std::size_t as = (ce < l2 && (in[ce] == ' ' || in[ce] == '\t')) ? ce + 1 : ce;
        auto rest = [&](std::size_t a) { return parse_text(in, a, l2); };
        if (cmd == "file") {
            file = in.substr(as, l2 - as);
            set_diag_file(file.c_str());
        } else if (cmd == "color") {
            fail(3, lineno, "unsupported feature");
        } else if (cmd == "source" || cmd == "source-noeol") {
            if (g) fail(2, lineno, "directive outside a diagnostic");
            bool noeol = cmd == "source-noeol";
            std::size_t b = pos;
            std::size_t term = std::string::npos;
            std::size_t q = b;
            while (q <= in.size()) {
                std::size_t e = q;
                while (e < in.size() && in[e] != '\n') ++e;
                if (e - q == 7 && in.compare(q, 7, ".source") == 0) {
                    term = q;
                    pos = (e < in.size() && in[e] == '\n') ? e + 1 : e;
                    break;
                }
                q = (e < in.size() && in[e] == '\n') ? e + 1 : e + 1;
                if (q > in.size()) break;
            }
            if (term == std::string::npos) fail(2, lineno, "missing source block");
            std::size_t len = term - b;
            if (noeol && len > 0 && in[b + len - 1] == '\n') --len;
            src = String(in.substr(b, len));
            has_src = true;
            diag_set_source(src.data(), src.size());
        } else if (cmd == "diag") {
            static Diagnostic cur;
            if (g) fail(2, lineno, "unterminated diagnostic");
            cur = Diagnostic{};
            std::size_t w = as;
            while (w < l2 && in[w] != ' ' && in[w] != '\t') ++w;
            std::string sev = in.substr(as, w - as);
            if (sev == "error") cur.severity = DiagSeverity::Error;
            else if (sev == "warning") cur.severity = DiagSeverity::Warning;
            else fail(2, lineno, "bad input");
            g = &cur;
        } else if (cmd == "end") {
            if (!g) fail(2, lineno, "directive outside a diagnostic");
            render(*g);
            g = nullptr;
        } else if (!g) {
            fail(2, lineno, "directive outside a diagnostic");
        } else if (cmd == "loc") {
            Eater e{in, as, l2};
            unsigned long l = e.num();
            unsigned long c = e.num();
            g->loc = SrcLoc{u32(l), u32(c)};
        } else if (cmd == "message") {
            g->message = String(rest(as));
        } else if (cmd == "flag") {
            static std::vector<std::string> flags;
            flags.push_back(rest(as));
            g->flag = flags.back().c_str();
        } else if (cmd == "snippet") {
            std::size_t w = as;
            while (w < l2 && in[w] != ' ' && in[w] != '\t') ++w;
            std::string v = in.substr(as, w - as);
            if (v == "yes") g->snippet = true;
            else if (v == "no") g->snippet = false;
            else fail(2, lineno, "bad input");
        } else if (cmd == "label") {
            g->label = String(rest(as));
        } else if (cmd == "help") {
            g->help = String(rest(as));
        } else if (cmd == "help-after") {
            Eater e{in, as, l2};
            g->help_at = e.num();
        } else {
            fail(3, lineno, "unsupported feature");
        }
        ++lineno;
    }
    if (g) fail(2, lineno, "unterminated diagnostic");
    (void)has_src;
    return 0;
}
