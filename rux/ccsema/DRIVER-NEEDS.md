# Driver changes for ordinary C programs with system headers

`rux/pp` now preprocesses the real system headers when it is given the system include
directories and a predefined-macro file.  `rux/ccast`/`rux/ccsema` then parse and lower the
result.  `rux/ccdriver/ftlc-rux.sh` needs the following one-line change to the `pp` invocation
(everything else in the driver stays the same):

Before:

```sh
"$BUILD/pp" -I "$srcdir" "$FILE" > "$WORK/unit.i" || fail $?
```

After:

```sh
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" \
  -I "$srcdir" -I "$ROOT/rux/ccast/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include \
  "$FILE" > "$WORK/unit.i" || fail $?
```

The files in `rux/ccast/inc/` are:

- `predef-c.txt`: the predefined C macros for x86_64 Linux plus the GNU keyword aliases
  (`__restrict`, `__extension__`, `__attribute__`, `__asm__`, `__inline`, `_Float128`, ...)
  and small replacements for the few compiler builtins glibc's inline helpers use.
- `stddef.h`, `stdbool.h`, `stdarg.h`: the compiler-provided headers glibc includes with
  `__need_*` requests (`size_t`, `ptrdiff_t`, `wchar_t`, `NULL`, `offsetof`, `bool`, `va_list`).

The source directory comes first so `#include "local.h"` still wins over a system header of the
same name.  `rux/ccast/inc` comes next so the three compiler headers above are found before the
system directories, and the two system directories follow.  The predefined text is the same one
ordinary x86_64 glibc preprocessing needs; it defines `__GNUC__` etc. and keeps the feature
macros `__attribute__`/`__asm__` smooth for the parser (the parser also recognizes the keywords
`inline`, `restrict`, `_Bool`, `bool`, anonymous unions and the GNU spellings directly where
they appear in source).

No changes are needed in `rux/ccemit` or in any other stage.

## Compound literals in static and global initializers (`meta.rux`)

`LOWER-BUGS.md` records that a compound literal in a static local or file-scope initializer
(`static int *p = &(int){7};`, `struct P *g = &(struct P){5, 6};`) lowers fine but
`rux/ccdriver/meta.rux` exits 3, so the driver cannot emit the data/relocation metadata for the
anonymous `__ftl_clitN` global.  The parser change belongs in `rux/ccdriver/parts/parse.rux`
(mirroring `rux/ccsema/adapter.rux`):

- `p_local_decl` must set `tok::S_GINIT` to 1 around the static initializer and `parse_external`
  must set it to 2 around a file-scope initializer (or call `decl::parse_global_initializer`), as
  `ccast/decl.rux` does.  Otherwise `ccast/expr.rux` builds a local temp assignment expression that
  `parts/eval.rux` refuses.
- The anonymous global created for the compound literal (`__ftl_clitN`, counted by
  `tok::S_CLITN`; the outer name is `__ftl_clitN`) must be added to the metadata with its own
  initializer bytes/relocations, and the outer global's pointer initializer must relocate to it.
  For static locals, `define_body` already loops over `ccast.glob` records; for file-scope
  globals, `parse_external` must loop over the records added while parsing the initializer
  (the way `adapter::parse_external` uses `S_CLITN`/`glob::g_count`).  `ccast.glob::g_add` currently
  keeps only the name and type, not the initializer AST, so the parser needs to retain the
  compound literal's normalized initializer (or expose it from `ccast`) so metadata can write the
  bytes and relocations.
