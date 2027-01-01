#include <bitset>
#include <cstdio>
#include <iostream>
#include <string>
int main() {
    std::bitset<10> a(0b1011), b;
    b.set(9);
    b[2] = true;
    b[3] = b[2];
    printf("%s %s %d %d %d\n", a.to_string().c_str(), b.to_string().c_str(), (int)a.count(), (int)a[0], (int)b.test(9));
    auto c = (a | b) ^ std::bitset<10>(1);
    printf("%lu %d%d%d\n", c.to_ulong(), c.any(), c.none(), c.all());
    printf("%s %s %s\n", (c << 3).to_string().c_str(), (c >> 2).to_string().c_str(), (~c).to_string().c_str());
    std::bitset<70> big;
    big.set();
    big.reset(3);
    big.flip(69);
    printf("%d %d\n", (int)big.count(), (int)big.size());
    std::bitset<8> s(std::string("1100"));
    std::cout << s.to_string() << " " << s.count() << std::endl;
}
static int ones(const std::bitset<8> &x) {
    int n = 0;
    for (int i = 0; i < 8; i++)
        if (x[i])
            n++;
    return n;
}
struct More {
    More() {
        std::bitset<8> s(170);
        s[0] = s[1];
        s[7] = false;
        printf("%d %s %d\n", ones(s), s.to_string().c_str(), (int)s[1]);
    }
} more;
