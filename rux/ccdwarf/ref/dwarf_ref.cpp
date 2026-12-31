// Reference writer of the DWARF sections: FTLC's own src/os/dwarf.cpp, unmodified, run on the records of one input
// file (format: ../INPUT.md). It also makes such files from a real compile.
//
//   dwarf_ref INPUT OUTPUT             build the structures from the text, call dwarf_sections, write the sections
//   dwarf_ref --dump DUMP REAL ARGS..  run the FTLC driver with ARGS; when it links a program with debug information,
//                                      write the inputs of dwarf_sections to DUMP and what it returned to REAL
//
// build.sh makes unity_dump.inc from FTLC's unity.cpp: the same list of includes, where the definition in dwarf.cpp
// is named dwarf_sections_real and the function below takes the calls of the ELF writer. The line lookup is the real
// diag_line_file on the real tables (the line map, the #line marks and the foreign lines).
// Exit: 0 written, 2 malformed input, 1 an I/O failure.
#define main ftlc_driver_main
#include "unity_dump.inc"
#undef main

#include <sys/syscall.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace Ftl;

namespace {

const char* dump_path = nullptr;
const char* real_path_out = nullptr;
bool fixed_cwd = false;
std::string cwd_text;

bool write_file(const char* path, const std::string& s) {
    std::ofstream f(path, std::ios::binary);
    f.write(s.data(), std::streamsize(s.size()));
    f.close();
    return bool(f);
}

std::string pack(const Vec<Pair<const char*, String>>& parts) {
    std::string out;
    for (auto& [name, bytes] : parts) {
        out += name;
        out += ' ' + std::to_string(bytes.size()) + '\n';
        out.append(bytes.data(), bytes.size());
        out += '\n';
    }
    return out;
}

}  // namespace

// current_dir() is getcwd: the directory of the input file's cwd record, or the real one while a compile runs
extern "C" char* getcwd(char* buf, size_t size) noexcept {
    if (!fixed_cwd) return syscall(SYS_getcwd, buf, size) < 0 ? nullptr : buf;
    if (cwd_text.empty() || cwd_text.size() + 1 > size) return nullptr;
    std::memcpy(buf, cwd_text.c_str(), cwd_text.size() + 1);
    return buf;
}

namespace Ftl {

// inside Ftl, to read the lookup tables of support/diag_render.cpp
static void dump_lookup(std::string& o, std::string (*esc)(StringView)) {
    o += "file\t" + esc(input_path) + "\n";
    if (line_map)
        for (const LineMapEntry& e : *line_map)
            o += "map\t" + std::to_string(e.first) + "\t" + std::to_string(e.orig_line) + "\t" + esc(e.file) + "\n";
    if (line_marks)
        for (const LineMark& m : *line_marks)
            o += "mark\t" + std::to_string(m.from) + "\t" + std::to_string(m.delta) + "\t" + esc(m.file) + "\n";
    for (const ForeignLine& f : foreign_lines) o += "foreign\t" + std::to_string(f.line) + "\t" + esc(f.file) + "\n";
}

static void add_foreign(const std::string& file, u32 line) { foreign_lines.push_back({String(file), line}); }

}  // namespace Ftl

namespace {

std::string esc(StringView s) {
    std::string o;
    for (char c : s) {
        if (c == '\\') o += "\\\\";
        else if (c == '\t') o += "\\t";
        else if (c == '\n') o += "\\n";
        else if (c == '\0') o += "\\0";
        else o += c;
    }
    return o;
}

std::string row(const char* tag, std::initializer_list<i64> v) {
    std::string o = tag;
    for (i64 x : v) o += '\t' + std::to_string(x);
    return o;
}

std::string dump_records(
    const Backend::LinkImage& img, u64 text, const IR::Module& m, const Vec<u64>& glob_addr
) {
    std::string o = "ftlc-dwarf-in\t1\n";
    o += row("img", {i64(text), i64(img.code_size), img.cxx}) + "\n";
    if (img.input) o += "input\t" + esc(img.input) + "\n";
    o += "cwd\t" + esc(current_dir()) + "\n";
    dump_lookup(o, esc);
    for (const IR::DebugType& t : m.debug_types) {
        o += row("type", {t.kind, t.encoding, t.size, t.elem, t.count, t.lib_string}) + "\t" + esc(t.name) + "\n";
        for (const auto& b : t.members)
            o += row("mem", {b.type, b.offset, b.bit_width, b.bit_offset, b.base}) + "\t" + esc(b.name) + "\n";
    }
    for (const Backend::FuncDebug& d : img.funcs) {
        o += row("fn", {d.start, d.entry, d.end, d.has_cfi, d.outermost});
        if (d.func)
            o += row("", {d.func->decl_line, (d.func->attrs & FnAttr::Internal) != 0}) + "\t" + esc(d.func->name);
        o += "\n";
        for (auto [pos, line] : d.lines) o += row("ln", {pos, line}) + "\n";
        for (const Backend::CfiRow& r : d.cfi) o += row("cf", {r.at, r.cfa_off, r.cfa_reg, r.saved}) + "\n";
        for (auto [reg, off] : d.saves) o += row("sv", {reg, off}) + "\n";
        for (i32 v : d.var_off) o += (v == Backend::no_var_off ? std::string("vo\t-") : row("vo", {v})) + "\n";
        if (d.func)
            for (const IR::DebugVar& v : d.func->debug_vars)
                o += row("var", {v.type, v.round, v.at, v.param, v.indirect, v.slot != nullptr}) + "\t" + esc(v.name)
                    + "\n";
    }
    for (usize k = 0; k < m.globals.size(); ++k)
        o += (k < glob_addr.size() ? row("glob", {i64(glob_addr[k])}) : std::string("glob\t-")) + "\t"
            + esc(m.globals[k].name) + "\n";
    for (auto [g, t] : m.debug_globals) o += row("dbg", {g, t}) + "\n";
    return o;
}

}  // namespace

namespace Ftl::Backend {

Vec<Pair<const char*, String>> dwarf_sections(
    const LinkImage& img, u64 text, const IR::Module& m, const Vec<u64>& glob_addr
) {
    auto out = dwarf_sections_real(img, text, m, glob_addr);
    if (dump_path
        && !(write_file(dump_path, dump_records(img, text, m, glob_addr)) && write_file(real_path_out, pack(out)))) {
        std::fprintf(stderr, "dwarf_ref: cannot write the dump\n");
        std::exit(1);
    }
    return out;
}

}  // namespace Ftl::Backend

namespace {

usize line_no = 0;

[[noreturn]] void bad(const char* why) {
    std::fprintf(stderr, "dwarf_ref: line %zu: %s\n", line_no, why);
    std::exit(2);
}

// a decimal number: an optional '-', then 1 to 18 digits
i64 num(const std::string& s, i64 lo, i64 hi) {
    usize i = !s.empty() && s[0] == '-';
    if (s.size() == i || s.size() - i > 18) bad("number expected");
    i64 v = 0;
    for (usize k = i; k < s.size(); ++k) {
        if (s[k] < '0' || s[k] > '9') bad("number expected");
        v = v * 10 + (s[k] - '0');
    }
    if (i) v = -v;
    if (v < lo || v > hi) bad("number out of range");
    return v;
}

constexpr i64 any = 999999999999999999, u32_max = 0xffffffff, frame_max = i64{1} << 30;

String text_of(const std::string& s, bool path) {
    String o;
    for (usize i = 0; i < s.size(); ++i) {
        if (s[i] == '\0') bad("a 0 byte in a text");
        if (s[i] != '\\') {
            o += s[i];
            continue;
        }
        char c = ++i < s.size() ? s[i] : 0;
        if (c == '\\') o += '\\';
        else if (c == 't') o += '\t';
        else if (c == 'n') o += '\n';
        else if (c == '0' && !path) o += '\0';
        else bad("escape not allowed");
    }
    return o;
}

int run_records(const char* in_path, const char* out_path) {
    std::ifstream f(in_path, std::ios::binary);
    if (!f) return 1;
    std::string all((std::istreambuf_iterator<char>(f)), {});
    static IR::Module m;
    static Backend::LinkImage img;
    static Vec<LineMapEntry> map;
    static Vec<LineMark> marks;
    static Vec<u64> glob_addr;
    static std::deque<String> held;
    static std::deque<IR::Function> fns;
    static IR::Inst slot;
    u64 text = 0;
    usize ntypes = 0;
    bool img_seen = false, cwd_seen = false, input_seen = false, file_seen = false, no_addr = false;
    struct Check {
        usize line;
        i64 type;
    };
    std::vector<Check> type_refs, glob_refs;
    if (!all.empty() && all.back() != '\n') ++line_no, bad("the last line has no line end");
    for (usize at = 0; at < all.size();) {
        usize end = all.find('\n', at);
        ++line_no;
        std::vector<std::string> r;
        for (usize s = at;;) {
            usize t = all.find('\t', s);
            if (t == std::string::npos || t > end) t = end;
            r.push_back(all.substr(s, t - s));
            if (t == end) break;
            s = t + 1;
        }
        at = end + 1;
        const std::string& tag = r[0];
        auto fields = [&](usize n) {
            if (r.size() != n + 1) bad("wrong number of fields");
        };
        auto flag = [&](usize k) { return num(r[k], 0, 1) != 0; };
        auto w32 = [&](usize k) { return u32(num(r[k], 0, u32_max)); };
        auto s32 = [&](usize k) { return i32(num(r[k], INT32_MIN, INT32_MAX)); };
        auto byte = [&](usize k) { return u8(num(r[k], 0, 255)); };
        auto type = [&](usize k) {
            i64 v = num(r[k], -1, INT32_MAX);
            type_refs.push_back({line_no, v});
            return i32(v);
        };
        auto fn = [&]() -> Backend::FuncDebug& {
            if (img.funcs.empty()) bad("no fn line before this line");
            return img.funcs.back();
        };
        if (line_no == 1) {
            if (r.size() != 2 || tag != "ftlc-dwarf-in" || r[1] != "1") bad("not an ftlc-dwarf-in 1 file");
        } else if (tag == "img") {
            fields(3);
            if (img_seen) bad("a second img line");
            img_seen = true;
            text = u64(num(r[1], 0, any)), img.code_size = usize(num(r[2], 0, any)), img.cxx = flag(3);
        } else if (tag == "input") {
            fields(1);
            if (input_seen) bad("a second input line");
            input_seen = true;
            img.input = held.emplace_back(text_of(r[1], true)).c_str();
        } else if (tag == "cwd") {
            fields(1);
            if (cwd_seen) bad("a second cwd line");
            cwd_seen = true;
            cwd_text = text_of(r[1], true);
            if (cwd_text.size() > 4095) bad("directory name too long");
        } else if (tag == "file") {
            fields(1);
            if (file_seen) bad("a second file line");
            file_seen = true;
            set_diag_file(held.emplace_back(text_of(r[1], true)).c_str());
        } else if (tag == "map") {
            fields(3);
            LineMapEntry e{text_of(r[3], true), w32(1), w32(2)};
            if (!map.empty() && e.first < map.back().first) bad("the map lines are not in order");
            map.push_back(e);
        } else if (tag == "mark") {
            fields(3);
            LineMark k{w32(1), num(r[2], -any, any), text_of(r[3], true)};
            if (!marks.empty() && k.from < marks.back().from) bad("the mark lines are not in order");
            marks.push_back(k);
        } else if (tag == "foreign") {
            fields(2);
            add_foreign(std::string(text_of(r[2], true)), w32(1));
        } else if (tag == "type") {
            fields(7);
            IR::DebugType t;
            t.kind = IR::DebugType::Kind(num(r[1], 0, 6)), t.encoding = byte(2), t.size = w32(3), t.elem = type(4);
            t.count = num(r[5], -any, any), t.lib_string = flag(6), t.name = text_of(r[7], false);
            m.debug_types.push_back(t);
            ++ntypes;
        } else if (tag == "mem") {
            fields(6);
            if (m.debug_types.empty()) bad("no type line before this line");
            IR::DebugType::Member b;
            b.type = type(1), b.offset = w32(2), b.bit_width = byte(3), b.bit_offset = byte(4), b.base = flag(5);
            b.name = text_of(r[6], false);
            m.debug_types.back().members.push_back(b);
        } else if (tag == "fn") {
            if (r.size() != 6) fields(8);
            Backend::FuncDebug d;
            d.start = w32(1), d.entry = w32(2), d.end = w32(3), d.has_cfi = flag(4), d.outermost = flag(5);
            if (r.size() == 9) {
                d.func = &fns.emplace_back();
                d.func->decl_line = w32(6);
                if (flag(7)) d.func->attrs |= FnAttr::Internal;
                d.func->name = text_of(r[8], false);
            }
            img.funcs.push_back(std::move(d));
        } else if (tag == "ln") {
            fields(2);
            if (!fn().func) bad("a fn line without a function takes no ln or var line");
            fn().lines.push_back({w32(1), w32(2)});
        } else if (tag == "cf") {
            fields(4);
            fn().cfi.push_back({w32(1), s32(2), byte(3), byte(4)});
        } else if (tag == "sv") {
            fields(2);
            fn().saves.push_back({byte(1), i16(num(r[2], -32768, 32767))});
        } else if (tag == "vo") {
            fields(1);
            fn().var_off.push_back(r[1] == "-" ? Backend::no_var_off : i32(num(r[1], -frame_max, frame_max)));
        } else if (tag == "var") {
            fields(7);
            if (!fn().func) bad("a fn line without a function takes no ln or var line");
            IR::DebugVar v{};
            v.type = type(1), v.round = i32(num(r[2], -frame_max, frame_max)), v.at = s32(3), v.param = flag(4);
            v.indirect = flag(5), v.slot = flag(6) ? &slot : nullptr, v.name = text_of(r[7], false);
            fn().func->debug_vars.push_back(v);
        } else if (tag == "glob") {
            fields(2);
            if (r[1] == "-") no_addr = true;
            else if (no_addr) bad("an address after a glob line without one");
            else glob_addr.push_back(u64(num(r[1], 0, any)));
            IR::Global g;
            g.name = text_of(r[2], false);
            m.globals.push_back(std::move(g));
        } else if (tag == "dbg") {
            fields(2);
            i32 g = i32(num(r[1], 0, INT32_MAX));
            glob_refs.push_back({line_no, g});
            m.debug_globals.push_back({g, type(2)});
        } else {
            bad("unknown record");
        }
    }
    if (!img_seen || !cwd_seen) bad("no img line or no cwd line");
    for (const Check& c : type_refs)
        if (c.type >= i64(ntypes)) line_no = c.line, bad("no such type");
    for (const Check& c : glob_refs)
        if (c.type >= i64(m.globals.size())) line_no = c.line, bad("no such glob");
    set_line_map(&map);
    diag_set_line_marks(&marks);
    fixed_cwd = true;
    std::string out = pack(Backend::dwarf_sections(img, text, m, glob_addr));
    return write_file(out_path, out) ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 4 && !std::strcmp(argv[1], "--dump")) {
        dump_path = argv[2], real_path_out = argv[3];
        argv[3] = argv[0];
        return ftlc_driver_main(argc - 3, argv + 3);
    }
    if (argc != 3) return 2;
    int rc = run_records(argv[1], argv[2]);
    std::fflush(nullptr);
    _exit(rc);
}
