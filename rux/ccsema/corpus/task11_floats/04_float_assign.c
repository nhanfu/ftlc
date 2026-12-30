double f(double a, float b) {
  double x = a;
  float y = b;
  x = x + 1;
  x += 2.5;
  x -= 1;
  x *= 2.0;
  x /= 4.0;
  y = y / 2.0f;
  y *= 3.0f;
  x++;
  ++x;
  y--;
  --y;
  double z = a ? x : 2.0;
  float w = b ? y : 1.0f;
  return x + y + z + w;
}

int main(void) {
  return (int)f(1.0, 2.0f);
}
