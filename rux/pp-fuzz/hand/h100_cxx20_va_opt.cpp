// OPTS: -std=c++20
#define O(a, ...) a __VA_OPT__(,) __VA_ARGS__
O(1) O(1,2)
