// Typed symbol dump for the C semantic port: FTLC's own parser (src/front/parse_*.cpp, parser.cpp and the rest of
// src/unity.cpp, unmodified) run on one C file. It prints the struct types, the user file's global variables and
// functions (with parameters, locals and the expression trees of their bodies), each expression's type and value
// category. The format is described in README.md. The FTLC driver's main is renamed so this file provides main.
// Build it with ref/build.sh.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace Ftl;

static u32 g_pad = 0;  // lines before the user file: every line above this one is in the user file
static std::vector<const StructDef*> g_struct_defs;                // struct table, in first-use order
static std::vector<const Type*> g_struct_types;                    // first Type seen for each table entry (size, align)

static std::string sv_str(StringView s) { return std::string(s.data(), s.size()); }

static const char* ekind_name(ExprKind k) {
    static const char* names[] = {
        "Int", "Float", "Str", "Var", "FuncRef", "Neg", "BitNot", "LogNot", "Deref", "AddrOf",
        "Add", "Sub", "Mul", "Div", "Rem", "Shl", "Shr", "BitAnd", "BitOr", "BitXor",
        "Eq", "Ne", "Lt", "Le", "Gt", "Ge", "LogAnd", "LogOr",
        "Assign", "Cond", "Call", "Cast", "Comma", "Member",
        "PreInc", "PostInc", "Syscall", "Sqrt", "Fma", "FRound", "InitList", "Desig", "StmtExpr", "Ovf"};
    static_assert(sizeof(names) / sizeof(names[0]) == int(ExprKind::Ovf) + 1, "ExprKind names out of step");
    return names[int(k)];
}
static const char* skind_name(StmtKind k) {
    static const char* names[] = {
        "Block", "Expr", "Decl", "If", "While", "DoWhile", "For", "Return", "Break", "Continue",
        "Switch", "Case", "Empty", "Try", "Goto", "Label"};
    static_assert(sizeof(names) / sizeof(names[0]) == int(StmtKind::Label) + 1, "StmtKind names out of step");
    return names[int(k)];
}
static const char* tkind_name(TypeKind k) {
    static const char* names[] = {
        "void", "bool", "char", "uchar", "short", "ushort", "int", "uint", "long", "ulong", "float", "double",
        "ptr", "array", "func", "struct", "ref", "string", "tparam", "dep"};
    static_assert(sizeof(names) / sizeof(names[0]) == int(TypeKind::Dep) + 1, "TypeKind names out of step");
    return names[int(k)];
}

// The keyword a struct or union is printed with.
static std::string struct_keyword(const StructDef* sd) { return sd->is_union ? "union " : "struct "; }

// The name a struct is printed with: its tag, or #K (K = its table index) for an anonymous struct. C gives an
// anonymous struct the tag "__anon_struct".
static std::string struct_name(const StructDef* sd, usize k) {
    std::string tag = sv_str(global_interner.name(sd->name));
    if (tag.empty() || tag.starts_with("__anon")) return "#" + std::to_string(k);
    return tag;
}

// Index of a struct in the table, adding it (with the Type it was first seen through) when new.
static usize struct_index(const Type* t) {
    for (usize i = 0; i < g_struct_defs.size(); ++i)
        if (g_struct_defs[i] == t->sd) return i;
    g_struct_defs.push_back(t->sd);
    g_struct_types.push_back(t);
    return g_struct_defs.size() - 1;
}

static std::string type_str(const Type* t);

static std::string type_core(const Type* t) {
    switch (t->kind) {
    case TypeKind::Ptr: {
        std::string s = "ptr(";
        if (t->pcv & Type::cv_const) s += "const ";
        if (t->pcv & Type::cv_volatile) s += "volatile ";
        return s + type_str(t->base) + ")";
    }
    case TypeKind::Array:
        return "array(" + (t->count < 0 ? std::string("?") : std::to_string(static_cast<long long>(t->count))) + ","
               + type_str(t->base) + ")";
    case TypeKind::Func: {
        std::string s = "func(";
        bool first = true;
        for (const Type* p : t->params) {
            if (!first) s += ",";
            first = false;
            s += type_str(p);
        }
        if (t->variadic) s += first ? "..." : ",...";
        return s + ")->" + type_str(t->base);
    }
    case TypeKind::Struct: {
        if (!t->sd) return "struct ?";
        usize k = struct_index(t);
        return struct_keyword(g_struct_defs[k]) + struct_name(g_struct_defs[k], k);
    }
    case TypeKind::Ref:
        return "ref(" + type_str(t->base) + ")";
    default: {
        std::string name = tkind_name(t->kind);
        return t->is_enum ? "enum(" + name + ")" : name;
    }
    }
}

// Writes the type with its own const / volatile in front. Registers any struct it reaches.
static std::string type_str(const Type* t) {
    if (!t) return "none";
    std::string s;
    if (t->cv & Type::cv_const) s += "const ";
    if (t->cv & Type::cv_volatile) s += "volatile ";
    return s + type_core(t);
}

static std::string category(const Expr* e) {
    if (e->xvalue) return "xvalue";
    if (e->is_lvalue()) return "lvalue";
    return "prvalue";
}

static void pad(std::string& out, int ind) {
    for (int i = 0; i < ind; ++i) out += "  ";
}

static void dump_stmt(std::string& out, const Stmt* s, int ind);

static void dump_expr(std::string& out, const Expr* e, int ind) {
    pad(out, ind);
    if (!e) { out += "null\n"; return; }
    out += ekind_name(e->kind);
    if (e->kind == ExprKind::Int) out += " " + std::to_string(static_cast<long long>(e->ival));
    if (e->kind == ExprKind::Float) {
        u64 bits;
        std::memcpy(&bits, &e->fval, sizeof bits);
        char buf[32];
        std::snprintf(buf, sizeof buf, " %016llx", static_cast<unsigned long long>(bits));
        out += buf;
    }
    if (e->kind == ExprKind::Var && e->var) out += " " + sv_str(global_interner.name(e->var->name));
    if (e->kind == ExprKind::FuncRef && e->fn) out += " " + sv_str(global_interner.name(e->fn->name));
    out += " : " + type_str(e->ty) + " " + category(e) + "\n";
    if (e->kind == ExprKind::Cast) { dump_expr(out, e->a, ind + 1); return; }
    if (e->kind == ExprKind::StmtExpr) { dump_stmt(out, e->stmt, ind + 1); return; }
    if (Expr::has_args(e->kind)) {
        for (const Expr* x : e->args()) dump_expr(out, x, ind + 1);
        return;
    }
    if (e->kind == ExprKind::Cond) {
        dump_expr(out, e->a, ind + 1);
        dump_expr(out, e->b, ind + 1);
        dump_expr(out, e->c, ind + 1);
        return;
    }
    if (e->a) dump_expr(out, e->a, ind + 1);
    if (e->b) dump_expr(out, e->b, ind + 1);
}

static void dump_stmt(std::string& out, const Stmt* s, int ind) {
    pad(out, ind);
    if (!s) { out += "null\n"; return; }
    out += skind_name(s->kind);
    if (s->kind == StmtKind::Decl && s->var) out += " " + sv_str(global_interner.name(s->var->name));
    out += "\n";
    if (s->expr) dump_expr(out, s->expr, ind + 1);
    if (s->init) dump_stmt(out, s->init, ind + 1);
    if (s->body) dump_stmt(out, s->body, ind + 1);
    // the union after body: else of an If, step of a For, the case value of a Case
    if (s->kind == StmtKind::If && s->els) { pad(out, ind + 1); out += "Else\n"; dump_stmt(out, s->els, ind + 2); }
    if (s->kind == StmtKind::For && s->step) { pad(out, ind + 1); out += "Step\n"; dump_expr(out, s->step, ind + 2); }
    if (s->kind == StmtKind::Case) { pad(out, ind + 1); out += "Value " + std::to_string(static_cast<long long>(s->case_value)) + "\n"; }
    if (Stmt::has_list(s->kind))
        for (const Stmt* x : s->list()) dump_stmt(out, x, ind + 1);
}

// True when the location belongs to the user's file. The lexer numbers the lines of each lex call from 1, so the
// runtime and prelude lines overlap the user's lines; main() therefore puts g_pad blank lines in front of the
// user file, and only the user file's lines are above g_pad.
static bool in_user_file(SrcLoc loc) { return loc.line > g_pad; }

static std::string name_or_dash(u32 sym) {
    std::string s = sv_str(global_interner.name(sym));
    return s.empty() ? "-" : s;
}

static std::string hex_bytes(const Vec<u8>& data) {
    static const char digits[] = "0123456789abcdef";
    std::string s;
    for (u8 b : data) {
        s += digits[b >> 4];
        s += digits[b & 15];
    }
    return s;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    String src;
    {
        std::FILE* f = std::fopen(argv[1], "rb");
        if (!f) return 2;
        char buf[65536];
        usize n;
        while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) src.append(buf, n);
        std::fclose(f);
    }
    // the same steps as the driver when the library is lexed from source (no library image): the runtime
    // source, then the C prelude sections, then the user file
    init_keywords();
    lex_options.cxx = false;
    LexResult lx;
    set_diag_file("<ftlc runtime>");
    lex(StringView(runtime_source), lx, true);
    lx.runtime_end = lx.tokens.size() - 1;
    set_diag_file("<ftlc prelude>");
    Vec<StringView> headers;
    for (auto [names, text] : prelude_sections())
        if (names.starts_with("-c") && prelude_section_wanted(names, headers, false)) lex(text, lx);
    usize user_start = lx.tokens.size() - 1;
    for (const Token& t : lx.tokens)
        if (t.line > g_pad) g_pad = t.line;
    // one blank line for each line of the prelude, then the user file: its lines are all above g_pad
    std::string text(g_pad, '\n');
    text.append(src.data(), src.size());
    set_diag_file(argv[1]);
    lex(StringView(text.data(), text.size()), lx, false, nullptr, nullptr);
    Program prog = parse(lx, user_start, false);

    // Globals and functions are printed first; the struct table fills up as their types are printed, and the
    // structs' fields are printed (and may add more structs) after that.
    std::string globals;
    for (const Var* v : prog.globals) {
        if (!v->ty || !in_user_file(v->loc)) continue;
        std::string nm = sv_str(global_interner.name(v->name));
        if (nm.empty() || nm.starts_with("__ftl_")) continue;
        u32 align = v->align ? v->align : v->ty->align;
        globals += "global " + nm + " " + type_str(v->ty) + " size " + std::to_string(v->ty->size) + " align "
                   + std::to_string(align) + (v->undefined ? " decl" : " def") + (v->has_init ? " init 1" : " init 0") + "\n";
        globals += "  data " + hex_bytes(v->data) + "\n";
    }

    std::string funcs;
    for (const Func* f : prog.funcs) {
        if (f->runtime || !f->ty || !in_user_file(f->loc)) continue;
        std::string nm = sv_str(global_interner.name(f->name));
        if (nm.empty() || nm.starts_with("__ftl_")) continue;
        funcs += "func " + nm + " " + type_str(f->ty) + (f->body ? " def" : " decl") + (f->is_static ? " static" : " external") + "\n";
        for (const Var* p : f->params) funcs += "  param " + name_or_dash(p->name) + " " + type_str(p->ty) + "\n";
        for (const Var* l : f->locals) {
            bool is_param = false;
            for (const Var* p : f->params) is_param = is_param || p == l;
            if (!is_param) funcs += "  local " + name_or_dash(l->name) + " " + type_str(l->ty) + "\n";
        }
        if (f->body) dump_stmt(funcs, f->body, 1);
    }

    // The struct table. Entries added while printing the fields are printed too.
    std::string types;
    for (usize k = 0; k < g_struct_defs.size(); ++k) {
        const StructDef* sd = g_struct_defs[k];
        // the field types are printed first: they may add structs to the table, and the header line does not need them
        std::string lines;
        for (const Field& fd : sd->fields)
            lines += "  field " + name_or_dash(fd.name) + " " + type_str(fd.ty) + " offset " + std::to_string(fd.offset)
                     + " bits " + std::to_string(fd.bit_width) + "\n";
        types += struct_keyword(sd) + struct_name(sd, k) + " size " + std::to_string(g_struct_types[k]->size) + " align "
                 + std::to_string(g_struct_types[k]->align) + " fields " + std::to_string(sd->fields.size()) + "\n";
        types += lines;
    }

    std::string out = "types\n" + types + "globals\n" + globals + "functions\n" + funcs;
    std::fputs(out.c_str(), stdout);
    return 0;
}
