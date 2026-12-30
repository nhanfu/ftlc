int main(void) { int x = 0x12345678; long l = x; short s = (short)x; char c = (char)x; unsigned char u = (unsigned char)x; return (int)(short)(char)l + s + c + u + (int)(unsigned long)x; }
