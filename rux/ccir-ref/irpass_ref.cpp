// Reference tool for FTLC's IR passes: compiles one source file with FTLC's
// own front end and lowering, then runs one named IR pass and prints the
// module before and after it.  It includes FTLC's unity.cpp source list with
// only one change: pipeline.cpp's optimize() is renamed, and our own
// Ftl::IR::optimize() takes its place so the normal driver reaches us.
//
// FTLC's sources are not modified.  Build with build.sh.

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define main ftlc_driver_main

#include "targets.h"
#include "support/support.cpp"
#include "plugin/plugin.cpp"
#include "plugin/explain.cpp"
#include "front/predef.cpp"
#include "front/lexer_raw.cpp"
#include "front/preprocess.cpp"
#include "front/lexer.cpp"
#include "front/libimage.cpp"
#include "front/types.cpp"
#include "arch/x64/att_asm.cpp"
#include "plugin/derive.cpp"
#include "front/parser_state.cpp"
#include "front/sema_exprs.cpp"
#include "front/sema_arith_ext.cpp"
#include "front/sema_library.cpp"
#include "front/parse_exprs.cpp"
#include "front/parse_init.cpp"
#include "front/parser.cpp"
#include "front/parse_decls.cpp"
#include "front/parse_stmts.cpp"
#include "front/sema_overload.cpp"
#include "front/sema_classes.cpp"
#include "front/sema_deduce.cpp"
#include "front/sema_templates.cpp"
#include "front/sema_partial_order.cpp"
#include "front/sema_lambdas.cpp"
#include "front/sema_funcptr.cpp"
#include "front/sema_exceptions.cpp"
#include "front/sema_contracts.cpp"
#include "front/sema_consteval.cpp"
#include "front/sema_coroutines.cpp"
#include "plugin/view.cpp"
#include "plugin/collect.cpp"
#include "plugin/load.cpp"
#include "plugin/emit.cpp"
#if defined(FTLC_PLUGINS)
#include "ftlc_plugins.inc"
#endif
#include "front/explain_std.cpp"
#include "front/diagnose.cpp"
#include "front/type_display.cpp"
#include "front/recover.cpp"
#include "front/explain_overload.cpp"
#include "front/warnings.cpp"
#include "front/lint.cpp"
#include "front/lifetime.cpp"
#include "ir/print.cpp"
#include "ir/cfg.cpp"
#if !defined(FTL_OS_LINUX)
#include "ir/host_names.cpp"
#endif
#include "ir/lower.cpp"
#include "ir/alias.cpp"
#include "ir/mem2reg.cpp"
#include "ir/simplify.cpp"
#include "ir/lvn.cpp"
#include "ir/licm.cpp"
#include "ir/memory.cpp"
#include "ir/builtins.cpp"
#include "ir/branches.cpp"
#include "ir/ranges.cpp"
#include "ir/constants.cpp"
#include "ir/register_args.cpp"
#include "ir/prepare_codegen.cpp"

#define optimize ftlc_optimize_impl
#include "ir/pipeline.cpp"
#undef optimize

#include "ir/inline.cpp"
#include "ir/coroutines.cpp"
#include "ir/tailrec.cpp"
#include "ir/ifconvert.cpp"
#include "ir/condchain.cpp"
#include "ir/switch.cpp"
#include "ir/jumpthread.cpp"
#include "ir/exception_flag.cpp"
#include "ir/bitloop.cpp"
#include "ir/unroll_jam.cpp"
#include "ir/widen.cpp"
#include "ir/vectorize.cpp"
#include "ir/promote.cpp"
#include "ir/loadpromote.cpp"
#include "ir/vector_buffers.cpp"
#include "ir/unroll.cpp"
#include "ir/slp.cpp"
#include "ir/narrow.cpp"
#include "ir/storemerge.cpp"
#include "ir/dse.cpp"
#include "ir/extend.cpp"
#include "ir/reassoc.cpp"
#include "ir/unswitch.cpp"
#include "ir/profile.cpp"
#if FTL_STRUCTURE
#include "backend/flowgraph.cpp"
#include "arch/wasm/structure.cpp"
#endif
#if !defined(FTL_ARCH_X64) || defined(FTL_CHECKED)
#include "ir/target_ops.cpp"
#endif
#if defined(FTL_ARCH_X64) || defined(FTL_ARCH_A64)
#include "backend/regalloc.cpp"
#endif
#if defined(FTL_ARCH_X64)
#include "arch/x64/codegen.cpp"
#elif defined(FTL_ARCH_A64)
#include "arch/a64/codegen.cpp"
#elif defined(FTL_ARCH_WASM)
#include "arch/wasm/locals.cpp"
#include "arch/wasm/codegen.cpp"
#endif
#if defined(FTL_OS_LINUX) || defined(FTL_OS_WINDOWS)
#include "os/dwarf.cpp"
#include "os/linux/elf.cpp"
#elif defined(FTL_OS_WASI)
#include "os/wasi/wasm.cpp"
#elif defined(FTL_OS_MACOS)
#include "os/dwarf.cpp"
#include "os/macos/macho.cpp"
#endif
#include "driver/cache.cpp"
#include "driver/include_report.cpp"
#include "driver/facts.cpp"
#include "front/include_expand.cpp"
#include "front/intrinsic_macros.cpp"
#include "driver/asm_listing.cpp"
#include "front/preprocessed_text.cpp"
#include "driver/vscode.cpp"
#include "driver/upgrade.cpp"
#include "driver/main.cpp"
#include "runtime_embed.cpp"
#include "libimage_embed.cpp"
#include "front/unsupported.cpp"

#undef main

namespace Ftl::IR {

namespace {

// Runs fn for every function that has a body.  Function-level passes are
// ordered by m.funcs (the same order print() uses), one function at a time.
template <class F> static void irref_each(Module& m, F&& fn) {
    for (Function* f : m.funcs)
        if (!f->blocks.empty()) fn(*f);
}

static void irref_refresh(Function& f) {
    compute_rpo(f);
    compute_dominators(f);
    compute_loop_depth(f);
}

// The base state every pass sees: compact ids and current CFG analyses.
// This does not otherwise change the IR.
static void irref_base_prep(Module& m) {
    m.optimize_size = false;
    for (Function* f : m.funcs) {
        if (f->blocks.empty()) continue;
        compact_ids(*f);
        irref_refresh(*f);
    }
}

// Prerequisite used by most passes: promote scalar allocas so the lowered
// function is in SSA form, then refresh the analyses and compact ids.
static void irref_prep_ssa(Module& m) {
    irref_each(m, [&](Function& f) { promote_allocas(f); });
    for (Function* f : m.funcs) {
        if (f->blocks.empty()) continue;
        compact_ids(*f);
        irref_refresh(*f);
    }
}

// Prerequisite for passes that read m.written_globals/address_taken_globals.
static void irref_prep_globals(Module& m) {
    irref_prep_ssa(m);
    fold_unwritten_globals(m);
    for (Function* f : m.funcs) {
        if (f->blocks.empty()) continue;
        compact_ids(*f);
        irref_refresh(*f);
    }
}

// The optimization level FTLC's driver passed to optimize().
static int irref_level = 3;

// Mirrors the fold_copies callback pipeline.cpp passes to unroll_loops.
static void irref_fold_copies(Function& g) {
    simplify(g);
    fold_constant_branches(g);
}

static void irref_vectorize(Function& f, const Module& m) {
    u64 isa = isa_of(m.isa, f);
    vectorize_loops(f, (isa & Avx2) != 0, m.zmm, fma_of(m.isa, f), m.optimize_size);
}

static void irref_fill_memset(Module& m, Function& f) {
    Function* memset_fn = nullptr;
    Function* memmove_fn = nullptr;
    for (Function* g : m.funcs)
        if (g->is_runtime && !g->user_body && g->params.size() == 3) {
            if (g->name == "memset") memset_fn = g;
            if (g->name == "memmove") memmove_fn = g;
        }
    fill_loops_as_memset(f, memset_fn, memmove_fn);
}

static void irref_combine_sincos(Function& f, const Module& m) {
    Function* both[2] = {};
    for (Function* g : m.funcs)
        if (g->is_runtime && g->name == "__ftl_sincosf2") both[0] = g;
        else if (g->is_runtime && g->name == "__ftl_sincos2") both[1] = g;
    combine_sincos(f, both);
}

// ---------------------------------------------------------------------------
// Module text.  Without IRREF_FULL=1 this is FTLC's own print() unchanged.
// With IRREF_FULL=1 it is a superset in the same line style; the format is
// documented in README.md ("Full format").  Constants are ordinary lines, and
// operands that use a constant name its instruction (5@%7).  Facts that print()
// hides go in module lines before the first func, or in a trailing
// "  ; key=value" group on the func, block or instruction line.  A key is
// printed only when it differs from its default, except the "always" keys.
// ---------------------------------------------------------------------------

static bool irref_full() {
    static const bool on = [] {
        const char* e = std::getenv("IRREF_FULL");
        return e && std::strcmp(e, "1") == 0;
    }();
    return on;
}

// One trailing comment group.  The first key opens it with "  ; ", later keys
// follow after a single space.  A new IrrefKeys starts a new group.
struct IrrefKeys {
    FILE* out;
    bool open = false;
    void key(const char* k) {
        std::fprintf(out, open ? " %s=" : "  ; %s=", k);
        open = true;
    }
    void num(const char* k, long long v) {
        key(k);
        std::fprintf(out, "%lld", v);
    }
    void unum(const char* k, unsigned long long v) {
        key(k);
        std::fprintf(out, "%llu", v);
    }
    void hex(const char* k, unsigned long long v) {
        key(k);
        std::fprintf(out, "0x%llx", v);
    }
    void real(const char* k, double v) {
        key(k);
        std::fprintf(out, "%.9g", v);
    }
    void bits(const char* k, bool v) {
        if (v) num(k, 1);
    }
};

// Prints a list as [a,b,c] for key k.  The caller checks that v is not empty
// when the key is only printed for non-empty lists.
template <class T, class F>
static void irref_list(IrrefKeys& k, const char* key, const T& v, F item) {
    k.key(key);
    std::fputc('[', k.out);
    for (usize n = 0; n < v.size(); ++n) {
        if (n) std::fputc(',', k.out);
        item(k.out, v[n]);
    }
    std::fputc(']', k.out);
}

// "1" or "0" for element i of a flag vector, "?" when the vector is shorter.
template <class V> static const char* irref_flag(const V& v, usize i) {
    return i < v.size() ? (v[i] ? "1" : "0") : "?";
}

// Operand: a constant is written value@%id so the reader knows which
// instruction it is.  Other operands are %id, as in print().
static void irref_operand(const Inst* o, FILE* out) {
    if (!o) std::fprintf(out, "<null>");
    else if (o->op == Op::Const) std::fprintf(out, "%lld@%%%d", static_cast<long long>(o->imm), o->id);
    else if (o->op == Op::FConst) std::fprintf(out, "%.17g@%%%d", o->fimm, o->id);
    else std::fprintf(out, "%%%d", o->id);
}

// Facts about the callee of a Call, on the Call line.  The callee's own
// func line has the full set.
static void irref_callee(IrrefKeys& k, const Function* g) {
    k.hex("callee_attrs", g->attrs);
    if (!g->writes_other) k.num("callee_writes_other", 0);
    if (g->written_params != ~u64{0}) k.hex("callee_written_params", g->written_params);
    k.key("callee_ret");
    std::fputs(ty_name(g->ret_ty), k.out);
    k.bits("callee_reg_ret", g->reg_ret);
    k.bits("callee_grows", g->grows);
    k.bits("callee_is_runtime", g->is_runtime);
    k.bits("callee_undefined", g->undefined);
    k.bits("callee_reachable", g->reachable);
}

static void irref_inst_full(const Function& f, const Block* b, const Inst* i, FILE* out) {
    std::fprintf(out, "  ");
    if (i->ty != Ty::None) std::fprintf(out, "%%%d:%s = ", i->id, ty_name(i->ty));
    if (i->op == Op::Const) {
        std::fprintf(out, "Const #%lld", static_cast<long long>(i->imm));
    } else if (i->op == Op::FConst) {
        std::fprintf(out, "FConst #%.17g", i->fimm);
    } else {
        std::fprintf(out, "%s", op_name(i->op));
        if (i->op == Op::Load || i->op == Op::Store)
            std::fprintf(out, ".%s%s", i->mem_signed && i->op == Op::Load ? "s" : "", ty_name(i->mem));
        if (i->tbaa) std::fprintf(out, "!t%d", i->tbaa);
        if (i->op == Op::Call) std::fprintf(out, " @%s", i->callee->name.c_str());
        if (i->op == Op::Arg || i->op == Op::Alloca || i->op == Op::GlobalAddr || i->op == Op::StrAddr
            || i->op == Op::MemCopy || i->op == Op::VConst || i->op == Op::FRound || i->op == Op::Ovf)
            std::fprintf(out, " #%lld", static_cast<long long>(i->imm));
        else if (i->imm != 0 && i->op != Op::Call && i->op != Op::Switch && i->op != Op::VOp && i->op != Op::VMem)
            std::fprintf(out, " #%lld", static_cast<long long>(i->imm));
        for (usize k = 0; k < i->ops.size(); ++k) {
            std::fprintf(out, k ? ", " : " ");
            if (i->op == Op::Phi) std::fprintf(out, "[b%d: ", k < b->preds.size() ? b->preds[k]->id : -1);
            irref_operand(i->ops[k], out);
            if (i->op == Op::Phi) std::fprintf(out, "]");
        }
        if (i->op == Op::VOp || i->op == Op::VMem)
            std::fprintf(out, " [%llx]", static_cast<unsigned long long>(i->imm));
        auto succ = [b](usize k) { return k < b->succs.size() ? b->succs[k]->id : -1; };
        if (i->op == Op::Br) std::fprintf(out, " b%d", succ(0));
        if (i->op == Op::CondBr) std::fprintf(out, ", b%d, b%d", succ(0), succ(1));
        if (i->op == Op::Switch) {
            std::fprintf(out, ", default b%d", succ(0));
            for (auto [c, end] = switch_cases(f, i); c != end; ++c) {
                std::fprintf(out, ", %llu", static_cast<unsigned long long>(c->lo));
                if (c->hi != c->lo) std::fprintf(out, "...%llu", static_cast<unsigned long long>(c->hi));
                std::fprintf(out, ": b%d", succ(c->succ));
            }
        }
    }
    IrrefKeys k{out};
    if (i->op == Op::Call && i->callee) irref_callee(k, i->callee);
    if (i->op == Op::Switch && i->imm >= 0 && usize(i->imm) < f.switches.size()) {
        const SwitchTable& t = f.switches[usize(i->imm)];
        k.num("table", static_cast<long long>(i->imm));
        k.bits("in_range", t.in_range);
        usize n = b->succs.size();
        if (t.weights != ~0u && usize(t.weights) + n <= f.switch_weights.size()) {
            k.key("weights");
            std::fputc('[', out);
            for (usize j = 0; j < n; ++j) std::fprintf(out, j ? ",%.9g" : "%.9g", double(f.switch_weights[t.weights + j]));
            std::fputc(']', out);
        }
    }
    if (i->mem != Ty::None && i->op != Op::Load && i->op != Op::Store) {
        k.key("mem");
        std::fputs(ty_name(i->mem), out);
    }
    k.bits("mem_signed", i->mem_signed && i->op != Op::Load);
    k.bits("dead", i->dead);
    k.bits("nsw", i->nsw);
    k.bits("inbounds", i->inbounds);
    k.bits("unpredictable", i->unpredictable);
    k.bits("extent", i->extent);
    k.bits("crossing", i->crossing);
    k.bits("int_addr", i->int_addr);
    k.bits("call_copy", i->call_copy);
    k.bits("spare", i->spare);
    k.bits("fresh", i->fresh);
    k.bits("lifetime", i->lifetime);
    k.bits("boolean", i->boolean);
    if (i->align_log) k.unum("align", i->align());
    std::fprintf(out, "\n");
}

static void irref_block_full(const Function& f, const Block* b, FILE* out) {
    std::fprintf(out, "b%d:", b->id);
    if (!b->preds.empty()) {
        std::fprintf(out, "  ; preds");
        for (const Block* p : b->preds) std::fprintf(out, " b%d", p->id);
    }
    IrrefKeys k{out};
    k.bits("cold", b->cold);
    k.bits("hint_cold", b->hint_cold);
    k.bits("dispatch", b->dispatch);
    k.bits("vector_loop", b->vector_loop);
    k.bits("in_handler", b->in_handler);
    if (b->count) k.unum("count", b->count);
    if (b->rpo != -1) k.num("rpo", b->rpo);
    if (b->loop_depth) k.num("loop_depth", b->loop_depth);
    if (b->freq != 0) k.real("freq", b->freq);
    if (b->loop_freq != 0) k.real("loop_freq", b->loop_freq);
    if (b->branch_w != 0) k.real("branch_w", b->branch_w);
    if (b->idom) k.num("idom", b->idom->id);
    if (b->dom_pre >= 0) {
        k.key("dom");
        std::fprintf(out, "%d-%d", b->dom_pre, b->dom_post);
    }
    std::fprintf(out, "\n");
    for (const Inst* i : b->insts) irref_inst_full(f, b, i, out);
}

static void irref_func_full(const Function& f, FILE* out) {
    std::fprintf(out, "func %s(", f.name.c_str());
    for (usize i = 0; i < f.params.size(); ++i) std::fprintf(out, "%s%s", i ? ", " : "", ty_name(f.params[i]));
    std::fprintf(out, ") -> %s {", ty_name(f.ret_ty));
    IrrefKeys k{out};
    k.num("next_id", f.next_id);
    if (f.attrs) k.hex("attrs", f.attrs);
    if (!f.writes_other) k.num("writes_other", 0);
    if (f.written_params != ~u64{0}) k.hex("written_params", f.written_params);
    if (!f.no_capture.empty())
        irref_list(k, "no_capture", f.no_capture, [](FILE* o, u8 v) { std::fprintf(o, "%u", unsigned(v)); });
    if (!f.restrict_params.empty())
        irref_list(k, "restrict_params", f.restrict_params, [](FILE* o, u8 v) { std::fprintf(o, "%u", unsigned(v)); });
    if (!f.deref_params.empty())
        irref_list(k, "deref_params", f.deref_params, [](FILE* o, u32 v) { std::fprintf(o, "%u", v); });
    k.bits("reg_ret", f.reg_ret);
    k.bits("ret_bool", f.ret_bool);
    if (f.sret_size) k.unum("sret_size", f.sret_size);
    if (f.late_size) k.unum("late_size", f.late_size);
    if (f.ret_align != 1) k.unum("ret_align", f.ret_align);
    if (f.align) k.unum("align", f.align);
    if (f.decl_line) k.unum("decl_line", f.decl_line);
    k.bits("grows", f.grows);
    k.bits("may_rem", f.may_rem);
    k.bits("may_div", f.may_div);
    k.bits("reachable", f.reachable);
    k.bits("is_runtime", f.is_runtime);
    k.bits("c_runtime", f.c_runtime);
    k.bits("fnptr_thunk", f.fnptr_thunk);
    k.bits("fnptr_unchecked", f.fnptr_unchecked);
    k.bits("undefined", f.undefined);
    k.bits("undefined_called", f.undefined_called);
    k.bits("user_body", f.user_body);
    k.bits("stack_vectors", f.stack_vectors);
    k.bits("declared_inline", f.declared_inline);
    k.bits("in_class", f.in_class);
    k.bits("tmpl_inst", f.tmpl_inst);
    k.bits("always_inline", f.always_inline);
    k.bits("raises_isa", f.raises_isa);
    k.bits("byte_loop", f.byte_loop);
    k.bits("o0_vector", f.o0_vector);
    k.bits("calls_setjmp", f.calls_setjmp);
    k.bits("never_entered", f.never_entered);
    k.bits("weak_inline", f.weak_inline);
    k.bits("exc_entry_clear", f.exc_entry_clear);
    k.bits("keeps_exc_flag", f.keeps_exc_flag);
    k.bits("exc_always", f.exc_always);
    k.bits("loops", f.loops);
    k.bits("constant_p", f.constant_p);
    k.bits("naked_asm", f.naked_asm);
    k.bits("cross_valid", f.cross_valid);
    if (!f.float_selects) k.num("float_selects", 0);
    k.bits("vec_alloc", f.vec_alloc);
    k.bits("calls_vec_alloc", f.calls_vec_alloc);
    k.bits("profiled", f.profiled);
    k.bits("has_call_hi", f.has_call_hi);
    k.bits("avx512_target", f.avx512_target);
    k.bits("no_popcnt", f.no_popcnt);
    if (f.allocator != -1) k.num("allocator", f.allocator);
    if (f.dispatch_arg != -1) k.num("dispatch_arg", f.dispatch_arg);
    if (f.dispatch_targets) k.unum("dispatch_targets", f.dispatch_targets);
    if (f.byval_plan != -1) k.num("byval_plan", f.byval_plan);
    // The ABI piece lists: offset:mem:sign, and param:align:offset:mem:sign (mem is the type number, Ty's order).
    if (!f.ret_pieces.empty())
        irref_list(k, "ret_pieces", f.ret_pieces, [](FILE* o, const Function::RetPiece& p) {
            std::fprintf(o, "%u:%u:%u", unsigned(p.offset), unsigned(p.mem), unsigned(p.sign));
        });
    if (!f.arg_pieces.empty())
        irref_list(k, "arg_pieces", f.arg_pieces, [](FILE* o, const Function::ArgPiece& a) {
            std::fprintf(o, "%u:%u:%u:%u:%u", unsigned(a.param), unsigned(a.align), unsigned(a.p.offset),
                         unsigned(a.p.mem), unsigned(a.p.sign));
        });
    if (f.inline_id != ~0u) k.unum("inline_id", f.inline_id);
    if (f.lowered_scan) k.unum("lowered_scan", f.lowered_scan);
    if (f.target_isa) k.hex("target_isa", f.target_isa);
    if (f.low_isa) k.hex("low_isa", f.low_isa);
    if (f.asm_impossible_at) k.hex("asm_impossible_at", f.asm_impossible_at);
    if (!f.global_uses.escaped.empty())
        irref_list(k, "global_escaped", f.global_uses.escaped, [](FILE* o, u32 v) { std::fprintf(o, "%u", v); });
    if (!f.global_uses.taken_in.empty())
        irref_list(k, "global_taken_in", f.global_uses.taken_in, [](FILE* o, u32 v) { std::fprintf(o, "%u", v); });
    if (!f.global_uses.loads.empty())
        irref_list(k, "global_loads", f.global_uses.loads, [](FILE* o, const Pair<Block*, Inst*>& p) {
            std::fprintf(o, "b%d:%%%d", p.first ? p.first->id : -1, p.second ? p.second->id : -1);
        });
    if (!f.lowered_callees.empty())
        irref_list(k, "lowered_callees", f.lowered_callees, [](FILE* o, const Function* g) {
            std::fprintf(o, "%s", g ? g->name.c_str() : "<null>");
        });
    if (!f.fnptr_table.empty())
        irref_list(k, "fnptr_table", f.fnptr_table, [](FILE* o, const Function* g) {
            std::fprintf(o, "%s", g ? g->name.c_str() : "<null>");
        });
    if (!f.cross_users.empty())
        irref_list(k, "cross_users", f.cross_users, [](FILE* o, const Inst* i) {
            std::fprintf(o, "%%%d", i ? i->id : -1);
        });
    if (!f.local_const_globals.empty())
        irref_list(k, "local_const_globals", f.local_const_globals, [](FILE* o, i32 v) { std::fprintf(o, "%d", v); });
    if (!f.local_consts.empty()) k.unum("local_consts", f.local_consts.size());
    std::fprintf(out, "\n");
    for (const Block* b : f.blocks) irref_block_full(f, b, out);
    std::fprintf(out, "}\n\n");
}

static void irref_module_full(const Module& m, FILE* out) {
    std::fprintf(out, "; irref-full 1\n");
    std::fprintf(out,
                 "; module optimize_size=%d null_checks=%d lazy_guards=%d coroutines=%d gnu_vectors=%d "
                 "reactor=%d global_uses_ready=%d exc_flag=%lld isa=0x%llx avx2=%d zmm=%d popcnt=%d fma=%d "
                 "avx512=%d max_memory=%llu\n",
                 m.optimize_size, m.null_checks, m.lazy_guards,
                 m.coroutines, m.gnu_vectors, m.reactor, m.global_uses_ready, static_cast<long long>(m.exc_flag),
                 static_cast<unsigned long long>(m.isa), m.avx2, m.zmm, m.popcnt, m.fma, m.avx512,
                 static_cast<unsigned long long>(m.max_memory));
    for (usize g = 0; g < m.globals.size(); ++g) {
        const Global& gl = m.globals[g];
        std::fprintf(out,
                     "; global %llu name=%s size=%u align=%u zero=%d tls=%d lazy_guard=%d readonly=%d "
                     "written=%s taken=%s\n",
                     static_cast<unsigned long long>(g), gl.name.c_str(), gl.size, gl.align, gl.zero, gl.tls,
                     gl.lazy_guard, gl.readonly, irref_flag(m.written_globals, g),
                     irref_flag(m.address_taken_globals, g));
        if (!gl.data.empty()) {
            std::fprintf(out, "; data %llu size=%llu hex=", static_cast<unsigned long long>(g),
                         static_cast<unsigned long long>(gl.data.size()));
            for (u8 byte : gl.data) std::fprintf(out, "%02x", unsigned(byte));
            std::fprintf(out, "\n");
        }
        for (const Global::Reloc& r : gl.relocs) {
            if (r.global_index >= 0)
                std::fprintf(out, "; reloc global=%llu offset=%u to=g%d addend=%lld\n",
                             static_cast<unsigned long long>(g), r.offset, r.global_index,
                             static_cast<long long>(r.addend));
            else
                std::fprintf(out, "; reloc global=%llu offset=%u to=str%d addend=%lld\n",
                             static_cast<unsigned long long>(g), r.offset, r.string_index,
                             static_cast<long long>(r.addend));
        }
    }
    for (usize s = 0; s < m.strings.size(); ++s) {
        const String& str = m.strings[s];
        std::fprintf(out, "; string %llu used=%s len=%llu hex=", static_cast<unsigned long long>(s),
                     irref_flag(m.string_used, s), static_cast<unsigned long long>(str.size()));
        for (char c : str) std::fprintf(out, "%02x", unsigned(static_cast<unsigned char>(c)));
        std::fprintf(out, "\n");
    }
}

static void irref_print(const Module& m, FILE* out) {
    if (!irref_full()) {
        print(m, out);
        return;
    }
    irref_module_full(m, out);
    for (const Function* f : m.funcs) irref_func_full(*f, out);
}

}  // namespace

struct PassEntry {
    const char* name;
    const char* source;
    const char* needs;
    void (*prep)(Module&);
    void (*run)(Module&);
};

// All pass lambdas are stateless and run the named FTLC function over every
// function in m.funcs, unless they are module passes (they call it once).
static const PassEntry passes[] = {
    // Primary file-level pass names (one per required src/ir pass).
    {"lvn", "src/ir/lvn.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { local_value_numbering(m, f); }); }},
    {"simplify", "src/ir/simplify.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { simplify(f, true); }); }},
    {"branches", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_dominated_branches(f, !m.null_checks, nullptr); }); }},
    {"jumpthread", "src/ir/jumpthread.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { thread_decided_branches(f, false); }); }},
    {"switch", "src/ir/switch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { form_switches(f); }); }},
    {"ifconvert", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) { if_convert(f, vectors_free(m, f), false, false); });
     }},
    {"extend", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_extensions(f); }); }},
    {"constants", "src/ir/constants.cpp", "none", nullptr,
     [](Module& m) { fold_unwritten_globals(m); }},
    {"memory", "src/ir/memory.cpp", "none (needs lowered allocas)",
     nullptr,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             Sroa how;
             how.small = true;
             how.fields = true;
             how.promote = true;
             sroa(f, how);
         });
     }},

    // Individual entry points of the same files.
    {"local_value_numbering", "src/ir/lvn.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { local_value_numbering(m, f); }); }},
    {"propagate_equalities", "src/ir/lvn.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { propagate_equalities(f); }); }},
    {"merge_duplicate_phis", "src/ir/lvn.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_duplicate_phis(f); }); }},
    {"canonicalize_constants", "src/ir/lvn.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { canonicalize_constants(f); }); }},

    {"fold_known_compares", "src/ir/simplify.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_known_compares(f); }); }},
    {"eliminate_dead_code", "src/ir/simplify.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { eliminate_dead_code(f); }); }},
    {"fold_constant_branches", "src/ir/simplify.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_constant_branches(f); }); }},
    {"simplify_cfg", "src/ir/simplify.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { simplify_cfg(f); }); }},

    {"thread_constant_branches", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { thread_constant_branches(f); }); }},
    {"duplicate_small_joins", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { duplicate_small_joins(f); }); }},
    {"fold_dominated_branches", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_dominated_branches(f, !m.null_checks, nullptr); }); }},
    {"thread_phi_branches", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { thread_phi_branches(f); }); }},
    {"split_branch_compares", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             Vec<u32> uses;
             split_branch_compares(f, uses);
         });
     }},
    {"split_branch_conjunctions", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             Vec<u32> uses;
             count_operand_uses(f, uses);
             split_branch_conjunctions(f, uses);
         });
     }},
    {"sink_into_arms", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { sink_into_arms(f); }); }},
    {"sink_increments", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { sink_increments(f); }); }},
    {"sink_single_uses", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { sink_single_uses(f); }); }},
    {"test_remainders_by_mask", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { test_remainders_by_mask(f); }); }},
    {"merge_select_diamonds", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_select_diamonds(f); }); }},
    {"fold_three_way_compares", "src/ir/branches.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_three_way_compares(f); }); }},

    {"fold_unreachable", "src/ir/pipeline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_unreachable(f); }); }},
    {"fold_double_negations", "src/ir/pipeline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) {
         Vec<Inst*> nots;
         for (Block* b : f.blocks)
             for (Inst* i : b->insts)
                 if (double_negation(i)) nots.push_back(i);
         if (!nots.empty()) fold_double_negations(f, nots);
     }); }},
    {"merge_zero_fills", "src/ir/pipeline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) {
         Vec<Pair<Block*, u32>> zs;
         for (Block* b : f.blocks)
             for (usize k = 0; k < b->insts.size(); ++k)
                 if (zero_fill_candidate(b->insts[k])) zs.push_back({b, u32(k)});
         if (!zs.empty()) merge_zero_fills(f, zs);
     }); }},
    {"fold_branch_selects", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_branch_selects(f); }); }},
    {"form_fp_abs", "src/ir/pipeline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { if (form_fp_abs(f)) eliminate_dead_code(f); }); }},

    {"end_noreturn_blocks", "src/ir/jumpthread.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { end_noreturn_blocks(f); }); }},
    {"infer_noreturn", "src/ir/jumpthread.cpp", "none", nullptr,
     [](Module& m) { infer_noreturn(m); }},
    {"fold_edge_decided_compares", "src/ir/jumpthread.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_edge_decided_compares(f); }); }},
    {"thread_decided_branches", "src/ir/jumpthread.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { thread_decided_branches(f, false); }); }},
    {"thread_decided_branches_copy_joins", "src/ir/jumpthread.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { thread_decided_branches(f, true); }); }},

    {"form_switches", "src/ir/switch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { form_switches(f); }); }},
    {"lower_switches", "src/ir/switch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_switches(f, false); }); }},
    {"lower_switches_dense", "src/ir/switch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_switches(f, true); }); }},
    {"switches_to_branches", "src/ir/switch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { switches_to_branches(f); }); }},

    {"if_convert", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) { if_convert(f, vectors_free(m, f), false, false); });
     }},
    {"if_convert_floats", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) { if_convert(f, vectors_free(m, f), true, false); });
     }},
    {"if_convert_extremes", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) { if_convert(f, vectors_free(m, f), false, true); });
     }},
    {"fold_branch_selects", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_branch_selects(f); }); }},
    {"branch_loaded_steps", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { branch_loaded_steps(f); }); }},
    {"branch_recurrent_selects", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { branch_recurrent_selects(f); }); }},
    {"prefetch_tree_descents", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { prefetch_tree_descents(f); }); }},
    {"prefetch_search_probes", "src/ir/ifconvert.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { prefetch_search_probes(f); }); }},

    {"fold_extensions", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_extensions(f); }); }},
    {"fold_load_extensions", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             bool exts = false, low = false;
             fold_load_extensions(f, exts, low);
         });
     }},
    {"narrow_low_half_arith", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { narrow_low_half_arith(f); }); }},
    {"zero_extend_unread_signs", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { zero_extend_unread_signs(f); }); }},
    {"split_chain_sign_loads", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { split_chain_sign_loads(f); }); }},
    {"drop_undemanded_extensions", "src/ir/extend.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { drop_undemanded_extensions(f); }); }},

    {"fold_unwritten_globals", "src/ir/constants.cpp", "none", nullptr,
     [](Module& m) { fold_unwritten_globals(m); }},
    {"fold_unwritten_loads", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_unwritten_loads(m, f); }); }},
    {"vector_shift_immediates", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { vector_shift_immediates(m, f); }); }},
    {"fold_vector_constants", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_vector_constants(m, f); }); }},
    {"search_sorted_tables", "src/ir/constants.cpp", "fold_unwritten_globals", irref_prep_globals,
     [](Module& m) { irref_each(m, [&](Function& f) { search_sorted_tables(m, f); }); }},
    {"scan_sorted_tables", "src/ir/constants.cpp", "fold_unwritten_globals", irref_prep_globals,
     [](Module& m) { irref_each(m, [&](Function& f) { scan_sorted_tables(m, f); }); }},
    {"propagate_loop_constants", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { propagate_loop_constants(f); }); }},
    {"remove_empty_counted_loops", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { remove_empty_counted_loops(f); }); }},
    {"evaluate_constant_loops", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { evaluate_constant_loops(f); }); }},
    {"fold_counting_loops", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_counting_loops(f); }); }},
    {"count_up_loops", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { count_up_loops(f); }); }},
    {"propagate_constant_arguments", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { propagate_constant_arguments(m); }},
    {"form_value_tables", "src/ir/constants.cpp", "fold_unwritten_globals", irref_prep_globals,
     [](Module& m) { irref_each(m, [&](Function& f) { form_value_tables(m, f); }); }},
    {"reload_constant_loads", "src/ir/constants.cpp", "fold_unwritten_globals", irref_prep_globals,
     [](Module& m) { irref_each(m, [&](Function& f) { reload_constant_loads(m, f); }); }},
    {"constant_local_tables", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { constant_local_tables(m, f); }); }},
    {"resolve_local_constants", "src/ir/constants.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { resolve_local_constants(m); }},

    {"sroa", "src/ir/memory.cpp", "none (needs lowered allocas)", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { sroa(f); }); }},
    {"sroa_fields", "src/ir/memory.cpp", "none (needs lowered allocas)", nullptr,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             Sroa how;
             how.fields = true;
             sroa(f, how);
         });
     }},
    {"sroa_small_fields", "src/ir/memory.cpp", "none (needs lowered allocas)", nullptr,
     [](Module& m) {
         irref_each(m, [&](Function& f) {
             Sroa how;
             how.small = true;
             how.fields = true;
             how.promote = true;
             sroa(f, how);
         });
     }},
    {"expand_small_mem_copies", "src/ir/memory.cpp", "none (needs lowered allocas)", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { expand_small_mem_copies(f, false, false); }); }},
    {"split_copy_words", "src/ir/memory.cpp", "none (needs lowered allocas)", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { split_copy_words(f); }); }},
    {"load_through_alloca_phis", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { load_through_alloca_phis(f); }); }},
    {"phi_join_reloads", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { phi_join_reloads(f, false); }); }},
    {"phi_join_reloads_loops", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { phi_join_reloads(f, true); }); }},
    {"forward_stores_through_joins", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { forward_stores_through_joins(f); }); }},
    {"vector_lane_accesses", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { vector_lane_accesses(m, f); }); }},
    {"vector_from_lane_loads", "src/ir/memory.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { vector_from_lane_loads(f); }); }},

    // Useful neighbours from the same directory.
    {"promote_allocas", "src/ir/mem2reg.cpp", "none", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_allocas(f); }); }},
    {"eliminate_dead_stores", "src/ir/dse.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { eliminate_dead_stores(m, f); }); }},
    {"fold_fresh_local_loads", "src/ir/dse.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_fresh_local_loads(f); }); }},
    {"drop_stores_of_loaded_values", "src/ir/dse.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { drop_stores_of_loaded_values(f); }); }},
    {"fold_branch_conditions", "src/ir/condchain.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_branch_conditions(f, false); }); }},
    {"fold_branch_conditions_one_bit", "src/ir/condchain.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_branch_conditions(f, true); }); }},
    {"merge_equality_chains", "src/ir/condchain.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_equality_chains(f); }); }},

    // Remaining src/ir pass files.
    {"inline", "src/ir/inline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { inline_calls(m, false, nullptr); }},
    {"inline_calls", "src/ir/inline.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { inline_calls(m, false, nullptr); }},

    {"unroll", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_loops(f, irref_fold_copies); }); }},
    {"unroll_loops", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_loops(f, irref_fold_copies); }); }},
    {"unroll_local_loops", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_local_loops(f, 4); }); }},
    {"unroll_nested_constant_loops", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_nested_constant_loops(f); }); }},
    {"merge_loop_entries", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_loop_entries(f, 40); }); }},
    {"reduce_counter_products", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { reduce_counter_products(f); }); }},
    {"rebase_latch_counters", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { rebase_latch_counters(f); }); }},
    {"fill_loops_as_memset", "src/ir/unroll.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { irref_fill_memset(m, f); }); }},

    {"unroll_jam", "src/ir/unroll_jam.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_and_jam(m, f); }); }},
    {"unroll_and_jam", "src/ir/unroll_jam.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unroll_and_jam(m, f); }); }},

    {"all", "src/ir/pipeline.cpp", "none", nullptr, [](Module&) {}},
    {"vectorize", "src/ir/vectorize.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { irref_vectorize(f, m); }); }},
    {"vectorize_loops", "src/ir/vectorize.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { irref_vectorize(f, m); }); }},
    {"collapse_nests", "src/ir/vectorize.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { collapse_nests(f); }); }},
    {"align_fill_loops", "src/ir/vectorize.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { align_fill_loops(f); }); }},

    {"slp", "src/ir/slp.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { slp_vectorize(m, f); }); }},
    {"slp_vectorize", "src/ir/slp.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { slp_vectorize(m, f); }); }},
    {"slp_vectorize_f32x4", "src/ir/slp.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { slp_vectorize_f32x4(m, f); }); }},
    {"slp_vectorize_int", "src/ir/slp.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { slp_vectorize_int(m, f); }); }},

    {"dse", "src/ir/dse.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { eliminate_dead_stores(m, f); }); }},

    {"storemerge", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_constant_stores(f, nullptr); }); }},
    {"merge_constant_stores", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_constant_stores(f, nullptr); }); }},
    {"merge_zero_stores", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) {
         irref_each(m, [&](Function& f) { merge_zero_stores(f, (isa_of(m.isa, f) & Avx2) != 0); });
     }},
    {"merge_narrow_stores", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { merge_narrow_stores(f); }); }},
    {"split_combined_stores", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { split_combined_stores(f); }); }},
    {"split_reloaded_copies", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { split_reloaded_copies(f); }); }},
    {"combine_byte_loads", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { combine_byte_loads(f); }); }},
    {"combine_byte_stores", "src/ir/storemerge.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { combine_byte_stores(f); }); }},

    {"licm", "src/ir/licm.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { hoist_loop_invariants(m, f, false, nullptr); }); }},
    {"hoist_loop_invariants", "src/ir/licm.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { hoist_loop_invariants(m, f, false, nullptr); }); }},

    {"unswitch", "src/ir/unswitch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unswitch_loops(f); }); }},
    {"unswitch_loops", "src/ir/unswitch.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { unswitch_loops(f); }); }},

    {"mem2reg", "src/ir/mem2reg.cpp", "none", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_allocas(f); }); }},

    {"promote", "src/ir/promote.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_loop_memory(m, f, false); }); }},
    {"promote_loop_memory", "src/ir/promote.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_loop_memory(m, f, false); }); }},

    {"loadpromote", "src/ir/loadpromote.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_loop_loads(f, false); }); }},
    {"promote_loop_loads", "src/ir/loadpromote.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_loop_loads(f, false); }); }},

    {"register_args", "src/ir/register_args.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { pass_in_registers(m); }},
    {"pass_in_registers", "src/ir/register_args.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { pass_in_registers(m); }},
    {"return_in_registers", "src/ir/register_args.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { return_in_registers(m); }},

    {"ranges", "src/ir/ranges.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_ranged_checks(f); }); }},
    {"fold_ranged_checks", "src/ir/ranges.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_ranged_checks(f); }); }},
    {"fold_loop_bound_compares", "src/ir/ranges.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_loop_bound_compares(f); }); }},
    {"expand_ovf", "src/ir/ranges.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { expand_ovf(f); }); }},

    {"narrow", "src/ir/narrow.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { narrow_floats(f); }); }},
    {"narrow_floats", "src/ir/narrow.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { narrow_floats(f); }); }},
    {"float_phi_webs", "src/ir/narrow.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { float_phi_webs(f); }); }},

    {"reassoc", "src/ir/reassoc.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { reassociate_loop_chains(f, false); }); }},
    {"reassociate_loop_chains", "src/ir/reassoc.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { reassociate_loop_chains(f, false); }); }},
    {"reassociate_by_height", "src/ir/reassoc.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { reassociate_by_height(f); }); }},

    {"condchain", "src/ir/condchain.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_branch_conditions(f, false); }); }},

    {"bitloop", "src/ir/bitloop.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { recognize_bit_loops(f); }); }},
    {"recognize_bit_loops", "src/ir/bitloop.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { recognize_bit_loops(f); }); }},

    {"tailrec", "src/ir/tailrec.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { eliminate_tail_recursion(f); }); }},
    {"eliminate_tail_recursion", "src/ir/tailrec.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { eliminate_tail_recursion(f); }); }},
    {"return_boolean_calls", "src/ir/tailrec.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { return_boolean_calls(f); }); }},

    {"exception_flag", "src/ir/exception_flag.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_exception_flag(m, f); }); }},
    {"fold_exception_flag", "src/ir/exception_flag.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { fold_exception_flag(m, f); }); }},

    {"vector_buffers", "src/ir/vector_buffers.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_vector_buffers(f); }); }},
    {"promote_vector_buffers", "src/ir/vector_buffers.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { promote_vector_buffers(f); }); }},

    {"widen", "src/ir/widen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { widen_sign_extensions(f); }); }},
    {"widen_sign_extensions", "src/ir/widen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { widen_sign_extensions(f); }); }},
    {"widen_counted_extensions", "src/ir/widen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { widen_counted_extensions(f); }); }},
    {"retire_narrow_counters", "src/ir/widen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { retire_narrow_counters(f); }); }},

    {"builtins", "src/ir/builtins.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_builtin_calls(m, f); }); }},
    {"lower_builtin_calls", "src/ir/builtins.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_builtin_calls(m, f); }); }},
    {"lower_bit_builtins", "src/ir/builtins.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_bit_builtins(m, f); }); }},
    {"lower_mem_builtins", "src/ir/builtins.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { lower_mem_builtins(f); }); }},
    {"combine_sincos", "src/ir/builtins.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { irref_combine_sincos(f, m); }); }},

    {"coroutines", "src/ir/coroutines.cpp", "none", nullptr,
     [](Module& m) { split_coroutines(m, irref_level); }},
    {"split_coroutines", "src/ir/coroutines.cpp", "none", nullptr,
     [](Module& m) { split_coroutines(m, irref_level); }},
    {"forward_invariant_locals", "src/ir/coroutines.cpp", "none", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { forward_invariant_locals(f); }); }},

    // src/ir/prepare_codegen.cpp: the codegen preparation passes.
    {"remove_trivial_phis", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { remove_trivial_phis(f); }); }},
    {"rebase_on_increment", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { rebase_on_increment(f); }); }},
    {"count_from_start", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { count_from_start(f); }); }},
    {"disjoint_ors_as_adds", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { disjoint_ors_as_adds(f); }); }},
    {"xors_of_ands_as_andn", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { xors_of_ands_as_andn(f); }); }},
    {"widen_scaled_int_indexes", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { widen_scaled_int_indexes(f); }); }},
    {"pair_divisions", "src/ir/prepare_codegen.cpp", "promote_allocas", irref_prep_ssa,
     [](Module& m) { irref_each(m, [&](Function& f) { pair_divisions(f); }); }},
    // Keeps over-aligned allocas (align > 16) in place: SSA promotion would remove them.
    {"realign_locals", "src/ir/prepare_codegen.cpp", "none", nullptr,
     [](Module& m) { irref_each(m, [&](Function& f) { realign_locals(f); }); }},
};

static const PassEntry* find_pass(const char* name) {
    for (const PassEntry& p : passes)
        if (!std::strcmp(p.name, name)) return &p;
    return nullptr;
}

static const char* g_pass_name = nullptr;
static const char* g_source_name = nullptr;
static int g_out_mode = 0;  // 0 = both, 1 = before only, 2 = after only
static bool g_bad_extra = false;
static const char* g_bad_extra_arg = nullptr;
static const PassEntry* g_entry = nullptr;

void optimize(Module& m, int level, FunctionSink*) {
    irref_level = level;
    m.optimize_size = level == 2;
    // Our lowering was just built; the per-function global-use cache from
    // lower() is not used, so invalidate it before any structural prep.
    m.global_uses_ready = false;
    // "all" runs FTLC's whole pipeline; print it with IRREF_FULL=1 and --after.
    if (g_out_mode == 2 && !std::strcmp(g_pass_name, "all")) {
        ftlc_optimize_impl(m, level, nullptr);
        for (Function* f : m.funcs)
            if (!f->blocks.empty()) drop_dead(*f);
        irref_print(m, stdout);
        std::fflush(stdout);
        std::exit(0);
    }
    irref_base_prep(m);
    const PassEntry* e = g_entry;
    if (e->prep) e->prep(m);
    // IRREF_PREP=a,b,c runs these passes first, so that a pass sees the shape it works on.
    if (const char* list = std::getenv("IRREF_PREP")) {
        for (const char* at = list; *at;) {
            const char* end = std::strchr(at, ',');
            usize len = end ? usize(end - at) : std::strlen(at);
            const PassEntry* step = nullptr;
            for (const PassEntry& p : passes)
                if (std::strlen(p.name) == len && !std::strncmp(p.name, at, len)) step = &p;
            if (!step) {
                std::fprintf(stderr, "irpass-ref: unknown pass in IRREF_PREP\n");
                std::exit(2);
            }
            step->run(m);
            irref_base_prep(m);
            at += len + (end ? 1 : 0);
        }
    }
    if (g_out_mode == 0) {
        std::printf("===== BEFORE %s %s =====\n", g_pass_name, g_source_name);
        irref_print(m, stdout);
        std::fflush(stdout);
    } else if (g_out_mode == 1) {
        irref_print(m, stdout);
        std::fflush(stdout);
    }
    if (g_out_mode != 1) {
        e->run(m);
        // pipeline.cpp sweeps killed instructions after a pass; the printer would still show them.
        for (Function* f : m.funcs)
            if (!f->blocks.empty()) drop_dead(*f);
        if (g_out_mode == 0) std::printf("===== AFTER %s %s =====\n", g_pass_name, g_source_name);
        irref_print(m, stdout);
    }
    std::fflush(stdout);
    std::exit(0);
}

}  // namespace Ftl::IR

namespace {

static void print_usage(FILE* out) {
    std::fprintf(out,
                 "usage: irpass-ref <pass> <source> [--before|--after|--both] [FTLC options...]\n"
                 "       irpass-ref --list\n"
                 "       irpass-ref --help\n");
}

static void print_list() {
    for (const Ftl::IR::PassEntry& p : Ftl::IR::passes)
        std::printf("%s\t%s\t%s\n", p.name, p.source, p.needs);
}

}  // namespace

int main(int argc, char** argv) {
    using namespace Ftl;
    using namespace Ftl::IR;
    if (argc >= 2 && (!std::strcmp(argv[1], "--help") || !std::strcmp(argv[1], "-h"))) {
        print_usage(stdout);
        return 0;
    }
    if (argc >= 2 && !std::strcmp(argv[1], "--list")) {
        print_list();
        return 0;
    }
    if (argc < 3) {
        print_usage(stderr);
        return 2;
    }
    g_pass_name = argv[1];
    g_source_name = argv[2];
    g_entry = find_pass(g_pass_name);
    if (!g_entry) {
        std::fprintf(stderr, "irpass-ref: unsupported pass '%s'\n", g_pass_name);
        return 2;
    }
    Vec<char*> ftlc_args;
    ftlc_args.push_back(argv[0]);
    ftlc_args.push_back("--emit-ir");
    for (int i = 3; i < argc; ++i) {
        const char* a = argv[i];
        if (!std::strcmp(a, "--before")) {
            g_out_mode = 1;
        } else if (!std::strcmp(a, "--after")) {
            g_out_mode = 2;
        } else if (!std::strcmp(a, "--both")) {
            g_out_mode = 0;
        } else if (!std::strcmp(a, "-E") || !std::strcmp(a, "-c") || !std::strcmp(a, "-S")
                   || !std::strcmp(a, "-fsyntax-only") || !std::strcmp(a, "-M") || !std::strcmp(a, "-MM")
                   || !std::strcmp(a, "-MD") || !std::strcmp(a, "-MMD") || !std::strcmp(a, "-o")
                   || !std::strncmp(a, "-o", 2) || !std::strcmp(a, "--version")) {
            std::fprintf(stderr, "irpass-ref: unsupported option '%s'\n", a);
            return 3;
        } else {
            ftlc_args.push_back(argv[i]);
        }
    }
    ftlc_args.push_back(argv[2]);
    (void)g_bad_extra;
    (void)g_bad_extra_arg;
    if (setenv("FTLC_NOCACHE", "1", 1) != 0) {
        std::fprintf(stderr, "irpass-ref: cannot set FTLC_NOCACHE\n");
        return 3;
    }
    struct Args {
        int argc;
        char** argv;
    };
    static Args args;
    args.argc = int(ftlc_args.size());
    args.argv = ftlc_args.data();
    return Ftl::run_with_large_stack(usize{256} << 20, [](void* p) {
        Args* a = static_cast<Args*>(p);
        main_argc = a->argc;
        main_argv = a->argv;
        return main_on_large_stack(a->argc, a->argv);
    }, &args);
}
