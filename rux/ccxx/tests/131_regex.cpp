// <regex>: match, search, replace and the iterators
#include <cstdio>
#include <iostream>
#include <regex>
#include <string>

int main() {
    std::regex date("(\\d{4})-(\\d\\d)-(\\d\\d)");
    std::string s = "due 2027-01-02 and 2026-12-31.";
    std::smatch m;
    if (std::regex_search(s, m, date)) {
        std::cout << m[0].str() << " y=" << m[1] << " at " << m.position(0) << " len " << m.length(0) << " of "
                  << m.size() << "\n";
        std::cout << "[" << m.prefix().str() << "][" << m.suffix().str() << "]\n";
    }
    std::cout << std::regex_match(s, date) << std::regex_match(std::string("2027-01-02"), date) << "\n";
    std::cout << std::regex_replace(s, date, "$3/$2/$1") << "\n";

    std::regex word("[a-z]+", std::regex::icase);
    std::string t = "One two, THREE";
    for (std::sregex_iterator it(t.begin(), t.end(), word), end; it != end; ++it)
        std::cout << "<" << (*it)[0].str() << "@" << it->position(0) << ">";
    std::cout << "\n";

    std::regex comma("\\s*,\\s*");
    std::string csv = "a , b,c,, d";
    for (std::sregex_token_iterator it(csv.begin(), csv.end(), comma, -1), end; it != end; ++it)
        std::cout << "{" << it->str() << "}";
    std::cout << "\n";

    std::cmatch c;
    std::regex kv("(\\w+)=(\\w*)");
    if (std::regex_match("key=value", c, kv))
        printf("%s %s\n", c[1].str().c_str(), c.str(2).c_str());
    std::string text = "a=1; b=2; c=3";
    const char *at = text.c_str();
    while (std::regex_search(at, text.c_str() + text.size(), c, kv)) {
        printf("%s:%s ", c.str(1).c_str(), c.str(2).c_str());
        at = c.suffix().first;
    }
    printf("\n");
    try {
        std::regex bad("(");
    } catch (const std::regex_error &e) {
        printf("bad pattern\n");
    }
    return 0;
}
