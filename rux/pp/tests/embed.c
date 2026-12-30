// OPTS:
// #embed forms: the bytes, prefix, suffix, if_empty, limit, <...>, a macro operand, __has_embed in #if
#define OPERAND "embed_abc.bin"
#define ANG <embed_angle.bin>
#define LIM 2
#define PRE 7, 8
unsigned char a[] = {
#embed "embed_abc.bin"
};
unsigned char b[] = {
#embed "embed_bytes.bin" prefix(1,) suffix(,9)
};
unsigned char c[] = {
#embed "embed_empty.bin" if_empty(7,)
};
unsigned char d[] = {
#embed "embed_bytes.bin" limit(LIM)
};
unsigned char e[] = {
#embed <embed_angle.bin>
};
unsigned char f[] = {
#embed OPERAND prefix(PRE) limit(LIM + 1)
};
unsigned char g[] = {
#embed ANG limit(0) if_empty(5)
};
x #embed "embed_abc.bin" y
#if 0
#embed "no_such_file.bin"
#endif
#if __has_embed("embed_abc.bin") == 1 && __has_embed(OPERAND) == 1
h1
#endif
#if __has_embed("embed_empty.bin") == 2 && __has_embed(<embed_angle.bin>) == 1
h2
#endif
#if __has_embed("embed_abc.bin" limit(0)) == 2 && __has_embed("no_such_file.bin") == 0
h3
#endif
#if __has_embed("embed_abc.bin" unknown) == 0 && __has_embed("embed_abc.bin" prefix(1) if_empty(2)) == 1
h4
#endif
#if __has_embed(ANG limit(LIM)) == 1
h5
#endif
