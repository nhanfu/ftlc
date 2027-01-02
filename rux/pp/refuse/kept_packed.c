// the GNU attribute packed changes a layout: kept as a marker for the parser, not dropped
// WANT: __rux_a0p1
struct __attribute__((packed)) P { char a; int b; };
