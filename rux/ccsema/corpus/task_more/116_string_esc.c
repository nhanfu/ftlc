int main(void) { char *s = "a\tb\n\0x"; return s[1] + s[2] + s[5]; }
