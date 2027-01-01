#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
template <typename T> class Stack {
    std::vector<T> items;
public:
    void push(const T &t) { items.push_back(t); }
    T pop() {
        if (items.empty())
            throw std::runtime_error("empty stack");
        T t = items.back();
        items.pop_back();
        return t;
    }
    bool empty() const { return items.empty(); }
    size_t size() const { return items.size(); }
};
int main() {
    Stack<std::string> s;
    s.push("a");
    s.push("b");
    std::cout << s.size() << " " << s.pop() << s.pop() << std::endl;
    try {
        s.pop();
    } catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
    }
    Stack<int> n;
    for (int i = 0; i < 10; i++)
        n.push(i * i);
    int sum = 0;
    while (!n.empty())
        sum += n.pop();
    std::cout << sum << "\n";
}
