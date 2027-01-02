// Global aggregates whose members have constructors, global objects initialized with `=`, the address of a returned reference as a pointer argument,
// and GNU attributes that only advise.
#include <cstdio>
#include <string>
#include <string_view>

enum class Arch : unsigned char { X64, A64 };
struct ArchInfo {
    std::string_view name;
    Arch arch;
    int size;
    bool flag;
};
inline constexpr ArchInfo arch_info{"x64", Arch::X64, 8, true};
static const ArchInfo other = {"arm64", Arch::A64, 16, false};

inline constexpr std::string_view hook = "";
static std::string greeting = "hello";
static const std::string_view tail = "tail";

static char cell[4] = {'a', 'b', 'c', 0};
static char &second() { return cell[1]; }
static void bump(char *p) { *p += 1; }
__attribute__((noinline, cold)) static int length(const char *s) __attribute__((pure));
static int length(const char *s) {
    int n = 0;
    while (s[n])
        n++;
    return n;
}

int main() {
    printf("%.*s %d %d %d\n", (int)arch_info.name.size(), arch_info.name.data(), (int)arch_info.arch, arch_info.size,
        arch_info.flag);
    printf("%s %d %d %d\n", std::string(other.name).c_str(), (int)other.arch, other.size, other.flag);
    bump(&second());
    std::string out("xy");
    bump(&out[0]);
    printf("%s %s %d\n", cell, out.c_str(), length(cell));
    greeting += "!";
    printf("%d %s %.*s\n", (int)hook.size(), greeting.c_str(), (int)tail.size(), tail.data());
    return 0;
}
