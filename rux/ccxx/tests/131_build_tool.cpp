// Forms the build tool mkembed.cpp uses: `unsigned __int128`, a long array of objects, default arguments of class
// type, a global object with `main(argc, argv)`, lambdas that return objects, and a function named like a variable.
#include <bit>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>

__extension__ using u128 = unsigned __int128;

struct Counter {
    long n;
    Counter() : n(1) {}
};
static std::string greeting("hello");

static std::string_view trim(std::string_view text, std::string_view chars = " \t\n") {
    text.remove_prefix(std::min(text.find_first_not_of(chars), text.size()));
    return text.substr(0, text.find_last_not_of(chars) + 1);
}
static std::string join(const std::string &a = "ab", std::string b = "cde") { return a + b; }

static void powers() {
    u128 table[70];
    u128 *p = table + 35;
    for (int direction : {1, -1}) {
        unsigned words[4] = {};
        words[direction > 0 ? 0 : 3] = 1;
        for (int q = 0; q <= 30; ++q) {
            int i = 3;
            while (!words[i])
                --i;
            int shift = std::countl_zero(words[i]);
            u128 top = 0;
            for (int j = 0; j < 4; ++j)
                top = (top << 32) | (i >= j ? words[i - j] : 0);
            p[q * direction] = (top << shift) | (i >= 4 ? std::uint64_t(words[0]) >> (32 - shift) : 0);
            std::uint64_t carry = 0;
            for (int j = 0; j < 4; ++j) {
                std::uint64_t x = words[j] * 7ull + carry;
                words[j] = unsigned(x);
                carry = x >> 32;
            }
        }
    }
    for (int q = -30; q <= 30; q += 10) {
        u128 x = q < 0 ? (p[q] >> 2) + 1 : p[q];
        printf("%llu %llu\n", (unsigned long long)(x >> 64), (unsigned long long)x);
    }
    u128 big = u128(0xffffffffffffffffull) * 3;
    printf("%llu %llu %d %d\n", (unsigned long long)(big >> 64), (unsigned long long)big, big > u128(1), big == big);
}

int main(int argc, char **argv) {
    Counter many[400];
    long sum = 0;
    for (int i = 0; i < 400; i++)
        sum += many[i].n;
    printf("%ld %s %d\n", sum, greeting.c_str(), argc > 0 && argv[0] != nullptr);
    printf("[%s] %s %s\n", std::string(trim("  a b \n")).c_str(), join().c_str(), join("x", "y").c_str());
    auto tail = [](const std::string &s) { return std::string(s.substr(1)); };
    unsigned long start = 1, end = 3;
    end += greeting[end] == 'l';
    printf("%s %d %lu\n", tail(greeting).c_str(), start < end && greeting.size() > start, end);
    powers();
    return 0;
}
