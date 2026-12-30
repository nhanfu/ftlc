#include <ctype.h>
#include <stdio.h>
int main(void) {
  const char *s = "Ab3 !\tZ9z";
  int up = 0, lo = 0, dig = 0, space = 0, punct = 0, alnum = 0, xd = 0;
  for (int i = 0; s[i]; i++) {
    unsigned char c = (unsigned char)s[i];
    if (isupper(c)) up++;
    if (islower(c)) lo++;
    if (isdigit(c)) dig++;
    if (isspace(c)) space++;
    if (ispunct(c)) punct++;
    if (isalnum(c)) alnum++;
    if (isxdigit(c)) xd++;
  }
  char t[8];
  t[0] = (char)toupper('q');
  t[1] = (char)tolower('Q');
  t[2] = (char)toupper('3');
  t[3] = (char)tolower('!');
  t[4] = 0;
  printf("%d %d %d %d %d %d %d %s %d %d\n", up, lo, dig, space, punct, alnum, xd, t, isalpha('a') != 0, isblank(' ') != 0);
  return up + lo + dig;
}
