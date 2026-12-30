// Reference harness for the FTLC fix-it port: calls FTLC's own fixit.cpp (through unity.cpp, unchanged)
// on the simple text input format described in rux/ccfixit/README.md.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace Ftl;

namespace {

[[noreturn]] void bad(int code) { std::exit(code); }

int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

StringView strip_cr(StringView s) {
    if (!s.empty() && s.back() == '\r') s.remove_suffix(1);
    return s;
}

bool blank_or_comment(StringView ln) {
    usize i = 0;
    while (i < ln.size() && (ln[i] == ' ' || ln[i] == '\t')) ++i;
    return i >= ln.size() || ln[i] == '#';
}

struct LParser {
    StringView line;
    usize pos = 0;
    bool next(String& out) {
        out.clear();
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) ++pos;
        if (pos >= line.size()) return false;
        if (line[pos] == '"') {
            ++pos;
            while (true) {
                if (pos >= line.size()) bad(2);
                char c = line[pos++];
                if (c == '"') return true;
                if (c != '\\') { out += c; continue; }
                if (pos >= line.size()) bad(2);
                char e = line[pos++];
                if (e == 'n') out += '\n';
                else if (e == 'r') out += '\r';
                else if (e == 't') out += '\t';
                else if (e == '\\') out += '\\';
                else if (e == '"') out += '"';
                else if (e == 'x') {
                    if (pos + 2 > line.size()) bad(2);
                    int a = hexval(line[pos]), b = hexval(line[pos + 1]);
                    if (a < 0 || b < 0) bad(2);
                    out += char(a * 16 + b);
                    pos += 2;
                } else bad(2);
            }
        }
        usize b = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t') ++pos;
        out.assign(line.substr(b, pos - b));
        return true;
    }
    bool more() {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) ++pos;
        return pos < line.size();
    }
};

bool parse_u32(const String& s, u32& out) {
    if (s.empty()) return false;
    u64 v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        v = v * 10 + u64(c - '0');
        if (v > 0xffffffffull) return false;
    }
    out = u32(v);
    return true;
}

bool tok_u32(LParser& p, u32& out) {
    String s;
    if (!p.next(s)) return false;
    return parse_u32(s, out);
}

bool tok_bool(LParser& p, bool& out) {
    u32 v = 0;
    if (!tok_u32(p, v) || v > 1) return false;
    out = v != 0;
    return true;
}

void no_more(LParser& p) {
    if (p.more()) bad(2);
}

struct HEdit {
    int kind = 0; // 0 at, 1 token, 2 after, 3 span, 4 include
    u32 line = 0, col = 0, len = 0;
    String text;
};

struct HDiag {
    u32 line = 0, col = 0;
    u32 span_line = 0, span_col = 0, span_len = 0;
    bool has_span = false, insert_after = false;
    bool suggest_only = false, no_preview = false, usable = true;
    String help;
    std::vector<HEdit> edits;
};

struct HMap {
    u32 first = 0, orig = 0;
    String file;
};

struct LineReader {
    const String& text;
    usize pos = 0;
    explicit LineReader(const String& t) : text(t) {}
    bool next(StringView& out) {
        if (pos >= text.size()) return false;
        usize e = text.find('\n', pos);
        if (e == String::npos) e = text.size();
        out = strip_cr(StringView(text).substr(pos, e - pos));
        pos = e + 1;
        return true;
    }
};

struct Config {
    FixMode mode = FixMode::Off;
    ColorMode color = ColorMode::Never;
    DiagFormat format = DiagFormat::Text;
    u32 width = 1;
    bool unit_set = false;
    String unit_path;
    std::vector<String> inputs;
    std::vector<HMap> maps;
    std::vector<SrcLoc> macros;
};

std::vector<LineMapEntry> g_line_map;
String g_unit_src;
String g_empty;

void init_ftlc(Config& cfg) {
    diag_set_color(cfg.color);
    diag_set_format(cfg.format);
    if (cfg.unit_set) {
        if (!read_regular_file(cfg.unit_path, g_unit_src)) bad(2);
        diag_set_source(g_unit_src.data(), g_unit_src.size());
        set_diag_file(cfg.unit_path.c_str());
    } else {
        diag_set_source(g_empty.data(), 0);
    }
    for (usize i = 1; i < cfg.maps.size(); ++i)
        if (cfg.maps[i].first < cfg.maps[i - 1].first) bad(2);
    g_line_map.clear();
    for (const HMap& m : cfg.maps) g_line_map.push_back({m.file, m.first, m.orig});
    set_line_map(&g_line_map);
    diag_fix_set_macro_starts(&cfg.macros);
    std::vector<const char*> ins;
    for (const String& s : cfg.inputs) ins.push_back(s.c_str());
    diag_fix_set_mode(cfg.mode, ins);
}

void process_diag(const Config& cfg, const HDiag& hd) {
    Diagnostic d;
    d.loc = SrcLoc{hd.line, hd.col};
    d.has_span = hd.has_span;
    d.span_at = SrcLoc{hd.span_line, hd.span_col};
    d.span_len = hd.span_len;
    d.insert_after = hd.insert_after;
    d.help = hd.help;
    d.fix_suggest_only = hd.suggest_only;
    d.fix_no_preview = hd.no_preview;
    for (const HEdit& he : hd.edits) {
        DiagFixEdit fe;
        if (he.kind == 0) fe.kind = DiagFixEdit::At;
        else if (he.kind == 1) fe.kind = DiagFixEdit::Token;
        else if (he.kind == 2) fe.kind = DiagFixEdit::AfterToken;
        else if (he.kind == 3) fe.kind = DiagFixEdit::Span;
        else fe.kind = DiagFixEdit::Include;
        fe.at = SrcLoc{he.line, he.col};
        fe.len = he.len;
        fe.text = he.text;
        d.fix.push_back(std::move(fe));
    }
    if (!d.fix.empty()) {
        fix_prepare(d, d.loc, hd.usable);
        String preview;
        u32 w = cfg.format == DiagFormat::Json ? 80u : cfg.width;
        fix_commit(preview, d, w);
        if (cfg.format == DiagFormat::Text && !preview.empty())
            std::fwrite(preview.data(), 1, preview.size(), stderr);
    }
}

} // namespace

int main() {
    String input;
    {
        char buf[65536];
        usize n;
        while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) input.append(buf, n);
    }
    LineReader lr(input);
    Config cfg;
    StringView ln;
    bool inited = false;
    std::vector<HDiag> pending;

    while (lr.next(ln)) {
        if (blank_or_comment(ln)) continue;
        LParser p{ln};
        String cmd;
        if (!p.next(cmd)) continue;
        if (cmd == "diag") {
            if (!inited) { init_ftlc(cfg); inited = true; }
            HDiag hd;
            if (!tok_u32(p, hd.line) || !tok_u32(p, hd.col)) bad(2);
            no_more(p);
            bool ended = false;
            StringView bl;
            while (lr.next(bl)) {
                if (blank_or_comment(bl)) continue;
                LParser q{bl};
                String c;
                if (!q.next(c)) continue;
                if (c == "end") {
                    no_more(q);
                    ended = true;
                    break;
                }
                if (c == "help") {
                    if (!q.next(hd.help)) bad(2);
                    no_more(q);
                } else if (c == "span") {
                    if (!tok_u32(q, hd.span_line) || !tok_u32(q, hd.span_col) || !tok_u32(q, hd.span_len)) bad(2);
                    hd.has_span = true;
                    no_more(q);
                } else if (c == "insert_after") {
                    if (!tok_bool(q, hd.insert_after)) bad(2);
                    no_more(q);
                } else if (c == "suggest_only") {
                    if (!tok_bool(q, hd.suggest_only)) bad(2);
                    no_more(q);
                } else if (c == "no_preview") {
                    if (!tok_bool(q, hd.no_preview)) bad(2);
                    no_more(q);
                } else if (c == "usable") {
                    if (!tok_bool(q, hd.usable)) bad(2);
                    no_more(q);
                } else if (c == "edit") {
                    String kind;
                    if (!q.next(kind)) bad(2);
                    HEdit he;
                    if (kind == "at") {
                        he.kind = 0;
                        if (!tok_u32(q, he.line) || !tok_u32(q, he.col) || !tok_u32(q, he.len) || !q.next(he.text)) bad(2);
                    } else if (kind == "token") {
                        he.kind = 1;
                        if (!tok_u32(q, he.line) || !tok_u32(q, he.col) || !q.next(he.text)) bad(2);
                    } else if (kind == "after") {
                        he.kind = 2;
                        if (!tok_u32(q, he.line) || !tok_u32(q, he.col) || !q.next(he.text)) bad(2);
                    } else if (kind == "span") {
                        he.kind = 3;
                        if (!q.next(he.text)) bad(2);
                    } else if (kind == "include") {
                        he.kind = 4;
                        if (!q.next(he.text)) bad(2);
                    } else bad(2);
                    no_more(q);
                    hd.edits.push_back(std::move(he));
                } else bad(2);
            }
            if (!ended) bad(2);
            process_diag(cfg, hd);
            continue;
        }
        if (inited) bad(2);
        if (cmd == "mode") {
            String v;
            if (!p.next(v)) bad(2);
            no_more(p);
            if (v == "off") cfg.mode = FixMode::Off;
            else if (v == "apply") cfg.mode = FixMode::Apply;
            else if (v == "dryrun") cfg.mode = FixMode::DryRun;
            else bad(2);
        } else if (cmd == "color") {
            String v;
            if (!p.next(v)) bad(2);
            no_more(p);
            if (v == "none") cfg.color = ColorMode::Never;
            else if (v == "always") cfg.color = ColorMode::Always;
            else if (v == "auto") bad(3);
            else bad(2);
        } else if (cmd == "format") {
            String v;
            if (!p.next(v)) bad(2);
            no_more(p);
            if (v == "text") cfg.format = DiagFormat::Text;
            else if (v == "json") cfg.format = DiagFormat::Json;
            else bad(2);
        } else if (cmd == "width") {
            if (!tok_u32(p, cfg.width)) bad(2);
            no_more(p);
        } else if (cmd == "unit") {
            if (cfg.unit_set) bad(2);
            if (!p.next(cfg.unit_path)) bad(2);
            cfg.unit_set = true;
            no_more(p);
        } else if (cmd == "input") {
            String s;
            if (!p.next(s)) bad(2);
            no_more(p);
            cfg.inputs.push_back(std::move(s));
        } else if (cmd == "map") {
            HMap m;
            String line_s, orig_s;
            if (!p.next(line_s) || !p.next(m.file) || !p.next(orig_s)) bad(2);
            no_more(p);
            if (!parse_u32(line_s, m.first) || !parse_u32(orig_s, m.orig)) bad(2);
            cfg.maps.push_back(std::move(m));
        } else if (cmd == "macro") {
            u32 l = 0, c = 0;
            if (!tok_u32(p, l) || !tok_u32(p, c)) bad(2);
            no_more(p);
            cfg.macros.push_back(SrcLoc{l, c});
        } else bad(2);
    }
    if (!inited) init_ftlc(cfg);
    if (diag_fix_mode() == FixMode::Off) {
        if (cfg.format == DiagFormat::Text) {
            String hint;
            fix_hint(hint);
            if (!hint.empty()) {
                std::fwrite(hint.data(), 1, hint.size(), stderr);
                std::fputc('\n', stderr);
            }
        }
    } else {
        diag_fix_finish();
    }
    std::fflush(stdout);
    std::fflush(stderr);
    return 0;
}
