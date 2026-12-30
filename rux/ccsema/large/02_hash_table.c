int printf(const char *fmt, ...);
int putchar(int c);

typedef unsigned long usize;
typedef unsigned int uint;

static usize slen(const char *s) {
  usize n = 0;
  while (s[n] != '\0') {
    n++;
  }
  return n;
}

static int scmp(const char *a, const char *b) {
  while (*a != '\0' && *a == *b) {
    a++;
    b++;
  }
  return (unsigned char)*a - (unsigned char)*b;
}

static char *scpy(char *d, const char *s) {
  char *p = d;
  while ((*p++ = *s++) != '\0') {
    ;
  }
  return d;
}

static uint hash_str(const char *s) {
  uint h = 2166136261u;
  while (*s != '\0') {
    h = h ^ (unsigned char)*s;
    h = h * 16777619u;
    s++;
  }
  return h;
}

static uint hash_str2(const char *s) {
  uint h = 5381;
  while (*s != '\0') {
    h = (h << 5) + h + (unsigned char)*s;
    s++;
  }
  return h;
}

static uint hash_int(uint x) {
  x = ((x >> 16) ^ x) * 0x45d9f3bu;
  x = ((x >> 16) ^ x) * 0x45d9f3bu;
  x = (x >> 16) ^ x;
  return x;
}

#define TABLE_CAP 64
#define POOL_MAX 256
#define KEY_MAX 24

enum SlotState {
  SLOT_EMPTY = 0,
  SLOT_USED = 1,
  SLOT_DELETED = 2
};

struct Entry {
  char key[KEY_MAX];
  int value;
  uint hash;
  enum SlotState state;
};

struct Node {
  int key;
  int value;
  struct Node *next;
};

struct Table {
  struct Entry entries[TABLE_CAP];
  int used;
  int deleted;
  int collisions;
};

static struct Node pool[POOL_MAX];
static int pool_used = 0;
static struct Node *chain_buckets[32];
static struct Table tables[2];
static int table_which = 0;

static void table_init(struct Table *t) {
  int i;
  for (i = 0; i < TABLE_CAP; i++) {
    t->entries[i].state = SLOT_EMPTY;
    t->entries[i].value = 0;
    t->entries[i].hash = 0;
    t->entries[i].key[0] = '\0';
  }
  t->used = 0;
  t->deleted = 0;
  t->collisions = 0;
}

static int table_put(struct Table *t, const char *key, int value) {
  uint h = hash_str(key);
  int idx = (int)(h % TABLE_CAP);
  int start = idx;
  int first_del = -1;
  int probes = 0;
  while (1) {
    struct Entry *e = &t->entries[idx];
    if (e->state == SLOT_EMPTY) {
      int target = first_del >= 0 ? first_del : idx;
      struct Entry *slot = &t->entries[target];
      if (first_del >= 0) {
        t->deleted--;
      }
      slot->hash = h;
      slot->value = value;
      slot->state = SLOT_USED;
      {
        usize k = 0;
        while (key[k] != '\0' && k + 1 < KEY_MAX) {
          slot->key[k] = key[k];
          k++;
        }
        slot->key[k] = '\0';
      }
      t->used++;
      if (probes > 0) {
        t->collisions += probes;
      }
      return 1;
    }
    if (e->state == SLOT_USED && e->hash == h && scmp(e->key, key) == 0) {
      e->value = value;
      return 0;
    }
    if (e->state == SLOT_DELETED && first_del < 0) {
      first_del = idx;
    }
    idx = (idx + 1) % TABLE_CAP;
    probes++;
    if (idx == start) {
      break;
    }
  }
  return -1;
}

static int table_get(struct Table *t, const char *key, int *out) {
  uint h = hash_str(key);
  int idx = (int)(h % TABLE_CAP);
  int start = idx;
  while (1) {
    struct Entry *e = &t->entries[idx];
    if (e->state == SLOT_EMPTY) {
      return 0;
    }
    if (e->state == SLOT_USED && e->hash == h && scmp(e->key, key) == 0) {
      *out = e->value;
      return 1;
    }
    idx = (idx + 1) % TABLE_CAP;
    if (idx == start) {
      break;
    }
  }
  return 0;
}

static int table_del(struct Table *t, const char *key) {
  uint h = hash_str(key);
  int idx = (int)(h % TABLE_CAP);
  int start = idx;
  while (1) {
    struct Entry *e = &t->entries[idx];
    if (e->state == SLOT_EMPTY) {
      return 0;
    }
    if (e->state == SLOT_USED && e->hash == h && scmp(e->key, key) == 0) {
      e->state = SLOT_DELETED;
      t->used--;
      t->deleted++;
      return 1;
    }
    idx = (idx + 1) % TABLE_CAP;
    if (idx == start) {
      break;
    }
  }
  return 0;
}

static struct Node *pool_alloc(int key, int value) {
  struct Node *n;
  if (pool_used >= POOL_MAX) {
    return (struct Node *)0;
  }
  n = &pool[pool_used++];
  n->key = key;
  n->value = value;
  n->next = (struct Node *)0;
  return n;
}

static void chain_init(void) {
  int i;
  for (i = 0; i < 32; i++) {
    chain_buckets[i] = (struct Node *)0;
  }
}

static int chain_put(int key, int value) {
  int b = (int)(hash_int((uint)key) % 32);
  struct Node *n = chain_buckets[b];
  while (n != (struct Node *)0) {
    if (n->key == key) {
      n->value += value;
      return n->value;
    }
    n = n->next;
  }
  n = pool_alloc(key, value);
  if (n == (struct Node *)0) {
    return -1;
  }
  n->next = chain_buckets[b];
  chain_buckets[b] = n;
  return value;
}

static int chain_get(int key) {
  int b = (int)(hash_int((uint)key) % 32);
  struct Node *n = chain_buckets[b];
  while (n != (struct Node *)0) {
    if (n->key == key) {
      return n->value;
    }
    n = n->next;
  }
  return -999999;
}

static int chain_del(int key) {
  int b = (int)(hash_int((uint)key) % 32);
  struct Node **link = &chain_buckets[b];
  while (*link != (struct Node *)0) {
    struct Node *n = *link;
    if (n->key == key) {
      *link = n->next;
      return 1;
    }
    link = &n->next;
  }
  return 0;
}

static int chain_count(void) {
  int count = 0;
  int i;
  for (i = 0; i < 32; i++) {
    struct Node *n = chain_buckets[i];
    while (n != (struct Node *)0) {
      count++;
      n = n->next;
    }
  }
  return count;
}

/* a tiny bitfield and union stress */
struct Flags {
  unsigned int a : 3;
  unsigned int b : 5;
  unsigned int c : 8;
  unsigned int d : 1;
};

union U32 {
  unsigned int u;
  unsigned char bytes[4];
};

static int flags_roundtrip(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
  struct Flags f;
  f.a = a;
  f.b = b;
  f.c = c;
  f.d = d;
  return (int)(f.a + f.b * 10 + f.c * 100 + f.d * 1000);
}

static int union_sum(unsigned int x) {
  union U32 u;
  u.u = x;
  return (int)u.bytes[0] + (int)u.bytes[1] * 3 + (int)u.bytes[2] * 5 + (int)u.bytes[3] * 7;
}

struct Pair {
  int first;
  int second;
};

static struct Pair pair_make(int a, int b) {
  struct Pair p;
  p.first = a;
  p.second = b;
  return p;
}

static int pair_sum(struct Pair p) {
  return p.first * 2 + p.second * 3;
}

static struct Pair pair_swap(struct Pair p) {
  struct Pair q;
  q.first = p.second;
  q.second = p.first;
  return q;
}

static int apply_fn(int (*fn)(int, int), int a, int b) {
  return fn(a, b);
}

static int add_fn(int a, int b) {
  return a + b;
}

static int mul_fn(int a, int b) {
  return a * b;
}

static int sub_fn(int a, int b) {
  return a - b;
}

static int test_words(void) {
  const char *keys[10];
  int vals[10];
  int i;
  int total = 0;
  struct Table *t = &tables[table_which];
  keys[0] = "alpha";
  vals[0] = 11;
  keys[1] = "beta";
  vals[1] = 22;
  keys[2] = "gamma";
  vals[2] = 33;
  keys[3] = "delta";
  vals[3] = 44;
  keys[4] = "epsilon";
  vals[4] = 55;
  keys[5] = "zeta";
  vals[5] = 66;
  keys[6] = "eta";
  vals[6] = 77;
  keys[7] = "theta";
  vals[7] = 88;
  keys[8] = "iota";
  vals[8] = 99;
  keys[9] = "kappa";
  vals[9] = 110;
  table_init(t);
  for (i = 0; i < 10; i++) {
    int r = table_put(t, keys[i], vals[i]);
    total += r;
  }
  for (i = 0; i < 10; i++) {
    int v = 0;
    if (table_get(t, keys[i], &v)) {
      total += v;
    }
  }
  total += table_del(t, "gamma");
  total += table_del(t, "not-there");
  {
    int v = -1;
    total += table_get(t, "gamma", &v);
    total += v + 300;
  }
  table_put(t, "gamma", 333);
  {
    int v = 0;
    table_get(t, "gamma", &v);
    total += v;
  }
  total += t->used * 7 + t->deleted * 13 + t->collisions;
  for (i = 0; i < 10; i++) {
    printf("%s=%u\n", keys[i], hash_str(keys[i]) % 97u);
  }
  return total;
}

static int test_ints(void) {
  int i;
  int total = 0;
  chain_init();
  pool_used = 0;
  for (i = 0; i < 80; i++) {
    int v = chain_put(i * 7 % 53, i);
    if (v < 0) {
      total += 1000;
    }
  }
  for (i = 0; i < 60; i++) {
    int v = chain_get(i * 3 % 53);
    if (v != -999999) {
      total += v;
    }
  }
  total += chain_count() * 17;
  for (i = 0; i < 53; i += 3) {
    if (chain_del(i)) {
      total += i;
    }
  }
  total += chain_count() * 31;
  total += pool_used * 5;
  return total;
}

static int test_chain_buckets(void) {
  int i;
  int total = 0;
  for (i = 0; i < 32; i++) {
    int count = 0;
    struct Node *n = chain_buckets[i];
    while (n != (struct Node *)0) {
      total += n->key * 3 + n->value * 5;
      count++;
      n = n->next;
    }
    if (count > 1) {
      total += count * 100;
    }
  }
  return total;
}

static int test_hash_functions(void) {
  int total = 0;
  int i;
  const char *samples[4];
  samples[0] = "";
  samples[1] = "a";
  samples[2] = "hello world";
  samples[3] = "The quick brown fox jumps over the lazy dog";
  for (i = 0; i < 4; i++) {
    total += (int)(hash_str(samples[i]) % 1000u);
    total += (int)(hash_str2(samples[i]) % 1000u);
    total += (int)slen(samples[i]);
  }
  for (i = 0; i < 100; i++) {
    total += (int)(hash_int((uint)i) % 97u);
  }
  return total;
}

static int test_misc(void) {
  int total = 0;
  struct Pair p = pair_make(7, 11);
  struct Pair q = pair_swap(p);
  struct Pair arr[4];
  int i;
  total += pair_sum(p);
  total += pair_sum(q);
  total += pair_sum(pair_make(3, 5));
  total += apply_fn(add_fn, 4, 9);
  total += apply_fn(mul_fn, 4, 9);
  total += apply_fn(sub_fn, 4, 9);
  for (i = 0; i < 4; i++) {
    arr[i] = pair_make(i, i * i);
  }
  for (i = 0; i < 4; i++) {
    total += pair_sum(arr[i]);
  }
  total += flags_roundtrip(5, 17, 200, 1);
  total += flags_roundtrip(7, 31, 255, 0);
  total += union_sum(0x12345678u);
  total += scmp("abc", "abd");
  {
    char buf[32];
    scpy(buf, "copy");
    total += (int)slen(buf);
  }
  return total;
}

int main(void) {
  int a = test_words();
  int b = test_ints();
  int c = test_chain_buckets();
  int d = test_hash_functions();
  int e = test_misc();
  printf("words=%d ints=%d chain=%d hash=%d misc=%d\n", a, b, c, d, e);
  printf("total=%d\n", a + b + c + d + e);
  table_which = 1;
  {
    int r = test_words();
    printf("second=%d\n", r);
  }
  return (a + b + c + d + e) & 255;
}
