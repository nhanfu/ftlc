// the GNU attribute packed changes a layout: refused (status 3), not dropped
struct __attribute__((packed)) P { char a; int b; };
