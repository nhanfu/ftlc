#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static int b64_val(int c) {
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= 'a' && c <= 'z') return c - 'a' + 26;
  if (c >= '0' && c <= '9') return c - '0' + 52;
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

static int b64_encode(const unsigned char *in, int n, char *out) {
  int o = 0;
  for (int i = 0; i < n; i += 3) {
    unsigned v = (unsigned)in[i] << 16;
    if (i + 1 < n) v |= (unsigned)in[i + 1] << 8;
    if (i + 2 < n) v |= (unsigned)in[i + 2];
    out[o++] = B64[(v >> 18) & 63];
    out[o++] = B64[(v >> 12) & 63];
    out[o++] = (i + 1 < n) ? B64[(v >> 6) & 63] : '=';
    out[o++] = (i + 2 < n) ? B64[v & 63] : '=';
  }
  out[o] = 0;
  return o;
}

static int b64_decode(const char *in, unsigned char *out) {
  int n = (int)strlen(in), o = 0;
  if (n % 4) return -1;
  for (int i = 0; i < n; i += 4) {
    int a = b64_val((unsigned char)in[i]);
    int b = b64_val((unsigned char)in[i + 1]);
    int c = in[i + 2] == '=' ? -2 : b64_val((unsigned char)in[i + 2]);
    int d = in[i + 3] == '=' ? -2 : b64_val((unsigned char)in[i + 3]);
    if (a < 0 || b < 0 || c == -1 || d == -1) return -1;
    unsigned v = (unsigned)a << 18 | (unsigned)b << 12;
    if (c >= 0) v |= (unsigned)c << 6;
    if (d >= 0) v |= (unsigned)d;
    out[o++] = (unsigned char)(v >> 16);
    if (c >= 0) out[o++] = (unsigned char)(v >> 8);
    if (d >= 0) out[o++] = (unsigned char)v;
  }
  return o;
}

static uint32_t crc_table[256];

static void crc_init(void) {
  for (uint32_t i = 0; i < 256; i++) {
    uint32_t c = i;
    for (int k = 0; k < 8; k++) c = (c & 1) ? 0xedb88320u ^ (c >> 1) : c >> 1;
    crc_table[i] = c;
  }
}

static uint32_t crc32(const unsigned char *p, size_t n) {
  uint32_t c = 0xffffffffu;
  for (size_t i = 0; i < n; i++) c = crc_table[(c ^ p[i]) & 0xff] ^ (c >> 8);
  return c ^ 0xffffffffu;
}

int main(void) {
  const char *samples[] = {"", "f", "fo", "foo", "foob", "fooba", "foobar",
                           "Man is distinguished, not only by his reason"};
  crc_init();
  for (int i = 0; i < 8; i++) {
    char enc[256];
    unsigned char dec[256];
    int n = (int)strlen(samples[i]);
    int en = b64_encode((const unsigned char *)samples[i], n, enc);
    int dn = b64_decode(enc, dec);
    int ok = dn == n && memcmp(dec, samples[i], (size_t)n) == 0;
    printf("%d %s %d %d %08x\n", i, enc, en, ok, (unsigned)crc32((const unsigned char *)samples[i], (size_t)n));
  }
  const char *bad[] = {"a", "!!!!", "ab=c", "ab=="};
  for (int i = 0; i < 4; i++) {
    unsigned char tmp[16];
    printf("bad%d=%d\n", i, b64_decode(bad[i], tmp));
  }
  return 0;
}
