#include <stddef.h>
int main(void) {
  wchar_t a = L'A';
  wchar_t b = u'z';
  return (int)(a + b);
}
