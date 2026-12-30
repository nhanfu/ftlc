signed char sc[8];
unsigned char uc[8];
short ss[8];
unsigned short us[8];
int f(int i) {
  sc[i] = (signed char)(i - 4);
  uc[i] = (unsigned char)(i * 30);
  ss[i] = (short)(i * 1000 - 3000);
  us[i] = (unsigned short)(i * 7000);
  return sc[i] + uc[i] + ss[i] + us[i];
}
int main(void) { int s = 0; for (int i = 0; i < 8; i++) s += f(i); return s; }
