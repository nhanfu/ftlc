// charconv
#include <charconv>
#include <cstdio>

int main() {
    char buf[32];
    auto r = std::to_chars(buf, buf + sizeof buf, -12345);
    *r.ptr = 0;
    printf("%s %d\n", buf, (int)(r.ec == std::errc()));
    auto h = std::to_chars(buf, buf + sizeof buf, 255u, 16);
    *h.ptr = 0;
    printf("%s\n", buf);
    printf("%d\n", (int)(std::to_chars(buf, buf + 2, 1000).ec == std::errc::value_too_large));
    const char *s = "421x";
    int v = 0;
    auto q = std::from_chars(s, s + 4, v);
    printf("%d %d %c\n", v, (int)(q.ec == std::errc()), *q.ptr);
    const char *big = "99999999999";
    auto o = std::from_chars(big, big + 11, v);
    printf("%d %d %d\n", v, (int)(o.ec == std::errc::result_out_of_range), (int)(o.ptr - big));
    const char *bad = "+1";
    printf("%d\n", (int)(std::from_chars(bad, bad + 2, v).ec == std::errc::invalid_argument));
    const char *fp = "2.5e1,";
    double d = 0;
    auto z = std::from_chars(fp, fp + 6, d);
    printf("%g %c\n", d, *z.ptr);
    unsigned long big2 = 0;
    const char *m = "-9";
    long neg = 0;
    std::from_chars(m, m + 2, neg);
    printf("%ld %lu %d\n", neg, big2, (int)(std::from_chars(m, m + 2, big2).ec == std::errc::invalid_argument));
    return 0;
}
