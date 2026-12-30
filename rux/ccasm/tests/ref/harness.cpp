// Build: g++ -std=c++23 -I$FTLC_SRC/src harness.cpp att_asm.o -o refasm, where att_asm.o is src/arch/x64/att_asm.cpp
// compiled with the same flags (it has no other dependency). Run: refasm < FILE.s
// Reference harness: runs FTLC's assemble_att on stdin and prints the bytes, labels and the error.
#include "arch/x64/att_asm.h"
#include <cstdio>
#include <iostream>
#include <sstream>
using namespace Ftl;
int main() {
    std::stringstream ss; ss << std::cin.rdbuf();
    std::string text = ss.str();
    Vec<AsmSymRef> ext;
    String out; Vec<Pair<String, usize>> labels;
    usize align = 0, line = 0;
    String err = Ftl::assemble_att(text, out, &ext, &labels, &align, &line);
    std::printf("err %d line %zu align %zu\n", err.empty() ? 0 : 1, (size_t)line, (size_t)align);
    if (!err.empty()) std::printf("msg %s\n", err.c_str());
    std::printf("bytes ");
    for (unsigned char c : std::string(out.begin(), out.end())) std::printf("%02x", c);
    std::printf("\n");
    for (auto& l : labels) std::printf("label %s %zu\n", l.first.c_str(), (size_t)l.second);
    for (auto& e : ext) std::printf("ext %s addend %lld at %u kind %c line %u\n", e.name.c_str(), (long long)e.addend, (unsigned)e.at, e.kind, (unsigned)e.line);
    return 0;
}
