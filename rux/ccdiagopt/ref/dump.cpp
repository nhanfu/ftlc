// Reference dump of FTLC's diagnostic state after its real option parsing.
// It includes FTLC's unity build, so parse_args and the diag_options.cpp functions are unmodified.
// Usage: dump OPTIONS... [--pragma=TEXT]...
// A dummy source name is added so parse_args has an input; --pragma= arguments are extensions that call
// diag_pragma on line 1, 2, ... before the state is printed. Unknown warnings go to stderr as FTLC prints them.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace Ftl;

static void pstr(StringView s) { std::fwrite(s.data(), 1, s.size(), stdout); }

static const char* level_name(u8 l) {
    switch (l) {
        case PragmaNone: return "none";
        case PragmaIgnored: return "ignored";
        case PragmaWarning: return "warning";
        case PragmaError: return "error";
        default: return "?";
    }
}
static const char* op_name(u8 o) {
    switch (o) {
        case PragmaPush: return "push";
        case PragmaPop: return "pop";
        case PragmaSet: return "set";
        default: return "?";
    }
}

int main(int argc, char** argv) {
    std::vector<std::string> pragmas;
    std::vector<char*> args;
    args.push_back(argv[0]);
    for (int i = 1; i < argc; ++i) {
        if (std::strncmp(argv[i], "--pragma=", 9) == 0) pragmas.push_back(argv[i] + 9);
        else args.push_back(argv[i]);
    }
    args.push_back(const_cast<char*>("ccdiagopt-dummy.cpp"));
    Options opt = parse_args(int(args.size()), args.data());
    bool cxx = input_lang(opt, opt.input) == Options::Lang::Cxx;
    diag_resolve_warning_groups(cxx);
    for (usize k = 0; k < pragmas.size(); ++k) {
        SrcLoc at;
        at.line = u32(k + 1);
        at.col = 1;
        diag_pragma(at, StringView(pragmas[k].data(), pragmas[k].size()));
    }
    DiagState& d = diag_state();
    SrcLoc probe;
    probe.line = u32(pragmas.size() + 1);
    probe.col = 1;

    std::printf("diag ccdiagopt 1\n");
    std::printf("warn_none %d\n", d.warn_none ? 1 : 0);
    std::printf("werror %d\n", d.werror ? 1 : 0);
    std::printf("all_warnings %d\n", d.all_warnings ? 1 : 0);
    std::printf("cxx %d\n", d.cxx ? 1 : 0);
    std::printf("cxx_std %d\n", diag_cxx_std());
    const char* cm = d.mode == ColorMode::Always ? "always" : d.mode == ColorMode::Never ? "never" : "auto";
    std::printf("color %s\n", cm);
    std::printf("format %s\n", d.format == DiagFormat::Json ? "json" : "text");
    std::printf("error_limit %d\n", d.error_limit);
    FixMode fm = diag_fix_mode();
    std::printf("fix %s\n", fm == FixMode::Apply ? "apply" : fm == FixMode::DryRun ? "dry-run" : "off");
    std::printf("explainers %zu\n", d.explainers.size());
    std::printf("all_candidates %d\n", diag_all_candidates ? 1 : 0);
    std::printf("lib_frames %d\n", diag_lib_frames ? 1 : 0);
    std::printf("implicit_decl_off %d\n", implicit_decl_off ? 1 : 0);
    std::printf("int_conversion_off %d\n", int_conversion_off ? 1 : 0);

    std::printf("groups %zu\n", d.groups.size());
    for (const auto& g : d.groups) {
        std::printf("group ");
        pstr(g.first);
        std::printf(" %d\n", g.second ? 1 : 0);
    }
    std::printf("werror_names %zu\n", d.werror_names.size());
    for (const auto& w : d.werror_names) {
        std::printf("werror_name ");
        pstr(w.first);
        std::printf(" %d\n", w.second ? 1 : 0);
    }
    std::printf("pragmas %zu\n", d.pragmas.size());
    for (const auto& p : d.pragmas)
        std::printf("pragma %u %u %s %s %u %u\n", p.at.line, p.at.col, op_name(p.op), level_name(p.level),
                    unsigned(p.w), unsigned(p.rank));
    std::printf("pragma_names %zu\n", d.pragma_names.size());
    for (const auto& n : d.pragma_names) {
        std::printf("pragma_name ");
        pstr(n);
        std::printf("\n");
    }
    std::printf("probe %u %u\n", probe.line, probe.col);
    std::printf("warnings %d\n", warn_count);
    for (int i = 0; i < warn_count; ++i) {
        std::printf("warning %d ", i);
        pstr(warn_name(i));
        std::printf(" %u %d %d %d %d %d %d %d %u\n", unsigned(warn_groups[i]), d.enabled[i] ? 1 : 0,
                    d.explicit_set[i] ? 1 : 0, d.asked[i] ? 1 : 0, warn_requested(Warn(i)) ? 1 : 0,
                    warn_permerror(Warn(i)), warning_is_error(warn_name(i)) ? 1 : 0,
                    d.pragma_enables[i] ? 1 : 0, unsigned(pragma_level(Warn(i), probe)));
    }
    std::printf("pragma_levels %zu\n", d.pragma_names.size());
    for (const auto& n : d.pragma_names)
        std::printf("pragma_level %s %u\n", n.c_str(), unsigned(pragma_level(n.c_str(), probe)));
    return 0;
}
