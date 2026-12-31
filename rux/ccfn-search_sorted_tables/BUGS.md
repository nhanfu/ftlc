# search_sorted_tables: dense-index form not ported (coverage gap)

## Reproducer

`tests/dense_and_loops.c`, and the st_ tests that FTLC changes and the port rejects (`st_01_int8_found.c`,
`st_02_neg_signed.c`, `st_06_ne_branch.c`, `st_08_index_in_found.c`, `st_13_two_tables.c`,
`st_15_found_last.c`). Each is a sorted table whose span is small, for example:

```c
static const int tab[8] = {2, 5, 8, 13, 21, 34, 55, 89};   /* span 87 < max(256, 4n) */
int find(int x) { int i; for (i = 0; i < 8; i++) if (tab[i] == x) return i; return -1; }
```

These need the IR chain `IRREF_PREP=local_value_numbering,simplify,simplify_cfg,form_switches,local_value_numbering,simplify,hoist_loop_invariants,eliminate_dead_code,simplify_cfg`
(see `rux/ccir-ref/README.md`). Without it FTLC does not change these inputs.

## What FTLC does

When `n <= 65535` and the span is below `max(256, 4n)`, FTLC (`dense_index`, src/ir/constants.cpp) replaces the
search with a direct lookup: it builds a byte or 16-bit lookup table of the element indices over the span, adds it
to the module as a new constant (`pool_constant`), and loads from it. The result is a table index, not a binary
search.

## What the port does

`search_sorted_tables.rux` stops with exit 3 at the check `n <= 65535 && span < max(256, 4n)`, so the input is
reported unsupported and nothing is printed. The compare counts this as a coverage gap, not a diff.

## Why it is not fixed

The new lookup table is a module-level constant. `rux/irlib/ir.rux` has no way to create a global or its data
(its only global functions are `glob_get`, `glob_key`, and the readers `fill_global`/`fill_data`), so the port
cannot print the table. Adding global creation is a change to `rux/irlib`, which this pass does not own.
