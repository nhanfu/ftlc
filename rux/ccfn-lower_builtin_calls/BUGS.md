# lower_builtin_calls: lowerings FTLC does and the port does not

Not bugs in the ported parts: each item below is a lowering that the header lists as not ported. Each repro changes
the IR in FTLC (`irpass-ref lower_builtin_calls F.c --before` vs `--after`) and the port leaves the call unchanged,
so `cmp.sh` (FULL=1) would report DIFF. They are kept out of tests/ so the corpus stays at diff=0.

Repros (C, minimal; the port output differs from FTLC's after in each):

1. strcpy with a literal source (-> MemCopy of len+1):
   `char d[16]; void s(void) { strcpy(d, "hi"); }`
2. exp2 and pow(2, x) with an int-derived x (-> bit construction with Shl/Select):
   `double e(int n) { return exp2((double)n); }`
3. sprintf / snprintf with a literal format without % (-> MemCopy):
   `char b[32]; void w(void) { sprintf(b, "abc"); snprintf(b, 32, "xy"); }`
4. memcmp with a short literal (len 1..16 -> word loads, Xor, Or):
   `int eqf(const char *a) { return memcmp(a, "abc", 3) == 0; }`
5. strlen / strchr on a literal used only in zero tests (-> byte compares):
   `int ln(void) { return (int)strlen("hello") + (strchr("abc", 'b') != 0); }`

Not reproduced as DIFF: fprintf to a stream with a literal format (the call to __ftl_fd_write is already present in the
before IR, produced by an earlier pass), and the memset loop case in a cycle (FTLC leaves it unchanged for 100 bytes).

What would settle it: port each item as a separate function in the same style as fold_pow / lower_mem_call. The
literal-string items need the string table (base_offset and literal_length_at in builtins.cpp), which the port does
not read yet. Until then, FULL=1 comparisons of these files are expected to DIFF.
