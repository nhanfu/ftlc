// Reference writer for the facts file: FTLC's own src/driver/facts.cpp, unmodified, run on the records of
// one input file (format: rux/ccfacts/README.md). The FTLC driver's main is renamed and unity.cpp (which
// includes driver/facts.cpp) is compiled in, so the hooks (inlined, not_inlined, optimized) and write() are the
// real code. The inputs the writer never sees (IR sizes, loop analysis, codegen numbers) are set directly on
// the same state the real pipeline would have left: the IR sizes and loops are poked into Facts' records, and
// the codegen numbers go through the real Backend::Executable::code_facts via a FuncCode.
// Build with build.sh (it passes the FTLC source tree). Usage: facts_ref INPUT OUTPUT
// Exit: 0 written, 2 input not supported or malformed, 1 an internal failure.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

using namespace Ftl;
using IR::Inst;
using IR::Block;
using IR::Module;
using IR::Op;
namespace Facts = IR::Facts;

namespace {

std::vector<std::string> split_tabs(const std::string& s) {
    std::vector<std::string> out;
    usize start = 0;
    for (;;) {
        usize t = s.find('\t', start);
        out.push_back(s.substr(start, t == std::string::npos ? std::string::npos : t - start));
        if (t == std::string::npos) return out;
        start = t + 1;
    }
}

[[noreturn]] void fail_input(usize n, const char* why) {
    std::fprintf(stderr, "facts_ref: input line %zu: %s\n", n, why);
    std::exit(2);
}

// a number that may be negative (exc, and the number of a system call)
long num(usize n, const std::string& s) {
    char* end = nullptr;
    long v = std::strtol(s.c_str(), &end, 10);
    if (s.empty() || *end) fail_input(n, "expected an integer");
    return v;
}

// a non-negative number
long nn(usize n, const std::string& s) {
    long v = num(n, s);
    if (v < 0) fail_input(n, "expected a non-negative integer");
    return v;
}

// a comma-separated list of words from `allowed` (exactly these); "-" is the empty list
bool check_words(usize n, const std::string& list, std::initializer_list<const char*> allowed) {
    if (list == "-") return true;
    usize s = 0;
    for (usize i = 0; i <= list.size(); ++i) {
        if (i == list.size() || list[i] == ',') {
            std::string w = list.substr(s, i - s);
            bool ok = false;
            for (const char* a : allowed) ok |= w == a;
            if (!ok) fail_input(n, "unknown word in a list");
            s = i + 1;
        }
    }
    return true;
}

// comma-separated flag list; "-" is empty
bool has_flag(const std::string& list, const char* flag) {
    if (list == "-") return false;
    std::string w = "," + list + ",";
    return w.find(std::string(",") + flag + ",") != std::string::npos;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    std::ifstream in(argv[1]);
    if (!in) return 2;
    std::vector<std::string> lines;
    for (std::string ln; std::getline(in, ln);) {
        if (ln.empty() || ln[0] == '#') fail_input(lines.size() + 1, "empty or comment line");
        lines.push_back(ln);
    }
    for (const std::string& ln : lines)
        for (unsigned char c : ln)
            if (c >= 0x80) fail_input(1, "not ASCII");
    if (lines.empty() || lines[0] != "ftlc-facts-in\t1") fail_input(1, "missing the ftlc-facts-in 1 header");

    int opt = 0;
    i64 exc = -1;
    std::string src_file;
    long src_lines = 0;
    int opt_seen = 0, exc_seen = 0, src_seen = 0;
    Module m;
    std::vector<IR::Function*> fns;
    std::vector<std::vector<std::string>> rows;
    for (usize n = 1; n < lines.size(); ++n) rows.push_back(split_tabs(lines[n]));

    // pass 1: header and module-level and function lines
    for (usize k = 0; k < rows.size(); ++k) {
        const auto& r = rows[k];
        usize n = k + 2;
        const std::string& tag = r[0];
        if (tag == "opt") {
            if (r.size() != 2) fail_input(n, "opt takes 1 field");
            ++opt_seen;
            opt = int(nn(n, r[1]));
        } else if (tag == "exc") {
            if (r.size() != 2) fail_input(n, "exc takes 1 field");
            ++exc_seen;
            exc = num(n, r[1]);
            if (exc < -1) fail_input(n, "exc is -1 or an index");
        } else if (tag == "src") {
            if (r.size() != 3) fail_input(n, "src takes 2 fields");
            ++src_seen;
            src_file = r[1];
            if (src_file.empty()) fail_input(n, "src needs a file name");
            src_lines = nn(n, r[2]);
        } else if (tag == "func") {
            if (r.size() != 7) fail_input(n, "func takes 6 fields");
            usize idx = usize(nn(n, r[1]));
            if (idx != fns.size()) fail_input(n, "func indexes must be 0, 1, ... in order");
            IR::Function* f = new IR::Function();
            f->name = r[2];
            f->decl_line = u32(nn(n, r[3]));
            const std::string& fl = r[4];
            check_words(n, fl, {"noinline", "noreturn", "setjmp", "always_inline", "keeps_exc_flag", "fnptr_table",
                                "fnptr_thunk", "undefined", "runtime"});
            if (f->name.empty()) fail_input(n, "a function needs a name");
            for (IR::Function* g : fns)
                if (g->name == f->name) fail_input(n, "function names must be unique");
            if (has_flag(fl, "noinline")) f->attrs |= FnAttr::NoInline;
            if (has_flag(fl, "noreturn")) f->attrs |= FnAttr::NoReturn;
            if (has_flag(fl, "setjmp")) f->calls_setjmp = true;
            if (has_flag(fl, "always_inline")) f->always_inline = true;
            if (has_flag(fl, "keeps_exc_flag")) f->keeps_exc_flag = true;
            if (has_flag(fl, "fnptr_table")) f->fnptr_table.push_back(nullptr);  // only emptiness is read
            if (has_flag(fl, "fnptr_thunk")) f->fnptr_thunk = true;
            if (has_flag(fl, "undefined")) f->undefined = true;
            if (has_flag(fl, "runtime")) f->is_runtime = true;
            long alloc = num(n, r[5]);
            if (alloc < -1 || alloc > 127) fail_input(n, "allocator out of range");
            f->allocator = i8(alloc);
            if (r[6] != "-") Facts::ir_before[f] = u32(nn(n, r[6]));
            fns.push_back(f);
        }
    }
    if (src_seen != 1 || opt_seen != 1 || exc_seen != 1) fail_input(1, "opt, exc and src are required, once each");
    for (IR::Function* f : fns) m.funcs.push_back(f);
    m.exc_flag = exc;
    // The source the locations resolve against: lines 1..src_lines, in the file src_file.
    std::string text;
    for (long k = 0; k < src_lines; ++k) text += "\n";
    set_diag_file(src_file.c_str());
    diag_set_source(text.data(), text.size());

    // pass 2: the records of the optimized functions, in input order
    std::vector<bool> optimized_fn(fns.size(), false);
    std::vector<bool> ended(fns.size(), false);  // a call that __builtin_unreachable follows is the last body line
    std::vector<u32> ir_after(fns.size(), 0);
    std::vector<Block*> body(fns.size(), nullptr);
    for (usize k = 0; k < rows.size(); ++k) {
        const auto& r = rows[k];
        usize n = k + 2;
        const std::string& tag = r[0];
        if (tag == "func" || tag == "opt" || tag == "exc" || tag == "src") continue;
        if (r.size() < 2) fail_input(n, "missing function index");
        usize idx = usize(nn(n, r[1]));
        if (idx >= fns.size()) fail_input(n, "function index out of range");
        IR::Function* f = fns[idx];
        auto new_line = [&](u32 line) {
            f->lines.push_back(line);
            return i32(f->lines.size() - 1);
        };
        auto new_block = [&]() {
            if (!body[idx]) {
                body[idx] = new Block();
                f->blocks.push_back(body[idx]);
            }
            return body[idx];
        };
        auto callee_of = [&](const std::string& s) -> IR::Function* {
            if (s == "-") return nullptr;
            usize c = usize(num(n, s));
            if (c >= fns.size()) fail_input(n, "callee index out of range");
            return fns[c];
        };
        auto detached = [&](u32 line, IR::Function* g) {
            Inst* c = new Inst();
            c->op = Op::Call;
            c->callee = g;
            c->id = new_line(line);
            return c;
        };
        if (tag == "rec") {
            if (r.size() != 6) fail_input(n, "rec takes 5 fields");
            if (optimized_fn[idx]) fail_input(n, "a function has one rec line");
            optimized_fn[idx] = true;
            ir_after[idx] = u32(nn(n, r[2]));
            // the codegen numbers that the real code_facts reads back: the bytes of the code, its frame, its spills
            Backend::FuncCode* code = new Backend::FuncCode();
            code->a.code.resize(usize(nn(n, r[3])));
            code->frame_bytes = u32(nn(n, r[4]));
            code->spill_slots = u32(nn(n, r[5]));
            f->code = code;
            continue;
        }
        if (tag == "call" || tag == "fresh" || tag == "store" || tag == "sys") {
            if (ended[idx]) fail_input(n, "a body line after a call that __builtin_unreachable follows");
        }
        if (tag == "inl") {
            if (r.size() != 4) fail_input(n, "inl takes 3 fields");
            IR::Function* g = callee_of(r[3]);
            if (!g) fail_input(n, "inl needs a callee");
            Facts::inlined(*f, *g, detached(u32(nn(n, r[2])), g));
        } else if (tag == "ref") {
            if (r.size() != 5) fail_input(n, "ref takes 4 fields");
            IR::Function* g = callee_of(r[3]);
            if (!g) fail_input(n, "ref needs a callee");
            Facts::not_inlined(*f, *g, detached(u32(nn(n, r[2])), g), r[4].c_str());
        } else if (tag == "sref") {
            if (r.size() != 10) fail_input(n, "sref takes 9 fields");
            IR::Function* g = callee_of(r[3]);
            if (!g) fail_input(n, "sref needs a callee");
            Facts::SizeRefusal s{};
            s.callee = u32(nn(n, r[4]));
            s.caller = u32(nn(n, r[5]));
            s.caller_cap = u32(nn(n, r[6]));
            s.limit = u32(nn(n, r[7]));
            s.cold_limit = u32(nn(n, r[8]));
            check_words(n, r[9], {"recursive", "cold_site", "in_loop"});
            s.recursive = has_flag(r[9], "recursive");
            s.cold_site = has_flag(r[9], "cold_site");
            s.in_loop = has_flag(r[9], "in_loop");
            Facts::not_inlined(*f, *g, detached(u32(nn(n, r[2])), g), s);
        } else if (tag == "call") {
            if (r.size() != 5) fail_input(n, "call takes 4 fields");
            Inst* c = new Inst();
            c->op = Op::Call;
            c->callee = callee_of(r[3]);
            c->id = new_line(u32(nn(n, r[2])));
            Block* b = new_block();
            c->block = b;
            b->insts.push_back(c);
            if (r[4] != "0" && r[4] != "1") fail_input(n, "unreach is 0 or 1");
            if (r[4] == "1") {
                ended[idx] = true;
                Inst* u = new Inst();
                u->op = Op::Unreachable;
                u->id = new_line(0);
                u->block = b;
                b->insts.push_back(u);
            }
        } else if (tag == "fresh") {
            if (r.size() != 3) fail_input(n, "fresh takes 2 fields");
            Inst* a = new Inst();
            a->op = Op::Copy;
            a->fresh = true;
            a->id = new_line(u32(nn(n, r[2])));
            a->block = new_block();
            a->block->insts.push_back(a);
        } else if (tag == "store") {
            if (r.size() != 4) fail_input(n, "store takes 3 fields");
            Inst* s = new Inst();
            s->op = Op::Store;
            s->id = new_line(u32(nn(n, r[2])));
            Inst* addr = new Inst();
            addr->op = Op::GlobalAddr;
            addr->imm = nn(n, r[3]);
            Inst* one = new Inst();
            one->op = Op::Const;
            one->imm = 1;
            s->ops.push_back(addr);
            s->ops.push_back(one);
            s->block = new_block();
            s->block->insts.push_back(s);
        } else if (tag == "sys") {
            if (r.size() != 4) fail_input(n, "sys takes 3 fields");
            Inst* s = new Inst();
            s->op = Op::Syscall;
            s->imm = asm_imm(AsmOp::Syscall);
            s->id = new_line(u32(nn(n, r[2])));
            if (r[3] != "-") {
                Inst* no = new Inst();
                no->op = Op::Const;
                no->imm = num(n, r[3]);
                s->ops.push_back(no);
            }
            s->block = new_block();
            s->block->insts.push_back(s);
        } else if (tag == "loop") {
            // a loop as the loop analysis and the vectorizer left it: how (vectorized) or why (not), and its line
            if (r.size() != 5) fail_input(n, "loop takes 4 fields");
            // HOW "-" is a loop not vectorized, and WHY is its reason; a vectorized loop has WHY "-"
            if (r[3] != "-" && r[4] != "-") fail_input(n, "a vectorized loop has no reason");
            Facts::Loop l{nullptr, r[4], nullptr, {}, u32(nn(n, r[2])), false};
            if (r[3] != "-") l.how = strdup(r[3].c_str());
            Facts::records[f].loops.push_back(std::move(l));
        } else if (tag == "lref") {
            // a refusal of the last loop of the function (not_vectorized); op "-" is none
            if (r.size() != 6) fail_input(n, "lref takes 5 fields");
            auto& loops = Facts::records[f].loops;
            if (loops.empty()) fail_input(n, "lref before a loop");
            Facts::Refusal x{strdup(r[2].c_str()), strdup(r[3].c_str()), r[4] == "-" ? nullptr : strdup(r[4].c_str()),
                             u32(nn(n, r[5]))};
            loops.back().refused.push_back(x);
        } else {
            fail_input(n, "unknown directive");
        }
    }
    // optimized() in the real pipeline runs after the body; the optimized flag and the calls come from it.
    for (usize k = 0; k < fns.size(); ++k) {
        if (!optimized_fn[k]) continue;
        Facts::optimized(m, *fns[k]);
        // the IR size is measured outside the writer (function_size of the real IR), so the input supplies it
        Facts::records[fns[k]].ir_after = ir_after[k];
    }
    Facts::write(std::string(argv[2]), m, opt);
    return 0;
}
