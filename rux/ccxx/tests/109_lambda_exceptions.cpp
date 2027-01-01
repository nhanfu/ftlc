// exceptions thrown out of lambdas destroy only the lambda's own objects
#include <cstdio>
#include <vector>
#include <stdexcept>
#include <string>
void g(int i) { if (i) throw std::out_of_range("z"); }
struct D { const char *n; ~D() { printf("~%s ", n); } };
int main(){ D d{"outer"}; std::vector<int> v{1}; auto r = [](int i) -> int { D x{"in"}; g(i); return 1; }; try { printf("%d ", r(0)); printf("%d ", r(3)); } catch (const std::exception &e) { printf("! "); } auto a = [&](int i) { D y{"a"}; return v.at(i); }; try { printf("%d ", a(0)); printf("%d ", a(5)); } catch (const std::out_of_range &e) { printf("? "); } try { auto h = [](int i) -> int { if (i) throw std::runtime_error("x"); return 2; }; D t{"t"}; printf("%d ", h(0)); printf("%d ", h(1)); } catch (const std::exception &e) { printf("c "); } std::string s = "q"; auto w = [=](int i) -> std::string { if (i) throw std::runtime_error(s); return s; }; try { printf("%s ", w(0).c_str()); w(1); } catch (const std::runtime_error &e) { printf("%s ", e.what()); } }
