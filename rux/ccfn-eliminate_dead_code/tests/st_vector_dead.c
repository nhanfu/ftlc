typedef int v4i __attribute__((vector_size(16)));
int vd(v4i a, v4i b, int k) {
  v4i x = a * b;
  v4i y = x + a;
  return k;
}
int main(void) { v4i a = {1, 2, 3, 4}; v4i b = {5, 6, 7, 8}; return vd(a, b, 3); }
