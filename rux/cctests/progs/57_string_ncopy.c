#include <stdio.h>
#include <string.h>
int main(void) {
  char buf[16];
  memset(buf, '#', sizeof buf);
  strncpy(buf, "abc", 6);
  buf[15] = 0;
  printf("%s|\n", buf);
  strcpy(buf, "xy");
  strncat(buf, "zzzzzz", 3);
  printf("%s\n", buf);
  printf("%d %d %d\n", strncmp("apple", "apricot", 2), strncmp("apple", "apply", 5) < 0, strncmp("a", "a", 9));
  return 0;
}
