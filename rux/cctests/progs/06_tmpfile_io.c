#include <stdio.h>
#include <string.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    fprintf(f, "alpha 1\nbeta 22\ngamma 333\n");
    rewind(f);
    char line[64];
    int total = 0;
    while (fgets(line, sizeof line, f)) {
        char name[16];
        int v;
        if (sscanf(line, "%15s %d", name, &v) == 2) {
            printf("%s=%d len=%zu\n", name, v, strlen(line));
            total += v;
        }
    }
    printf("total=%d eof=%d\n", total, feof(f) != 0);
    fseek(f, 6, SEEK_SET);
    long pos = ftell(f);
    int c = fgetc(f);
    printf("ftell=%ld c=%c\n", pos, c);
    fclose(f);
    return 0;
}
