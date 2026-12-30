// Reference harness for ccformat.rux: FTLC's own brace formatter, src/support/format.h, run unchanged on the cases of
// the input text. Build with ref/build.sh (it passes the FTLC source tree; nothing of FTLC is copied here).
//
// Input, one case per line (LF ends a line; the last line may lack it):
//   FORMAT <TAB> ARG <TAB> ARG ...
// FORMAT and every string argument are written with these escapes: \\ (a backslash), \t (tab), \n (line feed),
// \xHH (any byte). The arguments are
//   i:N   int (32 bit, signed)           u:N   unsigned int (32 bit)
//   l:N   long (64 bit, signed)          L:N   unsigned long (64 bit)
//   c:N   char (-128..127; the output is its low byte)
//   s:TEXT  a string_view of the escaped text (it may hold NUL bytes)
//   p:TEXT  a const char* of the escaped text (read up to its first NUL, as FTLC does)
//   n     a null const char* (prints "(null)")
// N is an optional '-' (not for u and L) followed by decimal digits.
// Output, one line per case: the text FTLC's fmt_emit produced, escaped as the input (\\, \t, \n, \xHH for a byte
// below 0x20 or from 0x7f up). A malformed line (a number out of range, a bad escape, ...) ends the harness with
// status 2; the lines before it have been written already.
//
// The cases that FTLC refuses at compile time (a lone brace, a count mismatch) are not run here: FTLC's checker is
// consteval, so the harness cannot call it on runtime input; ref/static_check.cpp checks those rules instead.
#include "support/format.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

using namespace Ftl;

namespace {

struct Sink {
    std::string s;
    void put(const char* p, usize n) { s.append(p, n); }
};

// the bytes of an escaped field, or false on a bad escape
bool unescape(const std::string& in, std::string& out) {
    out.clear();
    for (usize i = 0; i < in.size(); ++i) {
        char c = in[i];
        if (c != '\\') {
            out.push_back(c);
            continue;
        }
        if (i + 1 >= in.size()) return false;
        char e = in[++i];
        if (e == '\\') out.push_back('\\');
        else if (e == 't') out.push_back('\t');
        else if (e == 'n') out.push_back('\n');
        else if (e == 'x') {
            if (i + 2 >= in.size()) return false;
            auto hex = [](char h) -> int {
                if (h >= '0' && h <= '9') return h - '0';
                if (h >= 'a' && h <= 'f') return h - 'a' + 10;
                return -1;
            };
            int hi = hex(in[i + 1]), lo = hex(in[i + 2]);
            if (hi < 0 || lo < 0) return false;
            out.push_back(char(hi * 16 + lo));
            i += 2;
        } else return false;
    }
    return true;
}

std::string escape(const std::string& s) {
    static const char digits[] = "0123456789abcdef";
    std::string r;
    for (unsigned char c : s) {
        if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else if (c == '\t') r += "\\t";
        else if (c < 0x20 || c >= 0x7f) {
            r += "\\x";
            r.push_back(digits[c >> 4]);
            r.push_back(digits[c & 15]);
        } else r.push_back(char(c));
    }
    return r;
}

// the decimal number of a field value: optional '-' (only when signed), then digits, within the 64 bit range
bool number(const std::string& v, bool is_signed, long long& out_s, unsigned long long& out_u) {
    if (v.empty()) return false;
    usize i = 0;
    bool neg = false;
    if (v[0] == '-') {
        if (!is_signed) return false;
        neg = true;
        i = 1;
    }
    if (i >= v.size()) return false;
    for (usize k = i; k < v.size(); ++k)
        if (v[k] < '0' || v[k] > '9') return false;
    errno = 0;
    if (is_signed) {
        long long x = std::strtoll(v.c_str(), nullptr, 10);
        if (errno == ERANGE) return false;
        out_s = x;
    } else {
        unsigned long long x = std::strtoull(v.c_str(), nullptr, 10);
        if (errno == ERANGE) return false;
        out_u = x;
    }
    return true;
}

}  // namespace

int main() {
    std::string line;
    std::string text;
    std::deque<std::string> pool;  // the decoded string arguments, stable addresses
    while (std::getline(std::cin, line)) {
        std::vector<std::string> fields;
        usize b = 0;
        for (;;) {
            usize t = line.find('\t', b);
            fields.push_back(line.substr(b, t == std::string::npos ? std::string::npos : t - b));
            if (t == std::string::npos) break;
            b = t + 1;
        }
        std::string fmt;
        if (!unescape(fields[0], fmt)) return 2;
        pool.clear();
        std::vector<FmtArg> args;
        for (usize f = 1; f < fields.size(); ++f) {
            const std::string& fd = fields[f];
            if (fd == "n") {
                args.push_back(FmtArg(static_cast<const char*>(nullptr)));
                continue;
            }
            if (fd.size() < 2 || fd[1] != ':') return 2;
            char k = fd[0];
            std::string val = fd.substr(2);
            long long s = 0;
            unsigned long long u = 0;
            switch (k) {
            case 'i':
                if (!number(val, true, s, u) || s < INT32_MIN || s > INT32_MAX) return 2;
                args.push_back(FmtArg(int(s)));
                break;
            case 'u':
                if (!number(val, false, s, u) || u > UINT32_MAX) return 2;
                args.push_back(FmtArg(unsigned(u)));
                break;
            case 'l':
                if (!number(val, true, s, u)) return 2;
                args.push_back(FmtArg(static_cast<long long>(s)));
                break;
            case 'L':
                if (!number(val, false, s, u)) return 2;
                args.push_back(FmtArg(static_cast<unsigned long long>(u)));
                break;
            case 'c':
                if (!number(val, true, s, u) || s < -128 || s > 127) return 2;
                args.push_back(FmtArg(char(s)));
                break;
            case 's': {
                std::string d;
                if (!unescape(val, d)) return 2;
                pool.push_back(d);
                args.push_back(FmtArg(StringView(pool.back())));
                break;
            }
            case 'p': {
                std::string d;
                if (!unescape(val, d)) return 2;
                pool.push_back(d);
                args.push_back(FmtArg(static_cast<const char*>(pool.back().c_str())));
                break;
            }
            default: return 2;
            }
        }
        if (args.empty()) args.push_back(FmtArg(0));  // fmt_emit reads args only at a brace
        Sink out;
        fmt_emit(out, fmt.c_str(), args.data());
        std::cout << escape(out.s) << '\n';
    }
    return 0;
}
