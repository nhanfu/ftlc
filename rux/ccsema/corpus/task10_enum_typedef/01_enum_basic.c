enum Color { RED, GREEN = 5, BLUE };
int main(void) {
  enum Color c = GREEN;
  c = BLUE;
  return c;
}
