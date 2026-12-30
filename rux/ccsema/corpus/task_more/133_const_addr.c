static const int gi = 5;
static const int *gp = &gi;
int f(void) {
  const int ci = 6;
  const int *cp = &ci;
  return *gp + *cp;
}
int main(void) { return f(); }
