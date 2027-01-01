// The stream manipulators.
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::setw(5) << std::setfill('*') << 42 << std::fixed << std::setprecision(2) << 3.14159 << std::hex << 255
              << std::dec << '|' << std::left << std::setw(4) << 7 << '|' << std::right << std::setw(6) << std::string("ab")
              << std::endl;
    using namespace std;
    long long big = 1LL << 40;
    unsigned u = 4000000000u;
    cout << setfill(' ') << defaultfloat << setprecision(6) << big << " " << u << " " << true << " " << boolalpha << false
         << ' ' << 3.5f << ' ' << showpos << 5 << noshowpos << ' ' << hex << -1 << ' ' << showbase << 31 << dec << ' '
         << uppercase << scientific << 12345.678 << nouppercase << defaultfloat << ' ' << showpoint << 2.0 << noshowpoint
         << flush << endl;
    cout << setw(8) << -12 << '|' << setw(3) << "abcdef" << '|' << setw(6) << true << '|' << setw(3) << 'x' << "|\n";
    cout.precision(3);
    cout << 2.0 / 3 << ' ' << 1e20 << ' ' << oct << 64 << dec << '\n';
}
