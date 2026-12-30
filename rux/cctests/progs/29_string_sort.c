#include <stdio.h>
#include <string.h>
int main(void) {
    char names[5][12] = {"delta", "alpha", "echo", "bravo", "charlie"};
    for (int i = 0; i < 5; i++)
        for (int j = i + 1; j < 5; j++)
            if (strcmp(names[i], names[j]) > 0) {
                char tmp[12];
                strcpy(tmp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], tmp);
            }
    for (int i = 0; i < 5; i++) printf("%s%s", names[i], i < 4 ? "," : "\n");
    return 0;
}
