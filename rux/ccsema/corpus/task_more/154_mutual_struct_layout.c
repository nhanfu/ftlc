struct C {
  long a;
  void (*f)(struct L *);
};
struct L {
  long pad;
  struct C c;
  long tail;
};
int main(void) {
  struct C c;
  struct L l;
  return (int)((char *)&l.tail - (char *)&l) + (int)sizeof(struct L) + (c.f != 0);
}
