#define O(a, ...) a __VA_OPT__(,) __VA_ARGS__
O(1) O(1,2) O(1,)
#define Q(...) x __VA_OPT__(y __VA_ARGS__ z) w
Q() Q(1) Q(1 , 2)
