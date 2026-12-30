#include <stdio.h>
#include <string.h>
#include "common.h"

static const char default_script[] =
  "// MiniScript demo program exercising functions, recursion and control flow\n"
  "func gcd(a, b) {\n"
  "  while (b != 0) {\n"
  "    let t = a % b;\n"
  "    a = b;\n"
  "    b = t;\n"
  "  }\n"
  "  return a;\n"
  "}\n"
  "\n"
  "func fib(n) {\n"
  "  if (n < 2) {\n"
  "    return n;\n"
  "  }\n"
  "  return fib(n - 1) + fib(n - 2);\n"
  "}\n"
  "\n"
  "func fact(n) {\n"
  "  if (n <= 1) {\n"
  "    return 1;\n"
  "  }\n"
  "  return n * fact(n - 1);\n"
  "}\n"
  "\n"
  "func power(base, exp) {\n"
  "  let r = 1;\n"
  "  while (exp > 0) {\n"
  "    if (exp % 2 == 1) {\n"
  "      r = r * base;\n"
  "    }\n"
  "    base = base * base;\n"
  "    exp = exp / 2;\n"
  "  }\n"
  "  return r;\n"
  "}\n"
  "\n"
  "func is_prime(n) {\n"
  "  if (n < 2) {\n"
  "    return 0;\n"
  "  }\n"
  "  let d = 2;\n"
  "  while (d * d <= n) {\n"
  "    if (n % d == 0) {\n"
  "      return 0;\n"
  "    }\n"
  "    d = d + 1;\n"
  "  }\n"
  "  return 1;\n"
  "}\n"
  "\n"
  "func count_primes(limit) {\n"
  "  let n = 2;\n"
  "  let count = 0;\n"
  "  while (n < limit) {\n"
  "    if (is_prime(n)) {\n"
  "      count = count + 1;\n"
  "    }\n"
  "    n = n + 1;\n"
  "  }\n"
  "  return count;\n"
  "}\n"
  "\n"
  "func sum_digits(n) {\n"
  "  let s = 0;\n"
  "  if (n < 0) {\n"
  "    n = -n;\n"
  "  }\n"
  "  while (n > 0) {\n"
  "    s = s + n % 10;\n"
  "    n = n / 10;\n"
  "  }\n"
  "  return s;\n"
  "}\n"
  "\n"
  "func collatz(n) {\n"
  "  let steps = 0;\n"
  "  while (n != 1) {\n"
  "    if (n % 2 == 0) {\n"
  "      n = n / 2;\n"
  "    } else {\n"
  "      n = 3 * n + 1;\n"
  "    }\n"
  "    steps = steps + 1;\n"
  "  }\n"
  "  return steps;\n"
  "}\n"
  "\n"
  "func ack(m, n) {\n"
  "  if (m == 0) {\n"
  "    return n + 1;\n"
  "  }\n"
  "  if (n == 0) {\n"
  "    return ack(m - 1, 1);\n"
  "  }\n"
  "  return ack(m - 1, ack(m, n - 1));\n"
  "}\n"
  "\n"
  "func triangle(n) {\n"
  "  let s = 0;\n"
  "  let i = 1;\n"
  "  while (i <= n) {\n"
  "    s = s + i;\n"
  "    i = i + 1;\n"
  "  }\n"
  "  return s;\n"
  "}\n"
  "\n"
  "func leibniz_terms(n) {\n"
  "  let acc = 0;\n"
  "  let i = 0;\n"
  "  while (i < n) {\n"
  "    let sign = 1;\n"
  "    if (i % 2 == 1) {\n"
  "      sign = -1;\n"
  "    }\n"
  "    acc = acc + sign * 1000000 / (2 * i + 1);\n"
  "    i = i + 1;\n"
  "  }\n"
  "  return acc;\n"
  "}\n"
  "\n"
  "let total = 0;\n"
  "let i = 0;\n"
  "while (i < 1000) {\n"
  "  if (i % 3 == 0 || i % 5 == 0) {\n"
  "    total = total + i;\n"
  "  }\n"
  "  i = i + 1;\n"
  "}\n"
  "print \"euler1\", total;\n"
  "print \"gcd\", gcd(1071, 462), gcd(270, 192);\n"
  "print \"fib\", fib(0), fib(1), fib(10), fib(18);\n"
  "print \"fact\", fact(1), fact(5), fact(10);\n"
  "print \"power\", power(2, 10), power(3, 7), power(5, 0);\n"
  "print \"primes\", count_primes(10), count_primes(100), count_primes(200);\n"
  "print \"digits\", sum_digits(0), sum_digits(98765), sum_digits(-12039);\n"
  "print \"collatz\", collatz(6), collatz(27), collatz(97);\n"
  "print \"ack\", ack(0, 0), ack(1, 2), ack(2, 3), ack(3, 3);\n"
  "print \"triangle\", triangle(10), triangle(100);\n"
  "print \"leibniz\", leibniz_terms(1000);\n"
  "let x = 0;\n"
  "let y = 0;\n"
  "while (x < 5) {\n"
  "  y = y + power(2, x);\n"
  "  x = x + 1;\n"
  "}\n"
  "print \"loopmix\", x, y, !0, !5, (3 < 4) && (5 > 4), (1 > 2) || (3 == 3);\n";

static char file_buffer[65536];

static const char *load_script(int argc, char **argv) {
  if (argc < 2) return default_script;
  FILE *f = fopen(argv[1], "r");
  if (f == 0) return default_script;
  int n = 0;
  int c;
  while (n < (int)sizeof(file_buffer) - 1) {
    c = fgetc(f);
    if (c == -1) break;
    file_buffer[n] = (char)c;
    n++;
  }
  file_buffer[n] = 0;
  fclose(f);
  return file_buffer;
}

int main(int argc, char **argv) {
  const char *src = load_script(argc, argv);
  const char *p = src;
  int lines = 1;
  while (*p) {
    if (*p == '\n') lines++;
    p++;
  }
  printf("interp script lines=%d\n", lines);
  int result = run_script(src);
  printf("interp done result=%d steps=%d vars=%d funcs=%d nodes=%d strings=%d\n",
         result, estate.steps, n_vars, n_funcs, n_nodes, n_strings);
  return result & 127;
}
