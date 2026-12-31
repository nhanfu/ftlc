// The reference for rux/ccplugin: FTLC's own plugin helpers (src/plugin/plugin.cpp, src/plugin/load.cpp), called on
// the scenario read from stdin. It is built with the unity source of FTLC, so every helper is FTLC's own code.
// Protocol: see rux/ccplugin/ccplugin.rux.
#define main ftlc_unity_main
#include "unity.cpp"
#undef main

// The readers of the data plugins (plugins/data), compiled as they are: their parse functions fill a Doc, and their
// FTLC_PLUGIN declarations register csv, json and toml with the registry.
#include "plugins/data/json.cpp"
#include "plugins/data/csv.cpp"
#include "plugins/data/toml.cpp"

#include <cstdio>
#include <cstring>
#include <string>

using namespace Ftl;

// The plugins of this FTLC tree that have registry metadata and no source in the harness (plugins/regex, plugins/sql).
// The harness does not link them, so it registers the same fields here: the name, the literal kind and the provider,
// copied from each plugin's FTLC_PLUGIN declaration.
namespace {
const Plugin::Plugin reg_re{.name = "re", .literals = {"re"}};
const Plugin::Registrar reg_re_r{reg_re};
const Plugin::Plugin reg_sql{.name = "sql", .providers = {".sql"}};
const Plugin::Registrar reg_sql_r{reg_sql};
}

static std::string plugin_name(const Plugin::Plugin* p) { return p ? std::string(p->name) : std::string("none"); }

// The text of a Doc, as ccplugin's docdump.rux writes it: see that file for the format.
static std::string text_of(StringView s) { return std::to_string(s.size()) + ":" + std::string(s); }

static void dump_node(const Plugin::Doc& d, u32 id, std::string& o);

static void dump_value(const Plugin::Doc& d, u32 id, std::string& o) {
    const Plugin::DNode& v = d.nodes[id];
    switch (v.k) {
        case Plugin::DK::Null: o += 'N'; break;
        case Plugin::DK::Bool: o += v.b ? "B1" : "B0"; break;
        case Plugin::DK::Int: o += "I" + std::to_string(v.i); break;
        case Plugin::DK::UInt: o += "U" + std::to_string(v.u); break;
        case Plugin::DK::Float: o += "D" + text_of(d.str(v)); break;
        case Plugin::DK::Str: o += "S" + text_of(d.str(v)) + "!" + std::to_string(v.bad); break;
        case Plugin::DK::Raw: o += "R" + text_of(d.str(v)); break;
        case Plugin::DK::Arr:
            o += '[';
            for (u32 k = 0; k < v.n; ++k) {
                if (k) o += ',';
                dump_node(d, d.kids[v.a + k], o);
            }
            o += ']';
            break;
        case Plugin::DK::Obj:
            o += '{';
            for (u32 k = 0; k < v.n; ++k) {
                if (k) o += ',';
                const Plugin::DNode& c = d.nodes[d.kids[v.a + k]];
                o += "K" + text_of(d.key(c)) + "@" + std::to_string(c.kpos) + "=";
                dump_node(d, d.kids[v.a + k], o);
            }
            o += '}';
            break;
    }
}

static void dump_node(const Plugin::Doc& d, u32 id, std::string& o) {
    dump_value(d, id, o);
    o += "@" + std::to_string(d.nodes[id].pos) + "," + std::to_string(d.nodes[id].len);
}

static std::string unesc_in(const std::string& s) {
    std::string r;
    for (usize i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size() && s[i + 1] == '\\') {
            r += '\\', ++i;
        } else if (s[i] == '\\' && i + 3 < s.size() && s[i + 1] == 'x') {
            r += char(std::stoi(s.substr(i + 2, 2), nullptr, 16)), i += 3;
        } else {
            r += s[i];
        }
    }
    return r;
}

static std::string esc_out(const std::string& s) {
    std::string r;
    for (unsigned char c : s) {
        if (c == '\\') r += "\\\\";
        else if (c < 0x20 || c > 0x7e) {
            char b[8];
            std::snprintf(b, sizeof b, "\\x%02x", c);
            r += b;
        } else r += char(c);
    }
    return r;
}

int main() {
    char line[1 << 16];
    while (std::fgets(line, sizeof line, stdin)) {
        std::string s = line;
        if (!s.empty() && s.back() == '\n') s.pop_back();
        usize tab = s.find('\t');
        if (tab == std::string::npos) continue;
        std::string op = s.substr(0, tab);
        std::string arg = unesc_in(s.substr(tab + 1));
        if (op == "cxx") {
            std::printf("%s\n", esc_out(Plugin::cxx_string(arg)).c_str());
        } else if (op == "json") {
            std::printf("%s\n", esc_out(Plugin::json_string(arg)).c_str());
        } else if (op == "jdoc" || op == "tdoc" || op == "cdoc") {
            // the reader of the format on the argument (the file's bytes); the output is ERR at msg (on an error),
            // else OK with the tree; a CSV file also gets its row and cell of the error
            Plugin::Diags diags;
            Plugin::FileIn in;
            in.path = "input";
            in.bytes = StringView(arg);
            in.diags = &diags;
            Plugin::Doc doc;
            doc.bytes = in.bytes;  // as the loader does (load.cpp) before the reader runs
            if (op == "jdoc") Plugins::Json::parse(in, doc);
            else if (op == "tdoc") Plugins::Toml::parse(in, doc);
            else Plugins::Csv::parse(in, doc);
            std::string out;
            bool failed = false;
            for (const Plugin::Message& m : diags.messages) {
                if (m.severity != Plugin::Severity::Error || failed) continue;
                failed = true;
                out = "ERR " + std::to_string(m.at) + " " + m.text;
            }
            if (op == "cdoc") {
                if (!failed) out = "OK";
                out += " ";
                dump_node(doc, doc.root, out);
                out += " row=" + std::to_string(doc.err_row) + " cell=" + std::to_string(doc.err_cell)
                    + " defer=" + std::to_string(int(doc.err_deferred));
            } else if (failed) {
            } else {
                out = "OK ";
                dump_node(doc, doc.root, out);
            }
            std::printf("%s\n", esc_out(out).c_str());
        } else if (op == "lfile") {
            // read_load_file of the path: OK with the bytes, or ERR with the reason
            String bytes;
            const char* why = read_load_file(arg, bytes);
            std::string out = why ? std::string("ERR ") + why : std::string("OK ") + std::string(bytes);
            std::printf("%s\n", esc_out(out).c_str());
        } else if (op == "lglob") {
            // glob_pattern of the pattern (after byte 0x1F) under the base (before it): OK and each path, after a space
            usize sep = arg.find('\x1f');
            if (sep == std::string::npos) continue;
            String base = arg.substr(0, sep);
            std::string pat = arg.substr(sep + 1);
            Vec<String> dirs;
            Vec<String> m = glob_pattern(base, StringView(pat), dirs);
            std::string out = "OK";
            for (const String& p : m) out += " " + std::string(p);
            std::printf("%s\n", esc_out(out).c_str());
        } else if (op == "utf8") {
            const u8* b = reinterpret_cast<const u8*>(arg.data());
            std::printf("%zu\n", usize(Plugin::utf8_invalid(b, b + arg.size())));
        } else if (op == "iequal") {
            usize sep = arg.find('\x1f');
            std::string a = arg.substr(0, sep), b = sep == std::string::npos ? "" : arg.substr(sep + 1);
            std::printf("%d\n", int(Plugin::iequal(a, b)));
        } else if (op == "keyword") {
            std::printf("%d\n", int(is_c_cxx_keyword(arg)));
        } else if (op == "project") {
            std::printf("%s\n", esc_out(Plugin::project(arg)).c_str());
        } else if (op == "field") {
            std::printf("%s\n", esc_out(Plugin::field_name(arg)).c_str());
        } else if (op == "isglob") {
            std::printf("%d\n", int(is_load_pattern(arg)));
        } else if (op == "cmatch") {
            usize sep = arg.find('\x1f');
            std::string p = arg.substr(0, sep), n = sep == std::string::npos ? "" : arg.substr(sep + 1);
            std::printf("%d\n", int(component_matches(p, n)));
        } else if (op == "dbl" || op == "flt") {
            bool ok = false;
            double d = 0;
            if (op == "dbl") {
                ok = Plugin::parse_double(arg, &d);
            } else {
                float f = 0;
                ok = Plugin::parse_float(arg, &f);
                d = f;
            }
            u64 bits = 0;
            std::memcpy(&bits, &d, sizeof bits);
            std::printf("%016llx %d\n", static_cast<unsigned long long>(bits), int(ok));
        } else if (op == "bind") {
            usize sep = arg.find('\x1f');
            std::string key = arg.substr(0, sep);
            std::vector<std::string> parts;
            if (sep != std::string::npos) {
                usize st = sep + 1;
                while (true) {
                    usize e = arg.find('\x1f', st);
                    parts.push_back(arg.substr(st, e == std::string::npos ? std::string::npos : e - st));
                    if (e == std::string::npos) break;
                    st = e + 1;
                }
            }
            Vec<StringView> fields;
            for (const std::string& f : parts) fields.push_back(StringView(f));
            usize fi = Plugin::bind_field(fields, StringView(key));
            long long r = fi == ~usize{0} ? -1 : fi == ~usize{1} ? -2 : static_cast<long long>(fi);
            std::printf("%lld\n", r);
        } else if (op == "number") {
            bool neg = false, isf = false;
            u64 mag = 0;
            int r = Plugin::parse_number(arg, &neg, &mag, &isf);
            std::printf("%d %d %d", r, int(neg), int(isf));
            if (r == 1 && !isf) std::printf(" %llu", static_cast<unsigned long long>(mag));
            std::printf("\n");
        } else if (op == "trim") {
            std::printf("%s\n", esc_out(std::string(Plugin::trim(arg))).c_str());
        } else if (op == "rname") {
            std::printf("%s\n", plugin_name(Plugin::find(arg)).c_str());
        } else if (op == "rlit") {
            std::printf("%s\n", plugin_name(Plugin::find_literal(arg)).c_str());
        } else if (op == "rload") {
            std::printf("%s\n", plugin_name(Plugin::find_loader(arg)).c_str());
        } else if (op == "rprov") {
            const char* ext = nullptr;
            const Plugin::Plugin* p = Plugin::find_provider(arg, &ext);
            std::printf("%s\n", p ? (std::string(p->name) + " " + ext).c_str() : "none");
        } else if (op == "wset") {
            usize sep = arg.find('\x1f');
            std::string flag = sep == std::string::npos ? std::string() : arg.substr(sep + 1);
            if (sep == std::string::npos || (flag != "0" && flag != "1")) {
                std::fprintf(stderr, "set_warnings: the flag must be 0 or 1\n");
                std::fflush(stdout);
                return 2;
            }
            std::printf("%d\n", int(Plugin::set_warnings(arg.substr(0, sep), flag == "1")));
        } else if (op == "won") {
            const Plugin::Plugin* p = Plugin::find(arg);
            if (!p) std::printf("none\n");
            else std::printf("%d\n", int(Plugin::warnings_on(p)));
        } else if (op == "wflag") {
            const Plugin::Plugin* p = Plugin::find(arg);
            const char* f = p ? Plugin::warning_flag(p) : nullptr;
            std::printf("%s\n", f ? f : "none");
        } else {
            // an operation that is not known is refused, as ccplugin does (status 3), never ignored
            std::fprintf(stderr, "unknown operation: %s\n", op.c_str());
            std::fflush(stdout);
            return 3;
        }
    }
    return 0;
}
