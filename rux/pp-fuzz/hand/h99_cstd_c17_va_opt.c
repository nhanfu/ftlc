// OPTS: -std=c17
#define O(a, ...) a __VA_OPT__(,) __VA_ARGS__
O(1) O(1,2)
