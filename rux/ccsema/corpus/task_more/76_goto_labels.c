int main(void) { int i = 0, s = 0; loop: if (i >= 3) goto done; s += i; i++; goto loop; done: goto end; end: return s; }
