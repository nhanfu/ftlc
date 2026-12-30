// The compile-time rules of FTLC's brace checker (src/support/format.h, fmt_braces_check and fmt_check), checked by
// static_assert against FTLC's own consteval functions. The runtime harness cannot call them, so the cases that FTLC
// refuses at compile time (a lone brace, a count mismatch, an argument kind a brace cannot print) are pinned here.
// Compiled by build.sh; a failed assertion means FTLC's rules changed and ccformat.rux must follow.
#include "support/format.h"

using namespace Ftl;

namespace {
constexpr FmtKind I[] = {FmtKind::Int, FmtKind::Bad};
constexpr FmtKind none[] = {FmtKind::Bad};
constexpr FmtKind R[] = {FmtKind::Real, FmtKind::Bad};
constexpr FmtKind P[] = {FmtKind::Ptr, FmtKind::Bad};
constexpr FmtKind S[] = {FmtKind::Str, FmtKind::Bad};
constexpr FmtKind C[] = {FmtKind::CStr, FmtKind::Bad};
constexpr FmtKind two[] = {FmtKind::Int, FmtKind::CStr, FmtKind::Bad};
}  // namespace

// a lone brace, in either direction, or an unterminated one
static_assert(fmt_braces_check("a{b", none, 0) == FmtBrace);
static_assert(fmt_braces_check("a}", none, 0) == FmtBrace);
static_assert(fmt_braces_check("{", none, 0) == FmtBrace);
static_assert(fmt_braces_check("{}}", I, 1) == FmtBrace);
static_assert(fmt_braces_check("{x}", I, 1) == FmtBrace);
// the count of {} must equal the count of arguments, in both directions
static_assert(fmt_braces_check("{}", none, 0) == FmtCount);
static_assert(fmt_braces_check("x", I, 1) == FmtCount);
static_assert(fmt_braces_check("{} {}", I, 1) == FmtCount);
static_assert(fmt_braces_check("{}", two, 2) == FmtCount);
// {{ and }} are one brace each and take no argument
static_assert(fmt_braces_check("{{}}", none, 0) == FmtOk);
static_assert(fmt_braces_check("}}", none, 0) == FmtOk);
static_assert(fmt_braces_check("{{{}}}", I, 1) == FmtOk);
static_assert(fmt_braces_check("{} {}", two, 2) == FmtOk);
// a brace cannot print a float or a pointer (other than a char pointer)
static_assert(fmt_braces_check("{}", R, 1) == FmtKindBad);
static_assert(fmt_braces_check("{}", P, 1) == FmtKindBad);
// a string_view and a char pointer print
static_assert(fmt_braces_check("{}", S, 1) == FmtOk);
static_assert(fmt_braces_check("{}", C, 1) == FmtOk);
// fmt_check dispatches on the presence of '%': a format with '%' is printf-style and is not a brace format
static_assert(fmt_is_printf("%d"));
static_assert(!fmt_is_printf("{}"));

int main() { return 0; }
