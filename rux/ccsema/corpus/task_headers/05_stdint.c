#include <stdint.h>
uint32_t f(uint32_t a, int16_t b) {
  uint8_t c = (uint8_t)a;
  return (a >> 8) + (uint32_t)b + (uint32_t)c;
}
int main(void) {
  return (int)f(0x12345678u, -2);
}
