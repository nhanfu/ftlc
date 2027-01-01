#include <iostream>
#include <string>
#include <iomanip>
using std::cout;
using std::endl;
struct P { int x, y; };
std::ostream &operator<<(std::ostream &os, const P &p) { os << "(" << p.x << "," << p.y << ")"; return os; }
std::string join(const std::string &a, const std::string &b) { return a + "-" + b; }
int main() {
    std::string a = "one", b("two");
    std::string c = join(a, b);
    cout << c << " " << c.length() << " " << (c.find('-')) << " " << (c.find("zz") == std::string::npos) << endl;
    cout << (a < b) << (a == "one") << (a != b) << " " << a + "!" << " " << "<" + b << endl;
    for (char ch : c) cout << ch << '.';
    cout << endl;
    c[0] = 'O';
    c += '!';
    c.push_back('?');
    cout << c << " " << c.front() << c.back() << " " << c.compare("one") << endl;
    std::string n = std::to_string(42) + std::to_string(2.5);
    cout << n << " " << std::stoi("123") + 1 << std::endl;
    P p{3, 4};
    cout << p << " " << std::fixed << std::setprecision(2) << 3.14159 << " " << std::setw(6) << 42 << "|" << endl;
    int x; long y; std::string w, line;
    std::cin >> x >> y >> w;
    cout << x + y << " " << w << endl;
    std::getline(std::cin, line);
    while (std::getline(std::cin, line)) cout << "[" << line << "]";
    cout << endl;
    return 0;
}
