// Reference tool: prints the IR that FTLC's lowering produces for one C file,
// before any optimisation pass, in the text format of FTLC's ir/print.cpp.
// By default only the functions defined in the user's file are printed;
// --all prints every function in the module.
//
// FTLC's sources are included the same way as rux/ccir-ref/irpass_ref.cpp:
// the unity list is taken unchanged, pipeline.cpp's optimize() is renamed, and
// this file defines Ftl::IR::optimize().  The driver calls IR::optimize right
// after IR::lower, so the replacement prints the module and exits.  No pass and
// no preparation (compact_ids, RPO, dominators) runs first.
//
// FTLC's sources are not modified.  Build with build.sh; see README.md.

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

// Set by --all: print every function in m.funcs, runtime and library ones too.
static bool g_all = false;

// lower.cpp:695 copies Func::runtime into Function::is_runtime for functions
// from the runtime and library sources (in_runtime() in the parser).  A user
// function that overrides a runtime one is marked user_body (lower.cpp:1075,
// from Func::user_def, parse_decls.cpp:6743).  Plain user functions have
// is_runtime == false and user_body == false.
static bool user_function(const Function& f) {
    // FTLC instantiates its own __ftl_ helpers into the module without marking them as runtime.
    return f.user_body || (!f.is_runtime && f.name.c_str() && std::strncmp(f.name.c_str(), "__ftl_", 6) != 0);
}

}  // namespace

// Replaces ir/pipeline.cpp's optimize().  It prints the lowered module in
// FTLC's print() format and exits, so nothing after IR::lower runs.
void optimize(Module& m, int level, FunctionSink*) {
    (void)level;
    // The driver reports errors after optimize(); report them here first.
    if (diag_errors()) diag_finish();
    for (const Function* f : m.funcs) {
        if (f->blocks.empty()) continue;
        if (!g_all && !user_function(*f)) continue;
        print(*f, stdout);
    }
    std::fflush(stdout);
    std::exit(0);
}

}  // namespace Ftl::IR

namespace {

static void print_usage(FILE* out) {
    std::fprintf(out,
                 "usage: lower-ref <source.c> [--all] [FTLC options...]\n"
                 "       lower-ref --help\n");
}

}  // namespace

int main(int argc, char** argv) {
    using namespace Ftl;
    using namespace Ftl::IR;
    if (argc >= 2 && (!std::strcmp(argv[1], "--help") || !std::strcmp(argv[1], "-h"))) {
        print_usage(stdout);
        return 0;
    }
    if (argc < 2) {
        print_usage(stderr);
        return 2;
    }
    Vec<char*> ftlc_args;
    ftlc_args.push_back(argv[0]);
    ftlc_args.push_back(const_cast<char*>("--emit-ir"));
    // Lowering depends on the level (lower.cpp reads opt_level for lifetime marks
    // and call scans), so -O0 is the default; a later -O on the command line wins.
    ftlc_args.push_back(const_cast<char*>("-O0"));
    for (int i = 2; i < argc; ++i) {
        const char* a = argv[i];
        if (!std::strcmp(a, "--all")) {
            g_all = true;
        } else if (!std::strcmp(a, "-E") || !std::strcmp(a, "-c") || !std::strcmp(a, "-S")
                   || !std::strcmp(a, "-fsyntax-only") || !std::strcmp(a, "-M") || !std::strcmp(a, "-MM")
                   || !std::strcmp(a, "-MD") || !std::strcmp(a, "-MMD") || !std::strcmp(a, "-o")
                   || !std::strncmp(a, "-o", 2) || !std::strcmp(a, "--version")) {
            std::fprintf(stderr, "lower-ref: unsupported option '%s'\n", a);
            return 3;
        } else {
            ftlc_args.push_back(argv[i]);
        }
    }
    ftlc_args.push_back(argv[1]);
    if (setenv("FTLC_NOCACHE", "1", 1) != 0) {
        std::fprintf(stderr, "lower-ref: cannot set FTLC_NOCACHE\n");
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
