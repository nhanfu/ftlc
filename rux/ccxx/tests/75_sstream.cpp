#include <iostream>
#include <sstream>
#include <string>
#include <vector>
struct P { int x, y; };
std::ostream &operator<<(std::ostream &os, const P &p) { return os << '(' << p.x << ' ' << p.y << ')'; }
static std::vector<std::string> split(const std::string &s, char d) {
    std::vector<std::string> out;
    std::istringstream in(s);
    std::string item;
    while (std::getline(in, item, d))
        out.push_back(item);
    return out;
}
int main() {
    std::ostringstream os;
    os << "n=" << 5 << ' ' << 2.5 << ' ' << P{1, 2};
    std::string s = os.str();
    std::cout << s << " " << s.size() << std::endl;
    for (auto &w : split("a,bb,,c", ','))
        std::cout << '[' << w << ']';
    std::cout << std::endl;
    std::stringstream ss("3 4 5");
    int x, sum = 0;
    while (ss >> x)
        sum += x;
    std::cout << sum << std::endl;
    std::stringstream mix;
    mix << 10 << " " << 20;
    int a, b;
    mix >> a >> b;
    std::cout << a + b << " " << mix.str() << std::endl;
    std::istringstream words("one two  three");
    std::string w;
    int n = 0;
    while (words >> w)
        n++;
    std::cout << n << " " << w << std::endl;
    std::stringstream lines;
    lines << "l1\nl2\n";
    while (std::getline(lines, w))
        std::cout << w << ";";
    std::cout << std::endl;
}
