/* host-visible names with shared prefixes: the export trie and the export table have several levels */
__attribute__((export_name("api_open"))) int open_it(int x) { return x + 1; }
__attribute__((export_name("api_close"))) int close_it(int x) { return x + 2; }
__attribute__((export_name("api_read"))) long read_it(long x) { return x * 3; }
__attribute__((export_name("api"))) int api_it(int x) { return x ^ 5; }
__attribute__((export_name("zeta_long_name_export"))) double zeta(double x) { return x * 0.5; }
__attribute__((export_name("a"))) void a_it(void) { }
__attribute__((export_name("apx"))) int apx(int x) { return x - 7; }
int main(void) { return open_it(1) + close_it(1) + (int)read_it(2) + api_it(3) + (int)zeta(4.0) + apx(1) - 25; }
