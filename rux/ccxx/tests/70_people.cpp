#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
struct Person {
    std::string name;
    int age;
};
int main() {
    std::vector<Person> people = {{"An", 30}, {"Binh", 25}, {"Chi", 35}};
    std::sort(people.begin(), people.end(), [](const auto &a, const auto &b) { return a.age < b.age; });
    for (const auto &p : people)
        std::cout << p.name << ":" << p.age << " ";
    std::cout << std::endl;
    int total = std::accumulate(people.begin(), people.end(), 0, [](int s, const Person &p) { return s + p.age; });
    auto it = std::find_if(people.begin(), people.end(), [&](const Person &p) { return p.age > 28; });
    std::cout << total << " " << (it != people.end() ? it->name : "none") << std::endl;
    std::string text = "hello world";
    std::reverse(text.begin(), text.end());
    std::cout << text << " " << std::count(text.begin(), text.end(), 'l') << std::endl;
    std::vector<int> v(10);
    std::iota(v.begin(), v.end(), 1);
    auto even = std::count_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; });
    std::cout << even << " " << *std::max_element(v.begin(), v.end()) << std::endl;
}
