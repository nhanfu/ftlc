// The reference for rux/ccplugin: FTLC's own plugin helpers (src/plugin/plugin.cpp, src/plugin/load.cpp), called on
// the scenario read from stdin. It is built with the unity source of FTLC, so every helper is FTLC's own code.
// Protocol: see rux/ccplugin/ccplugin.rux.
#define main ftlc_unity_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>
#include <string>

using namespace Ftl;

// The plugins of this FTLC tree that have registry metadata (plugins/data, plugins/regex, plugins/sql). The reference
// harness does not link the plugins, so it registers the same fields here: the name, the literal kinds, the loaders and
// the providers, copied from each plugin's FTLC_PLUGIN declaration.
namespace {
const Plugin::Plugin reg_csv{.name = "csv", .loaders = {".csv"}};
const Plugin::Registrar reg_csv_r{reg_csv};
const Plugin::Plugin reg_json{.name = "json", .loaders = {".json"}};
const Plugin::Registrar reg_json_r{reg_json};
const Plugin::Plugin reg_re{.name = "re", .literals = {"re"}};
const Plugin::Registrar reg_re_r{reg_re};
const Plugin::Plugin reg_sql{.name = "sql", .providers = {".sql"}};
const Plugin::Registrar reg_sql_r{reg_sql};
const Plugin::Plugin reg_toml{.name = "toml", .loaders = {".toml"}};
const Plugin::Registrar reg_toml_r{reg_toml};
}

static std::string plugin_name(const Plugin::Plugin* p) { return p ? std::string(p->name) : std::string("none"); }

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
