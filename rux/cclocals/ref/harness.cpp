// Reference harness for locals.rux: FTLC's own share_locals (src/arch/wasm/locals.cpp, reached through unity.cpp, which
// is unmodified) run on a function read from the text format of rux/cclocals/FORMAT.md.
//
//   harness < INPUT > OUTPUT   exit 0: OUTPUT is printed; exit 2: the input is not valid; exit 3: a class number
//                              of 128 or more, which locals.rux does not support; exit 4: a count over the capacity of
//                              locals.rux (values 2048, instructions 2048, blocks 256, operands 8192, succ or pred
//                              entries 2048 in all) (message on stderr)
//
// The output lines are the ones of locals.rux: "local ...", "classes ..." and, when the input asks for it, "early ...".
// The function is built from the parsed text as FTLC's IR: Block and Inst objects linked by ops, succs and preds, with
// the same order of preds, so that the phi operand k is the value from preds[k]. Only the fields share_locals reads are
// set (op, ty, dead, block, ops, succs, preds, id, next_id, blocks).
#define main ftlc_driver_main
#include "unity.cpp"
#undef main
// unity.cpp takes locals.cpp only for the wasm target; this build is x64, so the file is taken here, unchanged
#include "arch/wasm/locals.cpp"

#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>

using namespace Ftl;
using namespace Ftl::IR;

namespace {

[[noreturn]] void bad(int line, const char* why) {
    std::fprintf(stderr, "harness: line %d: %s\n", line, why);
    std::exit(2);
}

// the values of the text as the lines of FORMAT.md give them
// the capacities of locals.rux (its tables): an input over one of them is refused with status 4
constexpr usize kMaxValues = 2048, kMaxInsts = 2048, kMaxBlocks = 256, kMaxOps = 8192, kMaxEdges = 2048;

[[noreturn]] void capacity(int line) {
    std::fprintf(stderr, "harness: line %d: capacity exceeded\n", line);
    std::exit(4);
}

struct Parsed {
    usize succs_total = 0, preds_total = 0, ops_total = 0;
    i64 first = 0;
    i64 nv = -1;
    bool have_cls = false, have_fold = false, early = false;
    Vec<i64> cls, fold;
    struct Blk {
        Vec<i64> succ, pred;
        Vec<usize> insts;
    };
    Vec<Blk> blocks;
    struct Ins {
        i64 id;
        std::string kind;
        bool dead;
        Vec<i64> ops;
        usize block;
    };
    Vec<Ins> insts;
};

bool number(const std::string& s, i64& v) {
    usize k = (!s.empty() && s[0] == '-') ? 1 : 0;
    if (k >= s.size() || s.size() > 15) return false;
    for (usize j = k; j < s.size(); ++j)
        if (s[j] < '0' || s[j] > '9') return false;
    v = std::stoll(s);
    return true;
}

i64 num_at(const std::string& s, int line) {
    i64 v;
    if (!number(s, v)) bad(line, "not a number");
    return v;
}

}  // namespace

int main() {
    Parsed p;
    std::string text, l;
    int line_no = 0;
    while (std::getline(std::cin, l)) {
        ++line_no;
        if (auto h = l.find('#'); h != std::string::npos) l.resize(h);
        std::istringstream ss(l);
        Vec<std::string> t;
        for (std::string w; ss >> w;) t.push_back(w);
        if (t.empty()) continue;
        const std::string& k = t[0];
        if (k == "first") {
            if (t.size() != 2) bad(line_no, "first takes one number");
            p.first = num_at(t[1], line_no);
            if (p.first < 0) bad(line_no, "first is negative");
        } else if (k == "values") {
            if (t.size() != 2 || p.nv >= 0) bad(line_no, "values takes one number, once");
            p.nv = num_at(t[1], line_no);
            if (p.nv < 0) bad(line_no, "values out of range");
            if (p.nv > kMaxValues) capacity(line_no);
        } else if (k == "cls" || k == "folded") {
            if (p.nv < 0) bad(line_no, "values must come first");
            if (t.size() != usize(p.nv) + 1) bad(line_no, "one number per value");
            Vec<i64>& v = k == "cls" ? p.cls : p.fold;
            bool& have = k == "cls" ? p.have_cls : p.have_fold;
            if (have) bad(line_no, "given twice");
            have = true;
            for (usize j = 1; j < t.size(); ++j) v.push_back(num_at(t[j], line_no));
            if (k == "folded")
                for (i64 x : v)
                    if (x != 0 && x != 1) bad(line_no, "folded is 0 or 1");
        } else if (k == "early") {
            if (t.size() != 1) bad(line_no, "early takes no operands");
            p.early = true;
        } else if (k == "block") {
            if (t.size() < 4 || t[2] != "succ") bad(line_no, "block B succ ... pred ...");
            i64 b = num_at(t[1], line_no);
            if (b != i64(p.blocks.size())) bad(line_no, "blocks are numbered 0, 1, ... in order");
            usize j = 3;
            Parsed::Blk blk;
            for (; j < t.size() && t[j] != "pred"; ++j) blk.succ.push_back(num_at(t[j], line_no));
            if (j == t.size()) bad(line_no, "block without pred");
            for (++j; j < t.size(); ++j) blk.pred.push_back(num_at(t[j], line_no));
            if (p.blocks.size() >= kMaxBlocks) capacity(line_no);
            p.blocks.push_back(blk);
            p.succs_total += blk.succ.size(), p.preds_total += blk.pred.size();
            if (p.succs_total > kMaxEdges || p.preds_total > kMaxEdges) capacity(line_no);
        } else if (k == "inst") {
            if (t.size() < 3) bad(line_no, "inst ID KIND ...");
            if (p.blocks.empty()) bad(line_no, "inst before any block");
            Parsed::Ins in{num_at(t[1], line_no), t[2], false, {}, p.blocks.size() - 1};
            static const char* kinds[] = {"phi", "val", "void", "store", "br", "condbr", "ret"};
            bool known = false;
            for (const char* q : kinds) known = known || in.kind == q;
            if (!known) bad(line_no, "unknown kind");
            usize j = 3;
            if (j < t.size() && t[j] == "dead") {
                if (in.kind != "phi") bad(line_no, "dead is for phi only");
                in.dead = true, ++j;
            }
            for (; j < t.size(); ++j) in.ops.push_back(num_at(t[j], line_no));
            if (p.insts.size() >= kMaxInsts) capacity(line_no);
            p.ops_total += in.ops.size();
            if (p.ops_total > kMaxOps) capacity(line_no);
            p.blocks.back().insts.push_back(p.insts.size());
            p.insts.push_back(in);
        } else {
            bad(line_no, "unknown keyword");
        }
    }
    if (p.nv < 0 || !p.have_cls) bad(0, "values and cls are required");

    // validation: what FTLC's IR requires of the function
    i64 nv = p.nv;
    Vec<i64> inst_of(usize(nv), -1);
    for (usize q = 0; q < p.insts.size(); ++q) {
        const auto& in = p.insts[q];
        if (in.id < 0 || in.id >= nv) bad(0, "inst id out of range");
        if (inst_of[usize(in.id)] >= 0) bad(0, "inst id given twice");
        inst_of[usize(in.id)] = i64(q);
    }
    usize nb = p.blocks.size();
    for (usize b = 0; b < nb; ++b) {
        const auto& blk = p.blocks[b];
        if (blk.insts.empty()) bad(0, "block without instructions");
        for (usize j = 0; j < blk.insts.size(); ++j) {
            const auto& in = p.insts[blk.insts[j]];
            bool term = in.kind == "br" || in.kind == "condbr" || in.kind == "ret";
            bool last = j + 1 == blk.insts.size();
            if (term != last) bad(0, "a terminator is the last instruction of its block");
            if (in.kind == "phi" && j > 0 && p.insts[blk.insts[j - 1]].kind != "phi")
                bad(0, "phi must come first in its block");
            if (in.kind == "phi" && in.ops.size() != blk.pred.size()) bad(0, "phi has one operand per pred");
            if (in.kind == "br" && (blk.succ.size() != 1 || !in.ops.empty())) bad(0, "br has one succ, no operand");
            if (in.kind == "condbr" && (blk.succ.size() != 2 || in.ops.size() != 1))
                bad(0, "condbr has two succs and one operand");
            if (in.kind == "ret" && (!blk.succ.empty() || in.ops.size() > 1)) bad(0, "ret has no succ, 0 or 1 operand");
            for (i64 o : in.ops)
                if (o < 0 || o >= nv || inst_of[usize(o)] < 0) bad(0, "operand is not a value of the input");
        }
        for (i64 s : blk.succ) {
            if (s < 0 || usize(s) >= nb) bad(0, "succ out of range");
            // a succ edge b -> s is a pred edge of s, the same number of times
            i64 want = 0, have = 0;
            for (i64 x : blk.succ) want += x == s;
            for (i64 x : p.blocks[usize(s)].pred) have += x == i64(b);
            if (want != have) bad(0, "succ and pred lists disagree");
        }
        for (i64 q : blk.pred) {
            if (q < 0 || usize(q) >= nb) bad(0, "pred out of range");
            i64 want = 0, have = 0;
            for (i64 x : p.blocks[usize(q)].succ) want += x == i64(b);
            for (i64 x : blk.pred) have += x == q;
            if (want != have) bad(0, "succ and pred lists disagree");
        }
    }
    // the folded values read their operands: a cycle among them would make FTLC's walk recurse forever
    {
        Vec<int> state(usize(nv), 0);
        Vec<usize> pos(usize(nv), 0);
        for (usize k = 0; p.have_fold && k < usize(nv); ++k)
            if (p.fold[k] == 1 && inst_of[k] < 0) bad(0, "folded id is not an instruction");
        for (usize root = 0; root < usize(nv); ++root) {
            if (!p.have_fold || p.fold[root] != 1 || state[root] != 0) continue;
            Vec<i64> stk{i64(root)};
            state[root] = 1;
            while (!stk.empty()) {
                i64 u = stk.back();
                const auto& w = p.insts[usize(inst_of[usize(u)])];
                if (pos[usize(u)] < w.ops.size()) {
                    i64 x = w.ops[pos[usize(u)]++];
                    if (p.fold[usize(x)] != 1) continue;
                    if (state[usize(x)] == 1) bad(0, "folded values depend on themselves");
                    if (state[usize(x)] == 0) state[usize(x)] = 1, stk.push_back(x);
                } else {
                    state[usize(u)] = 2;
                    stk.pop_back();
                }
            }
        }
    }
    for (i64 c : p.cls)
        if (c >= 128) {
            // the same status as locals.rux for a class it does not support
            std::fprintf(stderr, "harness: class %lld is not supported (0..127)\n", (long long)c);
            return 3;
        }

    // build FTLC's IR
    IR::Function f;
    f.next_id = i32(nv);
    f.blocks.resize(nb);
    Vec<IR::Block*> bl(nb);
    for (usize b = 0; b < nb; ++b) {
        bl[b] = new IR::Block();
        bl[b]->id = i32(b);
        bl[b]->fn = &f;
        f.blocks[b] = bl[b];
    }
    Vec<IR::Inst*> ins(p.insts.size());
    for (usize q = 0; q < p.insts.size(); ++q) {
        const auto& in = p.insts[q];
        IR::Inst* i = new IR::Inst();
        i->op = in.kind == "phi" ? Op::Phi : in.kind == "val" ? Op::Add : in.kind == "void" ? Op::Call
              : in.kind == "store" ? Op::Store : in.kind == "br" ? Op::Br : in.kind == "condbr" ? Op::CondBr : Op::Ret;
        i->ty = (in.kind == "phi" || in.kind == "val") ? Ty::I32 : Ty::None;
        i->id = i32(in.id);
        i->dead = in.dead;
        ins[q] = i;
    }
    for (usize q = 0; q < p.insts.size(); ++q)
        for (i64 o : p.insts[q].ops) ins[q]->ops.push_back(ins[usize(inst_of[usize(o)])]);
    for (usize b = 0; b < nb; ++b) {
        for (usize q : p.blocks[b].insts) {
            bl[b]->insts.push_back(ins[q]);
            ins[q]->block = bl[b];
        }
        for (i64 s : p.blocks[b].succ) bl[b]->succs.push_back(bl[usize(s)]);
        for (i64 q : p.blocks[b].pred) bl[b]->preds.push_back(bl[usize(q)]);
    }

    Vec<i32> cls(usize(nv), -1);
    for (usize k = 0; k < usize(nv); ++k) cls[k] = i32(p.cls[k]);
    Vec<u8> fold;
    if (p.have_fold) {
        fold.resize(usize(nv));
        for (usize k = 0; k < usize(nv); ++k) fold[k] = u8(p.fold[k]);
    }
    Vec<i32> classes;
    Vec<u8> early_bits;
    Vec<i32> local = Ftl::Wasm::share_locals(f, cls, fold, i32(p.first), classes, p.early ? &early_bits : nullptr);

    std::string out = "local";
    for (usize k = 0; k < usize(nv); ++k) out += " " + std::to_string(local[k]);
    out += "\nclasses";
    for (i32 c : classes) out += " " + std::to_string(c);
    out += "\n";
    if (p.early) {
        out += "early";
        for (usize b = 0; b < nb; ++b) out += " " + std::to_string(early_bits[b]);
        out += "\n";
    }
    std::fputs(out.c_str(), stdout);
    return 0;
}
