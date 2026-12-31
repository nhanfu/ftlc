// Reference for cccache.rux: the function commands of README.md on FTLC's own src/driver/cache.cpp, src/support/track.h
// and src/support/hash.h, unchanged. (The two cache commands are compared with the ftlc binary.)
#include "support/common.h"
#include "support/support.cpp"
#include "driver/cache.cpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace Ftl;
namespace C = Ftl::BuildCache;

namespace {

struct Func {
    String key, code, reused;
};
struct Records {
    C::Result result;
    Vec<Track::Entry> deps;
    Vec<C::Candidate> cands;
    Vec<Func> funcs;
};

[[noreturn]] void bad(int code) { std::exit(code); }

String all_stdin() {
    String s;
    char buf[65536];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) s.append(buf, n);
    return s;
}

int unhex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    bad(2);
}

Hash128 key(const String& t) {
    if (t.size() != 32) bad(2);
    Hash128 h;
    for (int i = 0; i < 16; ++i) h.hi = h.hi << 4 | u64(unhex(t[i])), h.lo = h.lo << 4 | u64(unhex(t[16 + i]));
    return h;
}

struct Line {
    StringView s;
    String tok() {
        while (!s.empty() && s[0] == ' ') s.remove_prefix(1);
        if (s.empty()) bad(2);
        String t;
        if (s[0] != '"') {
            usize n = std::min(s.find(' '), s.size());
            t = s.substr(0, n);
            s.remove_prefix(n);
            return t;
        }
        usize p = 1;
        for (; p < s.size() && s[p] != '"'; ++p) {
            char c = s[p];
            if (c == '\\') {
                c = s.at(++p);
                if (c == 'x') c = char(unhex(s.at(p + 1)) * 16 + unhex(s.at(p + 2))), p += 2;
            }
            t += c;
        }
        if (p >= s.size()) bad(2);
        s.remove_prefix(p + 1);
        return t;
    }
    char one() {
        String t = tok();
        if (t.size() != 1) bad(2);
        return t[0];
    }
};

Records records() {
    Records r;
    String text = all_stdin();
    for (usize a = 0; a < text.size();) {
        usize b = std::min(text.find('\n', a), text.size());
        Line l{StringView(text).substr(a, b - a)};
        a = b + 1;
        if (l.s.empty() || l.s[0] == '#') continue;
        String t = l.tok();
        if (t == "err") r.result.err = l.tok();
        else if (t == "plugin_dir") r.result.plugin_dir = l.tok();
        else if (t == "emitters") r.result.emitters = l.one() & 1;
        else if (t == "output") {
            C::Output o;
            o.kind = l.one(), o.path = l.tok(), o.bytes = l.tok(), o.plugin = l.tok();
            r.result.outputs.push_back(o);
        } else if (t == "dep") {
            Track::Entry e;
            e.kind = Track::Kind(l.one()), e.path = l.tok(), e.value = l.tok();
            r.deps.push_back(e);
        } else if (t == "candidate") {
            r.cands.push_back({r.deps, key(l.tok())});
            r.deps.clear();
        } else if (t == "func") {
            Func f;
            f.key = l.tok(), f.code = l.tok(), f.reused = l.tok();
            r.funcs.push_back(f);
        } else bad(2);
    }
    return r;
}

void quoted(StringView s) {
    std::putchar('"');
    for (char c : s) {
        if (c == '"' || c == '\\') std::putchar('\\'), std::putchar(c);
        else if (u8(c) < 32 || u8(c) > 126) std::printf("\\x%02x", u8(c));
        else std::putchar(c);
    }
    std::putchar('"');
}

void dump(const C::Result& r) {
    std::printf("err "), quoted(r.err), std::printf("\nplugin_dir "), quoted(r.plugin_dir);
    std::printf("\nemitters %d\n", int(r.emitters));
    for (const C::Output& o : r.outputs) {
        std::printf("output "), quoted(StringView(&o.kind, 1)), std::printf(" "), quoted(o.path);
        std::printf(" "), quoted(o.bytes), std::printf(" "), quoted(o.plugin), std::printf("\n");
    }
}

int line(StringView s) {
    std::fwrite(s.data(), 1, s.size(), stdout);
    std::putchar('\n');
    return 0;
}
int put(StringView s) {
    std::fwrite(s.data(), 1, s.size(), stdout);
    return 0;
}
int say_bad() {
    std::printf("bad\n");
    return 1;
}

}

int main(int argc, char** argv) {
    if (argc < 2) bad(2);
    String c = argv[1];
    auto need = [&](int n) {
        if (argc != n + 2) bad(2);
    };
    if (c == "hash") return need(0), line(hash128(all_stdin()).hex());
    if (c == "encode-result") return need(0), put(C::encode(records().result));
    if (c == "decode-result") {
        C::Result r;
        if (!C::decode(all_stdin(), r)) return say_bad();
        return dump(r), 0;
    }
    if (c == "encode-manifest") return need(0), put(C::encode(records().cands));
    if (c == "decode-manifest") {
        Vec<C::Candidate> cs;
        if (!C::decode(all_stdin(), cs)) return say_bad();
        for (const C::Candidate& cand : cs) {
            for (const Track::Entry& e : cand.deps) {
                char k = char(e.kind);
                std::printf("dep "), quoted(StringView(&k, 1)), std::printf(" "), quoted(e.path);
                std::printf(" "), quoted(e.value), std::printf("\n");
            }
            std::printf("candidate %s\n", cand.result.hex().c_str());
        }
        return 0;
    }
    if (c == "encode-pack") return need(0), put(C::encode_pack(records().funcs));
    if (c == "decode-pack") {
        UnorderedMap<String, StringView> m;
        String data = all_stdin();
        if (!C::decode_pack(data, m)) return say_bad();
        Vec<String> keys;
        for (auto& [k, v] : m) keys.push_back(k);
        std::sort(keys.begin(), keys.end());
        for (const String& k : keys)
            std::printf("func "), quoted(k), std::printf(" "), quoted(m[k]), std::printf(" \"\"\n");
        return 0;
    }
    if (c == "result-key") return need(1), line(C::result_key(key(argv[2]), records().deps).hex());
    if (c == "observe") return need(2), line(C::observe({Track::Kind(argv[2][0]), argv[3], ""}));
    if (c == "sig") return need(2), line(Track::stat_sig(argv[3], argv[2][0] == '1'));
    if (c == "read-value") return need(1), line(Track::read_value(argv[2], all_stdin()));
    if (c == "config") {
        need(2);
        C::Config f = C::config(argv[2][0] == '-' ? -1 : argv[2][0] - '0', argv[3][0] == '1');
        std::printf("%d ", int(f.enabled)), quoted(f.dir), std::printf(" %llu\n", (unsigned long long)f.max_bytes);
        return 0;
    }
    C::Config cfg = C::config(-1, true);
    if (cfg.dir.empty()) bad(2);
    if (c == "entry") return need(2), line(C::entry_path(cfg, argv[2][0], key(argv[3])));
    if (c == "mark") return need(0), C::mark(cfg), line(C::marked(cfg) ? "1" : "0");
    if (c == "put") return need(1), line(C::put_atomic(argv[2], all_stdin()) ? "1" : "0");
    if (c == "lookup") {
        need(1);
        C::Result r;
        if (!C::lookup(cfg, key(argv[2]), r)) return std::printf("miss\n"), 1;
        return dump(r), 0;
    }
    if (c == "store") {
        need(1);
        Records r = records();
        return C::store(cfg, key(argv[2]), r.deps, r.result), 0;
    }
    if (c == "evict") return need(0), C::evict(cfg), 0;
    if (c == "count") {
        need(1);
        int w = argv[2][0] - '0';
        if (w < 0 || w > 2) bad(2);
        return C::count_outcome(cfg, w), 0;
    }
    if (c == "totals") {
        need(0);
        u64 v[3] = {};
        C::stats_totals(cfg, v);
        std::printf("%llu %llu %llu\n", (unsigned long long)v[0], (unsigned long long)v[1], (unsigned long long)v[2]);
        return 0;
    }
    if (c == "build-id") return need(0), line(C::build_id(cfg));
    return 2;
}
