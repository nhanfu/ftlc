float rescale(float x, float y) { return x * y; }
float gfa[4] = { 1.25f, -2.5f, 0.0f, 100.5f };
float combine(float a, float b, float c) {
  float x = rescale(a, b) + c;
  float y = x / (a + 1.0f);
  float z = -y + x;
  return x + y + z + a - b + c;
}
int main(void) {
  float a = 1.1f, b = 2.2f, c = 3.3f;
  float x = combine(a, b, c);
  float y = a + b;
  float z = a * b;
  int c1 = (a < b) + (a <= b) * 2 + (a > b) * 4 + (a >= b) * 8 + (a == b) * 16 + (a != b) * 32;
  int c2 = (gfa[0] < 1.25f) + (gfa[1] > -3.0f) * 2 + (gfa[2] == 0.0f) * 4 + (gfa[3] != 100.0f) * 8;
  double d = 0.0 / 0.0;
  int cn = (d == d) + (d != d) * 2 + (d < 1.0) * 4 + (d <= 1.0) * 8 + (d > 1.0) * 16 + (d >= 1.0) * 32;
  return ((int)(x + y + z) + c1 + c2 + cn) & 255;
}
