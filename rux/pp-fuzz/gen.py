#!/usr/bin/env python3
"""gen.py OUTDIR COUNT SEED [valid]: write COUNT small random preprocessor inputs into OUTDIR (created if missing).

With `valid`, the inputs avoid the known error and divergence paths: argument counts match, #if expressions are made
of integer and character constants only (no shifts, no division, no identifiers), and no broken construct is injected.

Each file is C (.c) or C++ (.cpp, every other seed). The generator makes object-like and function-like macros
(with #, ##, __VA_ARGS__, and __VA_OPT__ in C++), macro invocations with random arguments (empty, nested, spanning
lines), text with literals and comments, line splices, #if/#elif/#else/#endif trees with random expressions, #ifdef,
#undef, #line, #pragma, __LINE__/__FILE__/__COUNTER__, and occasionally a broken construct (unbalanced parentheses,
a stray #endif, a bad #line) so that both accept and reject paths are compared. The same SEED always gives the same
files. Only the file names are chosen by the generator; the content is random.
"""
import os, random, sys

IDS = ['A', 'B', 'C', 'X', 'Y', 'F', 'G', 'H', 'S', 'V', 'E', 'N', 'cat', 'str']
PUNCT = ['+', '-', '*', '/', '%', '<', '>', '=', '!', '&', '|', '^', '~', '?', ':', ',', ';', '.', '->', '<<', '>>',
         '==', '!=', '<=', '>=', '&&', '||', '++', '--', '+=', '<<=', '#', '##', '[', ']', '{', '}', '(', ')', '...']
NUMS = ['0', '1', '2', '3', '7', '10', '42', '0x1f', '0XFF', '017', '1u', '2L', '3ULL', '0b11', '1e3', '1.5', '08',
        '4294967295', '9223372036854775807', '18446744073709551615', '0xffffffffffffffff', '1\'000']
INT_NUMS = ['0', '1', '2', '3', '7', '10', '42', '0x1f', '0XFF', '017', '1u', '2L', '3ULL', '0b11']
CHARS = ["'a'", "'\\n'", "'\\0'", "'\"'", "'\\\\'", "'\\x41'", "'\\377'", "'ab'", "u'x'", "L'y'"]
STRS = ['"s"', '"a\\"b"', '"\\\\"', '"/*"', '"//"', '"tab\\t"', '""', "L\"w\"", '"%d"']
COMMENTS = ['/* c */', '/* multi\n line */', '// end']


VALID = False


class Gen:
    def __init__(self, rnd, cpp):
        self.r = rnd
        self.cpp = cpp
        self.valid = VALID
        self.macros = {}   # name -> (params or None, variadic)
        self.counter_used = False

    def tok(self):
        r = self.r.random()
        if self.valid and r < 0.68 and r >= 0.55:
            return self.r.choice(['+', '-', '*', ',', ';', '.', '->', '<<', '==', '&&', '(', ')', '[', ']'])
        if r < 0.40:
            return self.r.choice(IDS)
        if r < 0.55:
            return self.r.choice(NUMS)
        if r < 0.68:
            return self.r.choice(PUNCT)
        if r < 0.74:
            return self.r.choice(CHARS)
        if r < 0.80:
            return self.r.choice(STRS)
        if r < 0.84:
            return self.r.choice(['__LINE__', '__FILE__', '__COUNTER__', '__INCLUDE_LEVEL__'])
        return self.r.choice(IDS)

    def args(self, depth=0, n=None):
        """Argument text for a macro call, with balanced parentheses; n arguments (random if None)."""
        if n is None:
            n = self.r.randint(0, 3)
        parts = []
        for _ in range(n):
            k = self.r.random()
            if k < 0.15:
                parts.append('')
            elif k < 0.25 and depth < 2:
                parts.append(self.invoke(depth + 1))
            elif k < 0.30:
                parts.append('(' + ' '.join(self.tok() for _ in range(self.r.randint(0, 3))) + ')')
            else:
                parts.append(' '.join(self.tok() for _ in range(self.r.randint(1, 4))))
        sep = self.r.choice([',', ', ', ' ,', ',\n'])
        return sep.join(parts)

    def invoke(self, depth=0):
        if not self.macros or self.r.random() < 0.2:
            name = self.r.choice(IDS)
            if self.r.random() < 0.5:
                return name
        else:
            name = self.r.choice(list(self.macros))
        params = self.macros.get(name, (None, False))
        if params[0] is None:
            return name
        params, variadic = params
        n = len(params)
        if variadic:
            n += self.r.randint(0, 2)
        if not self.valid and self.r.random() < 0.15:
            n = self.r.randint(0, 3)   # sometimes the wrong count, to reach the error paths
        if self.r.random() < 0.9:
            return '%s(%s)' % (name, self.args(depth, n))
        return name + ' ' + '(' + self.args(depth, n) + ')'

    def body(self, params, variadic):
        names = list(params) + (['__VA_ARGS__'] if variadic else [])
        out = []
        for _ in range(self.r.randint(0, 5)):
            k = self.r.random()
            if k < 0.3 and names:
                out.append(self.r.choice(names))
            elif k < 0.4 and names:
                out.append('#' + self.r.choice(names))
            elif k < 0.5 and len(names) and out:
                out.append('##')
                out.append(self.r.choice(names))
            elif k < 0.6 and self.macros:
                out.append(self.r.choice(list(self.macros)))
            elif k < 0.65 and self.cpp and variadic:
                out.append('__VA_OPT__(' + self.r.choice(['x', ',', '+ y']) + ')')
            else:
                out.append(self.tok())
        while out and out[-1] == '##':
            out.pop()
        while out and out[0] == '##':
            out.pop(0)
        return ' '.join(out)

    def define(self):
        name = self.r.choice(IDS)
        if self.r.random() < 0.5:
            self.macros[name] = (None, False)
            text = self.body([], False)
            return '#define %s %s' % (name, text)
        params = self.r.sample(['x', 'y', 'z'], self.r.randint(0, 2))
        variadic = self.r.random() < 0.4
        if variadic:
            plist = ', '.join(params + ['...'])
        else:
            plist = ', '.join(params)
        self.macros[name] = (params, variadic)
        sp = self.r.choice(['', ' '])
        return '#define %s(%s)%s%s' % (name, plist, sp, self.body(params, variadic))

    def expr(self, depth=0):
        if self.valid:
            return self.valid_expr(depth)
        r = self.r.random()
        if depth > 2 or r < 0.35:
            k = self.r.random()
            if k < 0.45:
                return self.r.choice(INT_NUMS + ['-1', '(-2)', '0x7fffffffffffffff'])
            if k < 0.6:
                return self.r.choice(CHARS)
            if k < 0.75:
                return self.r.choice(list(self.macros) or ['X'])
            if k < 0.85:
                return 'defined ' + self.r.choice(['X', 'A', 'F', 'nope'])
            return self.r.choice(['foo', 'nope2', 'X'])
        k = self.r.random()
        if k < 0.1:
            return '!' + self.expr(depth + 1)
        if k < 0.15:
            return '~' + self.expr(depth + 1)
        if k < 0.2:
            return '(' + self.expr(depth + 1) + ')'
        if k < 0.3:
            return self.expr(depth + 1) + ' ? ' + self.expr(depth + 1) + ' : ' + self.expr(depth + 1)
        op = self.r.choice(['+', '-', '*', '<<', '>>', '<', '>', '<=', '>=', '==', '!=', '&', '|', '^',
                            '&&', '||', '<<', '-', '+', '/', '%'])
        return self.expr(depth + 1) + ' ' + op + ' ' + self.expr(depth + 1)

    def valid_expr(self, depth):
        r = self.r.random()
        if depth > 2 or r < 0.35:
            k = self.r.random()
            if k < 0.6:
                return self.r.choice(INT_NUMS + ['-1', '(-2)', '0x7fffffffffffffff'])
            if k < 0.8:
                return self.r.choice(CHARS[:8])
            return 'defined ' + self.r.choice(['X', 'A', 'F', 'nope'])
        k = self.r.random()
        if k < 0.1:
            return '!' + self.valid_expr(depth + 1)
        if k < 0.2:
            return '(' + self.valid_expr(depth + 1) + ')'
        if k < 0.3:
            return self.valid_expr(depth + 1) + ' ? ' + self.valid_expr(depth + 1) + ' : ' + self.valid_expr(depth + 1)
        op = self.r.choice(['+', '-', '*', '<', '>', '<=', '>=', '==', '!=', '&', '|', '^', '&&', '||'])
        return self.valid_expr(depth + 1) + ' ' + op + ' ' + self.valid_expr(depth + 1)

    def directive(self):
        r = self.r.random()
        if r < 0.22:
            return self.define()
        if r < 0.27:
            return '#undef ' + self.r.choice(IDS)
        if r < 0.30:
            return '#line %d%s' % (self.r.choice([1, 5, 100, 2147483647, 0]), self.r.choice(['', ' "gen.c"', ' "a\\\\b.c"']))
        if r < 0.33:
            return '#pragma ' + self.r.choice(['once', 'message("m")', 'weak foo', 'GCC system_header', 'STDC FP_CONTRACT ON'])
        if r < 0.35:
            return self.r.choice(['#include "inc/a.h"', '#include "inc/lvl.h"', '#include <inc/a.h>'])
        if r < 0.38:
            return '#error stop' if self.r.random() < 0.1 else '#warning careful'
        return None


def block(g, rnd, depth, lines):
    """Append lines for a random sequence of text and directives at nesting depth."""
    n = rnd.randint(1, 4)
    for _ in range(n):
        k = rnd.random()
        if k < 0.35 and depth < 3:
            cond = rnd.choice(['if', 'ifdef', 'ifndef'])
            if cond == 'if':
                lines.append('#if ' + g.expr())
            else:
                lines.append('#%s %s' % (cond, rnd.choice(IDS + ['X'])))
            block(g, rnd, depth + 1, lines)
            if rnd.random() < 0.35:
                if rnd.random() < 0.5:
                    lines.append('#elif ' + g.expr())
                else:
                    lines.append('#elif 1')
                block(g, rnd, depth + 1, lines)
            if rnd.random() < 0.3:
                lines.append('#else')
                block(g, rnd, depth + 1, lines)
            lines.append('#endif')
        elif k < 0.5:
            d = g.directive()
            if d is not None:
                lines.append(d)
            else:
                lines.append(g.invoke())
        elif k < 0.6:
            lines.append(' '.join(g.tok() for _ in range(rnd.randint(1, 6))))
        elif k < 0.7:
            lines.append(g.invoke() + ' ' + g.invoke())
        elif k < 0.75:
            lines.append(rnd.choice(COMMENTS) + ' ' + g.invoke())
        elif k < 0.8:
            lines.append('\t' + g.invoke())
        elif k < 0.85:
            lines.append(g.invoke() + ' \\')
            lines.append(g.invoke())
        elif k < 0.9:
            lines.append('')
        else:
            lines.append(g.invoke() + ' ' + rnd.choice(COMMENTS))


def make(rnd, cpp):
    g = Gen(rnd, cpp)
    lines = []
    for _ in range(rnd.randint(2, 6)):
        lines.append(g.define())
    block(g, rnd, 0, lines)
    for _ in range(rnd.randint(1, 4)):
        lines.append(g.invoke())
    if rnd.random() < 0.05:
        if not VALID:
            lines.append(rnd.choice(['#endif', '#if (1', '#line 0x3', '#else', '#define']))
    if cpp and rnd.random() < 0.3:
        lines.append('const char *raw = R"x(\n#define RAW 1\n)x"; RAW')
    return '\n'.join(lines) + ('\n' if rnd.random() < 0.9 else '')


def main():
    global VALID
    out, count, seed = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    VALID = len(sys.argv) > 4 and sys.argv[4] == 'valid'
    os.makedirs(out, exist_ok=True)
    rnd = random.Random(seed)
    for i in range(count):
        cpp = (i % 2 == 1)
        text = make(random.Random(rnd.random()), cpp)
        name = 'g%05d_s%d%s.%s' % (i, seed, 'v' if VALID else '', 'cpp' if cpp else 'c')
        with open(os.path.join(out, name), 'w', newline='') as f:
            f.write(text)


if __name__ == '__main__':
    main()
