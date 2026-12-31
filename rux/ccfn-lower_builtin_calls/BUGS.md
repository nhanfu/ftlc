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
before IR, produced by an earlier pass).

Fixed: the loops=true memset (a constant byte, 65..2048 bytes, in a block on a cycle) is expanded as FTLC does. Repros:
`tests/st_loop_memset_const.c`; `tests/st_loop_memset_var.c` checks that a variable byte in a loop and a 100-byte
memset outside any cycle are left alone, as FTLC does.

## Corpus status (1446 inputs, `pd.py --only ccfn-lower_builtin_calls`)

- `diff` 48 (full format), in 12 files: each differs from FTLC only in calls the port keeps and FTLC lowers, namely
  strchr zero tests (items 5), and strcmp / strncmp / strlen / memcmp / strcpy on literals (items 1 and 4). Nothing else
  differs in these files.
- `plaindiff` 12 (plain format, after the full format is refused), in 3 files (ccdriver/tests/86_math_extra.c,
  ccdriver/tests/93_libc_misc.c, ccfn-fold_unwritten_globals/tests/st_libc_envp_written.c): missing facts, not a logic
  bug. The plain text has no `is_runtime` marker, so the port recognises no runtime call and writes the input back
  unchanged, while FTLC lowers the calls. The port should refuse plain input here, instead of exiting 0 with unchanged IR.

What would settle it: port each item as a separate function in the same style as fold_pow / lower_mem_call. The
literal-string items need the string table (base_offset and literal_length_at in builtins.cpp), which the port does
not read yet. Until then, FULL=1 comparisons of these files are expected to DIFF.
