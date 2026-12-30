// Reference: FTLC's own structure() (src/arch/wasm/structure.cpp, with its flow graph in src/backend/flowgraph.cpp)
// run on a control-flow graph read from a text file. The FTLC sources are included unchanged (unity.cpp); only the
// driver's main is renamed, as in rux/cclex/ref/dump.cpp.
//
// usage: structure_ref GRAPH > EVENTS      (build with rux/ccstruct/ref/build.sh)
//
// The graph format is described in rux/ccstruct/README.md. The output is one line per fact:
//   states N / dispatch 0|1 / max_depth N / table V0 V1 ... / then one line per event: NAME A B NEG
// Exit status: 0 when FTLC gave a result, 2 on a malformed graph (message on stderr).
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace Ftl;

namespace {

struct Node {
    std::string kind;   // br, condbr, switch, ret, unreachable
    bool phi = false;
    std::vector<unsigned> succ;
};

[[noreturn]] void bad(int line, const char* msg) {
    std::fprintf(stderr, "structure_ref: line %d: %s\n", line, msg);
    std::exit(2);
}

// the number of successors a kind takes; -1 means one or more
int arity(const std::string& k) {
    if (k == "br") return 1;
    if (k == "condbr") return 2;
    if (k == "switch") return -1;
    if (k == "ret" || k == "unreachable") return 0;
    return -2;
}

const char* ev_name(Wasm::Ev e) {
    switch (e) {
        case Wasm::Ev::Block: return "Block";
        case Wasm::Ev::Loop: return "Loop";
        case Wasm::Ev::If: return "If";
        case Wasm::Ev::Else: return "Else";
        case Wasm::Ev::End: return "End";
        case Wasm::Ev::Code: return "Code";
        case Wasm::Ev::Copies: return "Copies";
        case Wasm::Ev::Br: return "Br";
        case Wasm::Ev::BrIf: return "BrIf";
        case Wasm::Ev::BrTable: return "BrTable";
        case Wasm::Ev::SetState: return "SetState";
        case Wasm::Ev::Return: return "Return";
        case Wasm::Ev::Unreachable: return "Unreachable";
    }
    return "?";
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "usage: structure_ref GRAPH\n");
        return 2;
    }
    std::FILE* in = std::fopen(argv[1], "rb");
    if (!in) {
        std::fprintf(stderr, "structure_ref: cannot read %s\n", argv[1]);
        return 2;
    }
    std::vector<Node> nodes;
    char buf[4096];
    int lineno = 0;
    while (std::fgets(buf, sizeof buf, in)) {
        ++lineno;
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r' || line.back() == ' ')) line.pop_back();
        std::size_t p = line.find_first_not_of(" \t");
        if (p == std::string::npos || line[p] == '#') continue;
        // tokens
        std::vector<std::string> tok;
        std::size_t i = p;
        while (i < line.size()) {
            std::size_t j = line.find_first_of(" \t", i);
            if (j == std::string::npos) j = line.size();
            tok.push_back(line.substr(i, j - i));
            i = line.find_first_not_of(" \t", j);
            if (i == std::string::npos) break;
        }
        if (tok.size() < 3 || tok[0] != "block") bad(lineno, "expected: block ID KIND [phi] SUCC...");
        unsigned long id = std::strtoul(tok[1].c_str(), nullptr, 10);
        if (id != nodes.size()) bad(lineno, "block ids must be 0, 1, 2, ... in order");
        Node n;
        n.kind = tok[2];
        int ar = arity(n.kind);
        if (ar == -2) bad(lineno, "unknown kind");
        std::size_t k = 3;
        if (k < tok.size() && tok[k] == "phi") {
            n.phi = true;
            ++k;
        }
        for (; k < tok.size(); ++k) n.succ.push_back(unsigned(std::strtoul(tok[k].c_str(), nullptr, 10)));
        if (ar >= 0 && int(n.succ.size()) != ar) bad(lineno, "wrong number of successors for the kind");
        if (ar == -1 && n.succ.empty()) bad(lineno, "a switch needs a successor");
        nodes.push_back(n);
    }
    std::fclose(in);
    if (nodes.empty()) bad(lineno, "no block");
    for (const Node& n : nodes)
        for (unsigned s : n.succ)
            if (s >= nodes.size()) bad(lineno, "successor out of range");

    IR::Function f;
    f.name = "graph";
    for (std::size_t b = 0; b < nodes.size(); ++b) f.new_block();
    for (std::size_t b = 0; b < nodes.size(); ++b) {
        IR::Block* blk = f.blocks[b];
        const Node& n = nodes[b];
        if (n.phi) blk->append(f.new_inst(IR::Op::Phi, IR::Ty::I64));
        IR::Op op = n.kind == "br"       ? IR::Op::Br
                    : n.kind == "condbr" ? IR::Op::CondBr
                    : n.kind == "switch" ? IR::Op::Switch
                    : n.kind == "ret"    ? IR::Op::Ret
                                         : IR::Op::Unreachable;
        blk->append(f.new_inst(op, IR::Ty::None));
        IR::BlockList targets;
        for (unsigned s : n.succ) targets.push_back(f.blocks[s]);
        blk->succs = targets;
    }

    Wasm::Structured s = Wasm::structure(f, nullptr);
    std::printf("states %u\n", s.states);
    std::printf("dispatch %d\n", s.dispatch ? 1 : 0);
    std::printf("max_depth %u\n", s.max_depth);
    std::printf("table");
    for (u32 v : s.table) std::printf(" %u", v);
    std::printf("\n");
    for (const Wasm::Event& e : s.events)
        std::printf("%s %u %u %d\n", ev_name(e.ev), e.a, e.b, e.negate ? 1 : 0);
    return 0;
}
