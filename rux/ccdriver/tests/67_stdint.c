#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
int main(void) {
  int8_t a = INT8_MIN;
  uint8_t b = UINT8_MAX;
  int16_t c = INT16_MAX;
  uint16_t d = 65530u;
  int32_t e = INT32_MIN;
  uint32_t f = UINT32_MAX;
  int64_t g = INT64_MAX;
  uint64_t h = UINT64_C(18446744073709551615);
  intptr_t ip = -12345;
  uintptr_t up = (uintptr_t)ip;
  printf("%d %u %d %u %d %u %" PRId64 " %" PRIu64 "\n", (int)a, (unsigned)b, (int)c, (unsigned)d, (int)e, (unsigned)f, g, h);
  printf("%" PRIdPTR " %" PRIuPTR " %d %d %d\n", ip, up, (int)sizeof(int32_t), (int)sizeof(uint64_t), INT64_C(42) == 42);
  return (int)(sizeof(int8_t) + sizeof(int16_t) + sizeof(int32_t) + sizeof(int64_t));
}
