#include <stdio.h>
#include <string.h>
int main(void) {
  const char *s = "  key=value; other=42";
  printf("%lu\n", (unsigned long)strspn(s, " "));
  printf("%lu\n", (unsigned long)strcspn(s, "=;"));
  printf("%s\n", strpbrk(s, "=;"));
  printf("%lu\n", (unsigned long)strspn("123abc", "0123456789"));
  printf("%s\n", strpbrk("none", "xyz") ? "found" : "absent");
  return 0;
}
