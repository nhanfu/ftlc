#include <limits.h>
int main(void) {
  return (CHAR_BIT == 8) + (SCHAR_MIN < 0) + (UCHAR_MAX == 255)
       + (INT_MIN < 0) + (LONG_MAX > 0) + (ULONG_MAX > 0)
       + (LLONG_MIN < 0) + (SIZE_MAX > 0) + (WCHAR_MAX > 0);
}
