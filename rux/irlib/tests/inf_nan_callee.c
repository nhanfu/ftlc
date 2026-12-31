/* A Call whose first operand is a non-finite constant: the reader must not take "inf@%n" or "nan@%n" as part of the callee name. */
void sink(double x);
void sink2(double x, int n);
int main(void) {
  sink(__builtin_inf());
  sink2(__builtin_nan(""), 3);
  sink(-__builtin_inf());
  sink(1.5);
  return 0;
}
