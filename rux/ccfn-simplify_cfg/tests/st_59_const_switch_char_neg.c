int f(void) {
  switch ((signed char)-1) {
    case 1: return 1;
    case -1: return 9;
    default: return 0;
  }
}
int main(void) { return f(); }
