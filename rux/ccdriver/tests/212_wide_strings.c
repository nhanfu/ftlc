#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <uchar.h>
static const wchar_t *gp = L"global pointer";
static wchar_t ga[] = L"g\u00e9\x41";
wchar_t gfix[8] = L"ab";
static size_t len16(const char16_t *s) { size_t n = 0; while (s[n]) n++; return n; }
int main(void) {
    wchar_t w[] = L"ab" L"cd" "ef";
    const wchar_t *p = L"héllo €";
    char16_t u[] = u"a😀z";
    char32_t U[] = U"a😀z";
    wchar_t fixed[6] = L"xy";
    int L = 3, u8x = 0;
    printf("%d %d %d\n", (int)sizeof w, (int)wcslen(w), (int)sizeof L"ab");
    printf("%d %d %d %d\n", (int)wcslen(p), p[1], p[6], L);
    printf("%d %d %d %x %x\n", (int)sizeof u, (int)len16(u), u[0], u[1], u[2]);
    printf("%d %x\n", (int)sizeof U, (unsigned)U[1]);
    printf("%d %d %d %d\n", (int)wcslen(gp), (int)sizeof ga, ga[1], ga[2]);
    printf("%d %d %d %d\n", (int)sizeof gfix, gfix[1], gfix[5], fixed[0] + fixed[1] + fixed[5]);
    printf("%d %d\n", L"xyz"[2], (int)wcscmp(w, L"abcdef"));
    static const wchar_t *tab[] = { L"one", L"two" };
    static wchar_t sa[] = L"static";
    printf("%d %d %d\n", (int)wcslen(tab[1]), tab[0][0], (int)wcslen(sa) + u8x);
    return 0;
}
