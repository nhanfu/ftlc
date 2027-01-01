#include <cstdio>
#include <memory>
#include <string>
#include <vector>
struct Node {
    std::string name;
    Node(std::string n) : name(n) { printf("make %s\n", name.c_str()); }
    ~Node() { printf("drop %s\n", name.c_str()); }
};
int main() {
    {
        std::unique_ptr<Node> a(new Node("a"));
        auto b = std::make_unique<Node>("b");
        printf("%s %s\n", a->name.c_str(), (*b).name.c_str());
        std::unique_ptr<Node> c = std::move(a);
        printf("%d %d\n", a == nullptr, c != nullptr);
    }
    printf("--\n");
    {
        std::shared_ptr<Node> s = std::make_shared<Node>("s");
        std::vector<std::shared_ptr<Node>> v;
        v.push_back(s);
        v.push_back(s);
        printf("%ld\n", s.use_count());
        v.clear();
        printf("%ld\n", s.use_count());
    }
    return 0;
}
