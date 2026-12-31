#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NBUCK 31

typedef struct Entry {
  char *key;
  int val;
  struct Entry *next;
} Entry;

typedef struct {
  Entry *b[NBUCK];
  int size;
} Map;

static unsigned hash_str(const char *s) {
  unsigned h = 5381;
  while (*s) h = h * 33u + (unsigned char)*s++;
  return h;
}

static char *dup_str(const char *s) {
  size_t n = strlen(s) + 1;
  char *p = (char *)malloc(n);
  if (p) memcpy(p, s, n);
  return p;
}

static void map_put(Map *m, const char *key, int val) {
  unsigned h = hash_str(key) % NBUCK;
  for (Entry *e = m->b[h]; e; e = e->next) {
    if (!strcmp(e->key, key)) { e->val += val; return; }
  }
  Entry *e = (Entry *)malloc(sizeof(Entry));
  e->key = dup_str(key);
  e->val = val;
  e->next = m->b[h];
  m->b[h] = e;
  m->size++;
}

static int map_get(const Map *m, const char *key, int dflt) {
  unsigned h = hash_str(key) % NBUCK;
  for (Entry *e = m->b[h]; e; e = e->next) {
    if (!strcmp(e->key, key)) return e->val;
  }
  return dflt;
}

static int map_del(Map *m, const char *key) {
  unsigned h = hash_str(key) % NBUCK;
  Entry **pp = &m->b[h];
  while (*pp) {
    Entry *e = *pp;
    if (!strcmp(e->key, key)) {
      *pp = e->next;
      free(e->key);
      free(e);
      m->size--;
      return 1;
    }
    pp = &e->next;
  }
  return 0;
}

static void map_free(Map *m) {
  for (int i = 0; i < NBUCK; i++) {
    Entry *e = m->b[i];
    while (e) {
      Entry *n = e->next;
      free(e->key);
      free(e);
      e = n;
    }
    m->b[i] = NULL;
  }
  m->size = 0;
}

int main(void) {
  Map m;
  memset(&m, 0, sizeof m);
  const char *words[] = {
    "the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog",
    "the", "fox", "and", "the", "dog", "quick", "quick", "brown"
  };
  for (int i = 0; i < 17; i++) map_put(&m, words[i], 1);
  printf("size=%d the=%d quick=%d fox=%d none=%d\n", m.size, map_get(&m, "the", 0),
         map_get(&m, "quick", 0), map_get(&m, "fox", 0), map_get(&m, "cat", -1));
  printf("del=%d %d size=%d\n", map_del(&m, "the"), map_del(&m, "the"), m.size);
  char key[32];
  for (int i = 0; i < 200; i++) {
    snprintf(key, sizeof key, "k%d", i % 37);
    map_put(&m, key, i);
  }
  long sum = 0;
  for (int i = 0; i < 37; i++) {
    snprintf(key, sizeof key, "k%d", i);
    sum += map_get(&m, key, 0);
  }
  printf("size2=%d sum=%ld\n", m.size, sum);
  map_free(&m);
  printf("empty=%d\n", m.size);
  return 0;
}
