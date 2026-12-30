// Reference token dump: FTLC's own lexer (src/front/lexer.cpp, lexer_raw.cpp and the rest of
// src/unity.cpp, unmodified) run on one file, printing one line per token:
//   kind <TAB> spelling <TAB> line <TAB> col <TAB> value
// The FTLC driver's main is renamed so this file provides main instead. Build it with
// examples/ftlc/cclex/ref/build.sh, which passes the FTLC source tree as FTLC_SRC.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>

using namespace Ftl;

static String dump_read_file(const char* path) {
    String s;
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return s;
    char buf[65536];
    usize n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) s.append(buf, n);
    std::fclose(f);
    return s;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    String src = dump_read_file(argv[1]);
    lex_options.cxx = true;
    init_keywords();
    LexResult lx;
    lex(StringView(src.data(), src.size()), lx, false, nullptr, nullptr);
    for (const Token& t : lx.tokens) {
        String sp = spell_token(lx, t);
        std::printf("%s\t%.*s\t%u\t%u\t", token_name(t.kind), int(sp.size()), sp.data(), t.line, t.col);
        if (t.kind == Tok::IntLit || t.kind == Tok::CharLit) std::printf("%lld\n", (long long)t.ival);
        else if (t.kind == Tok::FloatLit) std::printf("%a\n", t.fval);
        else std::printf("-\n");
    }
    return 0;
}
