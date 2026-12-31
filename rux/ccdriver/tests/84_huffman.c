#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NSYM 257
#define MAXNODES 1024

typedef struct {
  int freq;
  int sym;
  int left;
  int right;
  int parent;
} Node;

static char *outbuf;
static size_t outlen, outcap;

static void emit_bit(int bit) {
  if (outlen == outcap) {
    outcap = outcap ? outcap * 2 : 64;
    outbuf = (char *)realloc(outbuf, outcap);
  }
  outbuf[outlen++] = (char)bit;
}

static int bitpos;

static int read_bit(const char *bits, size_t n) {
  if (bitpos >= (int)n) return 0;
  return bits[bitpos++];
}

typedef struct {
  const char *bits;
  size_t n;
  int pos;
} Reader;

static int rbit(Reader *r) {
  if (r->pos >= (int)r->n) return 0;
  return r->bits[r->pos++];
}

static int build_codes(const Node *nodes, int ni, int idx, char **table, int *lens, int depth, char *cur) {
  if (nodes[idx].sym >= 0) {
    cur[depth] = 0;
    table[nodes[idx].sym] = (char *)malloc((size_t)depth + 1);
    memcpy(table[nodes[idx].sym], cur, (size_t)depth + 1);
    lens[nodes[idx].sym] = depth;
    return 0;
  }
  cur[depth] = '0';
  build_codes(nodes, ni, nodes[idx].left, table, lens, depth + 1, cur);
  cur[depth] = '1';
  build_codes(nodes, ni, nodes[idx].right, table, lens, depth + 1, cur);
  return 0;
}

static int find_min(const Node *nodes, const int *used, int n, int skip) {
  int best = -1;
  for (int i = 0; i < n; i++) {
    if (!used[i] && i != skip) {
      if (best < 0 || nodes[i].freq < nodes[best].freq || (nodes[i].freq == nodes[best].freq && i < best)) best = i;
    }
  }
  return best;
}

static void encode_text(const char *text, int len, Node *nodes, int root, char **table, int *lens) {
  for (int i = 0; i < len; i++) {
    unsigned char c = (unsigned char)text[i];
    const char *code = table[c];
    int l = lens[c];
    for (int k = 0; k < l; k++) emit_bit(code[k] - '0');
  }
}

int main(void) {
  const char *text = "this is an example for huffman encoding; "
                     "huffman coding assigns variable length codes; "
                     "aaaaaaaaabbbbbbccccdddeefff";
  int len = (int)strlen(text);
  int freq[NSYM];
  memset(freq, 0, sizeof freq);
  for (int i = 0; i < len; i++) freq[(unsigned char)text[i]]++;
  Node nodes[MAXNODES];
  int used[MAXNODES];
  memset(used, 0, sizeof used);
  int n = 0;
  for (int i = 0; i < NSYM; i++) {
    if (freq[i]) {
      nodes[n].freq = freq[i];
      nodes[n].sym = i;
      nodes[n].left = nodes[n].right = nodes[n].parent = -1;
      n++;
    }
  }
  int leafn = n;
  while (1) {
    int a = find_min(nodes, used, n, -1);
    if (a < 0) break;
    used[a] = 1;
    int b = find_min(nodes, used, n, -1);
    if (b < 0) { used[a] = 0; break; }
    used[b] = 1;
    nodes[n].freq = nodes[a].freq + nodes[b].freq;
    nodes[n].sym = -1;
    nodes[n].left = a;
    nodes[n].right = b;
    nodes[n].parent = -1;
    nodes[a].parent = nodes[b].parent = n;
    n++;
  }
  int root = n - 1;
  char *table[NSYM];
  int lens[NSYM];
  memset(table, 0, sizeof table);
  memset(lens, 0, sizeof lens);
  char cur[64];
  build_codes(nodes, n, root, table, lens, 0, cur);
  outlen = outcap = 0;
  outbuf = NULL;
  encode_text(text, len, nodes, root, table, lens);
  printf("leaves=%d nodes=%d bits=%d\n", leafn, n, (int)outlen);
  unsigned long long hash = 1469598103934665603ULL;
  for (int i = 0; i < (int)outlen; i++) {
    hash ^= (unsigned long long)(unsigned char)outbuf[i];
    hash *= 1099511628211ULL;
  }
  printf("hash=%llx\n", hash);
  int idx = root;
  int decoded = 0;
  unsigned long long dhash = 1469598103934665603ULL;
  for (int i = 0; i < (int)outlen; i++) {
    idx = outbuf[i] ? nodes[idx].right : nodes[idx].left;
    if (nodes[idx].sym >= 0) {
      if (nodes[idx].sym != (unsigned char)text[decoded]) {
        printf("mismatch at %d\n", decoded);
        break;
      }
      dhash ^= (unsigned long long)nodes[idx].sym;
      dhash *= 1099511628211ULL;
      decoded++;
      idx = root;
    }
  }
  printf("decoded=%d ok=%d dhash=%llx\n", decoded, decoded == len, dhash);
  (void)read_bit;
  return 0;
}
