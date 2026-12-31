#include <stdio.h>
#include <wchar.h>
int main(void) {
    const wchar_t *tab[3];
    int i = 0;
    tab[0] = L"zero";
    if (i) tab[1] = L"x"; else tab[1] = L"uno";
    do tab[2] = L"two\x100\101\n"; while (0);
    wchar_t w2 [ 3 ] = L"q";
    printf("%d %d %d %d %d %d\n", (int)wcslen(tab[0]), (int)wcslen(tab[1]), (int)wcslen(tab[2]), tab[2][3], tab[2][4], (int)sizeof w2);
    const char *L = "plain"; int uL = 0;
    printf("%s %d %c\n", L, uL, "L\"x\""[0]);
    return 0;
}
