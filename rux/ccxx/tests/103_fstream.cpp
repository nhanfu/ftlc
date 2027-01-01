#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
int main() {
    const char *path = "/tmp/ftl_fs2.txt";
    {
        ofstream out(path);
        if (!out) return 1;
        for (int i = 0; i < 3; i++) out << "line " << i << "\n";
        out.close();
    }
    {
        ofstream app(path, ios::app);
        app << "3.5 end" << endl;
    }
    ifstream in(path);
    if (!in.is_open()) return 2;
    string line;
    vector<string> lines;
    while (getline(in, line)) lines.push_back(line);
    in.close();
    for (auto &l : lines) cout << l << ";";
    cout << "\n";
    ifstream again;
    again.open(string(path));
    string word;
    int n;
    double d;
    again >> word >> n >> word >> n >> word >> n >> d >> word;
    cout << n << " " << d << " " << word << "\n";
    ifstream missing("/nonexistent/x");
    if (!missing) cout << "no file\n";
    istringstream ss(lines[1]);
    ss >> word >> n;
    cout << word << n + 1 << "\n";
    remove(path);
}
