#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>
namespace shapes {
struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
    std::string label;
};
template <int Sides>
struct Regular final : Shape {
    double side = 1;
    double area() const override { return side * side * Sides / 4; }
};
}
enum class Mode : unsigned char { Off, On };
Mode mode = Mode::On;
std::vector<std::unique_ptr<shapes::Shape>> all;
static std::optional<double> largest(const std::vector<std::unique_ptr<shapes::Shape>>& v) {
    if (v.empty()) throw std::runtime_error("nothing");
    double best = 0;
    for (const auto& s : v) best = std::max(best, s->area());
    return best;
}
int main() {
    all.push_back(std::make_unique<shapes::Regular<4>>());
    all.push_back(std::make_unique<shapes::Regular<6>>());
    std::map<std::string, std::variant<int, std::string>> seen;
    alignas(32) float lanes[8] = {};
    std::function<int(int)> add = [&](int x) { return x + int(lanes[0]) + int(seen.size()); };
    try {
        seen["area"] = int(*largest(all));
        largest({});
    } catch (const std::exception& e) {
        seen["error"] = std::string(e.what());
    }
    return add(int(seen.size())) - 4;
}
