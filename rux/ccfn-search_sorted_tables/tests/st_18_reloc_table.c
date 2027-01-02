/* slot 0 holds an address: its bytes in the data are zero until the linker fills them, so the table is not the
   sorted run 0,1..7 it looks like and the search must stay a scan */
static char anchor;
static const char *const tab[8] = {&anchor, (const char *)1, (const char *)2, (const char *)3,
                                   (const char *)4, (const char *)5, (const char *)6, (const char *)7};
int find(const char *x) {
  int i;
  for (i = 0; i < 8; i++)
    if (tab[i] == x) return i;
  return -1;
}
int main(void) { return find(&anchor) + 10 * find((const char *)5); }
