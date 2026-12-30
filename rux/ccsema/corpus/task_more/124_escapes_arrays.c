int main(void) {
  char a[] = "a\tb\nc\a\b\f\v\\\'\"\?";
  char b[] = "\x41\x42\101\102";
  char c[] = "hello" " " "world" "!";
  char d[] = "x" "\x30" "y";
  char e = '\x5a';
  char f = '\101';
  char g = '\0';
  char h = '\?';
  return (int)sizeof(a) + (int)sizeof(b) * 2 + (int)sizeof(c) * 3 + (int)sizeof(d) * 5 + a[1] + b[0] + c[5] + d[1] + e + f + g + h;
}
