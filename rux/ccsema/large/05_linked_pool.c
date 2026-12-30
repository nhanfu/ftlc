int printf(const char *fmt, ...);

#define POOL_SIZE 128
#define NAME_MAX 12

typedef unsigned long usize;

enum NodeKind {
  NK_FREE = 0,
  NK_USED = 1,
  NK_PINNED = 2
};

struct Node {
  int key;
  int value;
  int tag;
  enum NodeKind kind;
  struct Node *next;
  struct Node *prev;
};

struct Pool {
  struct Node nodes[POOL_SIZE];
  int used;
  int free_head;
  int high_water;
  int alloc_count;
  int free_count;
};

struct List {
  struct Node *head;
  struct Node *tail;
  int size;
};

struct MapEntry {
  char name[NAME_MAX];
  int id;
  struct Node *node;
};

struct Map {
  struct MapEntry entries[32];
  int count;
};

static struct Pool pool;
static int trace_level = 0;

static void pool_init(struct Pool *p) {
  int i;
  for (i = 0; i < POOL_SIZE; i++) {
    p->nodes[i].key = 0;
    p->nodes[i].value = 0;
    p->nodes[i].tag = i;
    p->nodes[i].kind = NK_FREE;
    p->nodes[i].next = (struct Node *)0;
    p->nodes[i].prev = (struct Node *)0;
  }
  p->used = 0;
  p->free_head = 0;
  p->high_water = 0;
  p->alloc_count = 0;
  p->free_count = 0;
}

static struct Node *pool_alloc(struct Pool *p, int key, int value) {
  struct Node *n = (struct Node *)0;
  int i;
  for (i = 0; i < POOL_SIZE; i++) {
    int idx = (p->free_head + i) % POOL_SIZE;
    if (p->nodes[idx].kind == NK_FREE) {
      n = &p->nodes[idx];
      p->free_head = (idx + 1) % POOL_SIZE;
      break;
    }
  }
  if (n != (struct Node *)0) {
    n->key = key;
    n->value = value;
    n->kind = NK_USED;
    n->next = (struct Node *)0;
    n->prev = (struct Node *)0;
    p->used++;
    p->alloc_count++;
    if (p->used > p->high_water) {
      p->high_water = p->used;
    }
  }
  return n;
}

static int pool_free(struct Pool *p, struct Node *n) {
  if (n == (struct Node *)0 || n->kind == NK_FREE) {
    return 0;
  }
  n->kind = NK_FREE;
  n->key = 0;
  n->value = 0;
  n->next = (struct Node *)0;
  n->prev = (struct Node *)0;
  p->used--;
  p->free_count++;
  return 1;
}

static void list_init(struct List *l) {
  l->head = (struct Node *)0;
  l->tail = (struct Node *)0;
  l->size = 0;
}

static int list_push_front(struct List *l, struct Node *n) {
  if (n == (struct Node *)0) {
    return 0;
  }
  n->next = l->head;
  n->prev = (struct Node *)0;
  if (l->head != (struct Node *)0) {
    l->head->prev = n;
  } else {
    l->tail = n;
  }
  l->head = n;
  l->size++;
  return 1;
}

static int list_push_back(struct List *l, struct Node *n) {
  if (n == (struct Node *)0) {
    return 0;
  }
  n->next = (struct Node *)0;
  n->prev = l->tail;
  if (l->tail != (struct Node *)0) {
    l->tail->next = n;
  } else {
    l->head = n;
  }
  l->tail = n;
  l->size++;
  return 1;
}

static struct Node *list_pop_front(struct List *l) {
  struct Node *n = l->head;
  if (n != (struct Node *)0) {
    l->head = n->next;
    if (l->head != (struct Node *)0) {
      l->head->prev = (struct Node *)0;
    } else {
      l->tail = (struct Node *)0;
    }
    n->next = (struct Node *)0;
    n->prev = (struct Node *)0;
    l->size--;
  }
  return n;
}

static struct Node *list_pop_back(struct List *l) {
  struct Node *n = l->tail;
  if (n != (struct Node *)0) {
    l->tail = n->prev;
    if (l->tail != (struct Node *)0) {
      l->tail->next = (struct Node *)0;
    } else {
      l->head = (struct Node *)0;
    }
    n->next = (struct Node *)0;
    n->prev = (struct Node *)0;
    l->size--;
  }
  return n;
}

static int list_remove(struct List *l, struct Node *n) {
  if (n == (struct Node *)0) {
    return 0;
  }
  if (n->prev != (struct Node *)0) {
    n->prev->next = n->next;
  } else if (l->head == n) {
    l->head = n->next;
  } else {
    return 0;
  }
  if (n->next != (struct Node *)0) {
    n->next->prev = n->prev;
  } else if (l->tail == n) {
    l->tail = n->prev;
  } else {
    return 0;
  }
  n->next = (struct Node *)0;
  n->prev = (struct Node *)0;
  l->size--;
  return 1;
}

static int list_insert_after(struct List *l, struct Node *at, struct Node *n) {
  if (at == (struct Node *)0 || n == (struct Node *)0) {
    return 0;
  }
  n->prev = at;
  n->next = at->next;
  if (at->next != (struct Node *)0) {
    at->next->prev = n;
  } else {
    l->tail = n;
  }
  at->next = n;
  l->size++;
  return 1;
}

static struct Node *list_find(struct List *l, int key) {
  struct Node *n = l->head;
  while (n != (struct Node *)0) {
    if (n->key == key) {
      return n;
    }
    n = n->next;
  }
  return (struct Node *)0;
}

static void list_reverse(struct List *l) {
  struct Node *cur = l->head;
  struct Node *tmp = (struct Node *)0;
  l->tail = l->head;
  while (cur != (struct Node *)0) {
    struct Node *next = cur->next;
    cur->next = tmp;
    cur->prev = next;
    tmp = cur;
    cur = next;
  }
  l->head = tmp;
  if (l->head != (struct Node *)0) {
    l->head->prev = (struct Node *)0;
  }
}

static int list_checksum(struct List *l) {
  int h = 17;
  struct Node *n = l->head;
  int count = 0;
  while (n != (struct Node *)0) {
    h = h * 31 + n->key * 3 + n->value * 7 + n->tag;
    count++;
    if (count > POOL_SIZE) {
      return -999999;
    }
    n = n->next;
  }
  if (count != l->size) {
    return -888888;
  }
  n = l->tail;
  count = 0;
  while (n != (struct Node *)0) {
    h = h * 13 + n->key;
    count++;
    if (count > POOL_SIZE) {
      return -777777;
    }
    n = n->prev;
  }
  if (count != l->size) {
    return -666666;
  }
  return h;
}

static void list_print(const char *label, struct List *l) {
  struct Node *n = l->head;
  printf("%s(size=%d):", label, l->size);
  while (n != (struct Node *)0) {
    printf(" %d:%d", n->key, n->value);
    n = n->next;
  }
  printf("\n");
}

static int has_cycle(struct List *l) {
  struct Node *slow = l->head;
  struct Node *fast = l->head;
  while (fast != (struct Node *)0 && fast->next != (struct Node *)0) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      return 1;
    }
  }
  return 0;
}

static struct Node *merge_sorted(struct Node *a, struct Node *b) {
  struct Node dummy;
  struct Node *tail = &dummy;
  dummy.next = (struct Node *)0;
  while (a != (struct Node *)0 && b != (struct Node *)0) {
    if (a->key <= b->key) {
      tail->next = a;
      a->prev = tail;
      a = a->next;
    } else {
      tail->next = b;
      b->prev = tail;
      b = b->next;
    }
    tail = tail->next;
  }
  if (a != (struct Node *)0) {
    tail->next = a;
    a->prev = tail;
  } else if (b != (struct Node *)0) {
    tail->next = b;
    b->prev = tail;
  }
  return dummy.next;
}

static struct Node *merge_sort_nodes(struct Node *head) {
  struct Node *slow;
  struct Node *fast;
  struct Node *a;
  struct Node *b;
  if (head == (struct Node *)0 || head->next == (struct Node *)0) {
    return head;
  }
  slow = head;
  fast = head->next;
  while (fast != (struct Node *)0 && fast->next != (struct Node *)0) {
    slow = slow->next;
    fast = fast->next->next;
  }
  a = head;
  b = slow->next;
  slow->next = (struct Node *)0;
  if (b != (struct Node *)0) {
    b->prev = (struct Node *)0;
  }
  a = merge_sort_nodes(a);
  b = merge_sort_nodes(b);
  return merge_sorted(a, b);
}

static void list_merge_sort(struct List *l) {
  struct Node *n;
  l->head = merge_sort_nodes(l->head);
  if (l->head != (struct Node *)0) {
    l->head->prev = (struct Node *)0;
  }
  l->tail = (struct Node *)0;
  n = l->head;
  while (n != (struct Node *)0) {
    if (n->next == (struct Node *)0) {
      l->tail = n;
    }
    n = n->next;
  }
}

static unsigned long slen(const char *s) {
  unsigned long n = 0;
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

static void scpy(char *d, const char *s) {
  while ((*d++ = *s++) != '\0') {
    ;
  }
}

static void map_init(struct Map *m) {
  int i;
  for (i = 0; i < 32; i++) {
    m->entries[i].name[0] = '\0';
    m->entries[i].id = 0;
    m->entries[i].node = (struct Node *)0;
  }
  m->count = 0;
}

static int map_put(struct Map *m, const char *name, struct Node *node) {
  int i;
  for (i = 0; i < m->count; i++) {
    if (scmp(m->entries[i].name, name) == 0) {
      m->entries[i].node = node;
      m->entries[i].id = node != (struct Node *)0 ? node->key : -1;
      return 0;
    }
  }
  if (m->count >= 32) {
    return -1;
  }
  scpy(m->entries[m->count].name, name);
  m->entries[m->count].node = node;
  m->entries[m->count].id = node != (struct Node *)0 ? node->key : -1;
  m->count++;
  return 1;
}

static struct Node *map_get(struct Map *m, const char *name) {
  int i;
  for (i = 0; i < m->count; i++) {
    if (scmp(m->entries[i].name, name) == 0) {
      return m->entries[i].node;
    }
  }
  return (struct Node *)0;
}

static int map_remove(struct Map *m, const char *name) {
  int i;
  for (i = 0; i < m->count; i++) {
    if (scmp(m->entries[i].name, name) == 0) {
      int j;
      for (j = i + 1; j < m->count; j++) {
        m->entries[j - 1] = m->entries[j];
      }
      m->count--;
      return 1;
    }
  }
  return 0;
}

struct Stack {
  int data[64];
  int top;
};

static void stack_init(struct Stack *s) {
  s->top = 0;
}

static int stack_push(struct Stack *s, int v) {
  if (s->top >= 64) {
    return 0;
  }
  s->data[s->top++] = v;
  return 1;
}

static int stack_pop(struct Stack *s, int *out) {
  if (s->top <= 0) {
    return 0;
  }
  *out = s->data[--s->top];
  return 1;
}

static int test_list_basic(void) {
  struct List l;
  int total = 0;
  int i;
  list_init(&l);
  for (i = 0; i < 20; i++) {
    struct Node *n = pool_alloc(&pool, i * 3 % 17, i * i);
    if (n != (struct Node *)0) {
      n->value += trace_level;
      if (i % 2 == 0) {
        list_push_back(&l, n);
      } else {
        list_push_front(&l, n);
      }
    }
  }
  list_print("basic", &l);
  total += list_checksum(&l);
  {
    struct Node *f = list_find(&l, 6);
    if (f != (struct Node *)0) {
      total += f->value * 3;
      list_remove(&l, f);
      pool_free(&pool, f);
    }
  }
  {
    struct Node *p = list_pop_front(&l);
    if (p != (struct Node *)0) {
      total += p->value;
      pool_free(&pool, p);
    }
    p = list_pop_back(&l);
    if (p != (struct Node *)0) {
      total += p->value * 5;
      pool_free(&pool, p);
    }
  }
  list_reverse(&l);
  list_print("reversed", &l);
  total += list_checksum(&l);
  list_merge_sort(&l);
  list_print("sorted", &l);
  total += list_checksum(&l);
  total += has_cycle(&l) * 1000;
  total += l.size * 17 + pool.used * 19;
  return total;
}

static int test_map_and_pool(void) {
  struct Map m;
  struct List l;
  int total = 0;
  int i;
  const char *names[8];
  names[0] = "one";
  names[1] = "two";
  names[2] = "three";
  names[3] = "four";
  names[4] = "five";
  names[5] = "six";
  names[6] = "seven";
  names[7] = "eight";
  map_init(&m);
  list_init(&l);
  for (i = 0; i < 8; i++) {
    struct Node *n = pool_alloc(&pool, i + 1, i * 11);
    map_put(&m, names[i], n);
    list_push_back(&l, n);
  }
  for (i = 0; i < 8; i++) {
    struct Node *n = map_get(&m, names[i]);
    if (n != (struct Node *)0) {
      total += n->key * 3 + n->value;
    } else {
      total += 1000;
    }
  }
  map_put(&m, "three", pool_alloc(&pool, 33, 333));
  total += map_get(&m, "three")->value;
  total += map_remove(&m, "five");
  total += map_remove(&m, "none");
  for (i = 0; i < m.count; i++) {
    total += (int)slen(m.entries[i].name) * 3 + m.entries[i].id;
  }
  total += m.count * 100 + list_checksum(&l);
  while (l.head != (struct Node *)0) {
    struct Node *n = list_pop_front(&l);
    pool_free(&pool, n);
  }
  total += pool.used * 1000 + pool.alloc_count * 7 + pool.free_count * 11;
  return total;
}

static int test_stack_queue(void) {
  struct Stack st;
  int q[64];
  int qh = 0;
  int qt = 0;
  int total = 0;
  int i;
  stack_init(&st);
  for (i = 0; i < 40; i++) {
    stack_push(&st, i * 5 % 23);
    q[qt++] = i * 7 % 31;
  }
  for (i = 0; i < 20; i++) {
    int v = 0;
    if (stack_pop(&st, &v)) {
      total += v * 3;
    }
    total += q[qh++] * 5;
  }
  for (i = 0; i < 20; i++) {
    stack_push(&st, i);
  }
  while (st.top > 0) {
    int v = 0;
    stack_pop(&st, &v);
    total += v * 2;
  }
  while (qh < qt) {
    total += q[qh++] * 7;
  }
  total += st.top * 100 + qh * 13 + qt * 17;
  return total;
}

static int test_node_sort(void) {
  struct List l;
  struct List fixed;
  int total = 0;
  int i;
  int keys[24];
  struct Node *nodes[24];
  list_init(&l);
  for (i = 0; i < 24; i++) {
    keys[i] = (i * 37 + 11) % 101;
    nodes[i] = pool_alloc(&pool, keys[i], i);
    list_push_back(&l, nodes[i]);
  }
  list_merge_sort(&l);
  total += list_checksum(&l);
  list_init(&fixed);
  for (i = 0; i < 24; i++) {
    struct Node *n = list_find(&l, keys[i]);
    if (n != (struct Node *)0 && n->prev == (struct Node *)0) {
      total += i;
    }
  }
  for (i = 0; i < 24; i++) {
    if (keys[i] % 5 == 0) {
      list_remove(&l, nodes[i]);
    }
  }
  list_reverse(&l);
  total += list_checksum(&l);
  while (l.head != (struct Node *)0) {
    struct Node *n = list_pop_front(&l);
    pool_free(&pool, n);
  }
  total += pool.used * 9;
  return total;
}

int main(void) {
  int a;
  int b;
  int c;
  int d;
  pool_init(&pool);
  a = test_list_basic();
  b = test_map_and_pool();
  c = test_stack_queue();
  d = test_node_sort();
  printf("a=%d b=%d c=%d d=%d\n", a, b, c, d);
  printf("pool used=%d hw=%d alloc=%d free=%d\n", pool.used, pool.high_water, pool.alloc_count, pool.free_count);
  printf("total=%d\n", a + b + c + d);
  return (a + b + c + d) & 255;
}
