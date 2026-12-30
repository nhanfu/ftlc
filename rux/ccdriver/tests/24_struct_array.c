int printf(const char *fmt, ...);
struct Item { char name; int qty; double price; };
struct Item items[4] = {
  {'a', 2, 1.5},
  {'b', 5, 0.25},
  {'c', 1, 4.0},
  {'d', 3, 2.5}
};
int main(void) {
  int total = 0;
  double cost = 0.0;
  struct Item *it = items;
  for (int i = 0; i < 4; i++) {
    total += it[i].qty;
    cost += it[i].qty * it[i].price;
    printf("%c:%d:%.2f ", it[i].name, it[i].qty, it[i].price);
  }
  printf("total=%d cost=%.2f\n", total, cost);
  return total + (int)(cost * 4.0);
}
