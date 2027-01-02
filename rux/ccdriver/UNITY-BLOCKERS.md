# What stops the Rux path from compiling FTLC's `src/unity.cpp`

State on 2027-01-02, `rux-port` 5c1fea10:

    sh rux/ccxx/ftlc-rux-cxx.sh -I FTLC/src -I FTLC/build/gen \
       --intrinsics rux/ccast/inc/x86-macros.h -o unity FTLC/src/unity.cpp

The preprocessor passes (8 MB out; the embedded images are linked as data). The C++ front end (`ccxx`) exits
with status 3 and prints nothing. It has not finished, so nothing behind it (`ccemit`, `ccasm`, `ccelf`) has
been measured.

To get past each item, the front end was run on an edited copy of FTLC's source (and, for the capacity limits,
an edited copy of `ccsema`). None of those edits is committed. Each case is in [unity-cases/](unity-cases/);
g++ accepts all of them.

## Front end (`rux/ccsema`, `rux/ccast`)

| # | What fails | Case | Where unity has it |
|---|---|---|---|
| 1 | A local struct inside a member function template is hoisted to between `template <...>` and the function | `local_class_in_member_template` | `front/preprocess.cpp` `struct Busy` |
| 2 | `decltype(x)::type` as an explicit template argument | `decltype_template_arg` | `ir/lower.cpp` `asm_fixes` |
| 3 | `t.name < 0` is read as a template argument list when some class has a member template `name` | `less_than_after_member_template_name` | `os/dwarf.cpp` `t.elem` |
| 4 | Alias template whose pack is empty | `alias_empty_pack` | `support/containers.h` `UnorderedMap`, `UnorderedSet` |
| 5 | `a - b` as a template argument | `template_arg_expression` | `Array<u32, n - m>` |
| 6 | An alias of a function type, `Function<void()>`, as a template argument | `function_alias_map_value` | `front/parser_impl.h` `late_lambdas_` |
| 7 | A local variable named like a class template: `span < x` | `local_named_like_class_template` | `ir/constants.cpp`, `ir/switch.cpp` |

## Capacity (all exit 3 without a message)

| # | Limit | Where | unity |
|---|---|---|---|
| 8 | The template table: 511 entries, 504 for member templates | `cxx_tmpl.rux` `add_template`, `add_member_template` | between 4088 and 65000: every class template instance records its member templates again |
| 9 | 1000 instances | `cxx_tmpl.rux` `add_instance` | between 1000 and 8000 |
| 10 | About 4.19 million output tokens (`oa`) | `cxx_tmpl.rux` | over; the total needed is unknown |

10 is where the run stops now. `oa` is already at the largest size Rux takes (2^24), and the module has no free
arena slot (64), so it needs a different layout, not a larger constant.

## Found beside these

| What | Case |
|---|---|
| Wrong code: for `b = three`, `operator=(const void *)` is chosen over making an object and moving it | `void_pointer_beats_move_assignment` |
| A default template argument that ends in `>>` is refused (met while editing around 4; unity has none) | `default_arg_closes_with_shift` |
| A member template `operator=` is refused | `member_template_assignment` |
| A `std::nullptr_t` parameter is refused | `nullptr_t_parameter` |

The first made any assignment of a lambda to a `std::function` abort the program. `rux/ccxx/inc/functional` no
longer declares that operator (test `ccxx/tests/138_function_assign.cpp`); the front end still chooses wrongly.
