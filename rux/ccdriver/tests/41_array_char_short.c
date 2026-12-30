int printf(const char *fmt, ...);
signed char sc[5] = { -128, -1, 0, 1, 127 };
unsigned char uc[5] = { 0, 1, 127, 200, 255 };
short ss[4] = { -32768, -300, 300, 32767 };
unsigned short us[4] = { 0, 300, 40000, 65535 };
int main(void) {
  int acc = 0;
  for (int i = 0; i < 5; i++) {
    sc[i] -= 1;
    uc[i] += 1;
    acc += sc[i] + uc[i];
  }
  for (int i = 0; i < 4; i++) {
    ss[i] = ss[i] / 2;
    us[i] = us[i] + 100;
    acc += ss[i] + us[i];
  }
  printf("%d %d %d %d %d\n", sc[0], sc[4], uc[3], ss[1], us[2]);
  printf("%d %d %d %d %d\n", sc[2], uc[0], ss[0], ss[3], us[3]);
  return acc & 127;
}
