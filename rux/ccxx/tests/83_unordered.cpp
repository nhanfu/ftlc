#include <cstdio>
#include <string>
#include <unordered_map>
#include <unordered_set>
int main() {
    std::unordered_map<int, int> m;
    for (int i = 0; i < 40; i++)
        m[(i * 37) % 101] += i;
    for (auto &[k, v] : m)
        printf("%d:%d ", k, v);
    printf("| %d %d\n", (int)m.size(), (int)m.bucket_count());
    for (int i = 0; i < 101; i += 2)
        m.erase(i);
    for (const auto &p : m)
        printf("%d ", p.first);
    printf("| %d %d\n", (int)m.size(), (int)m.count(37));
    std::unordered_map<std::string, int> w = {{"alpha", 1}, {"beta", 2}, {"gamma", 3}, {"delta", 4}};
    w["epsilon"] = 5;
    w.insert({"zeta", 6});
    w.emplace("eta", 7);
    for (auto &p : w)
        printf("%s=%d ", p.first.c_str(), p.second);
    std::unordered_map<std::string, int> c = w;
    printf("\n");
    for (auto &p : c)
        printf("%s ", p.first.c_str());
    printf("| %d %d\n", w.find("beta") != w.end(), (int)w.at("gamma"));
    std::unordered_set<std::string> s;
    const char *words[] = {"to", "be", "or", "not", "to", "be", "that", "is", "the", "question", "whether", "nobler", "in", "mind", "suffer"};
    for (const char *x : words)
        s.insert(x);
    for (const std::string &x : s)
        printf("%s ", x.c_str());
    printf("| %d %d\n", (int)s.size(), (int)s.bucket_count());
    std::unordered_set<long> big;
    for (long i = 0; i < 5000; i++)
        big.insert(i * 1000003);
    long sum = 0, k = 0;
    for (long x : big)
        sum += x % 977 * ++k;
    printf("%ld %d\n", sum, (int)big.bucket_count());
}
