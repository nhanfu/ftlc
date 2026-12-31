#include <stdio.h>
#include <stdlib.h>

struct cnode {
  int val;
  int idx;
  struct cnode *next;
};

static int cmp_node(const void *a, const void *b) {
  const struct cnode *x = (const struct cnode *)a;
  const struct cnode *y = (const struct cnode *)b;
  return x->val - y->val;
}

static struct cnode *merge_lists(struct cnode *a, struct cnode *b) {
  struct cnode head;
  struct cnode *tail = &head;
  head.next = 0;
  while (a && b) {
    if (a->val <= b->val) {
      tail->next = a;
      a = a->next;
    } else {
      tail->next = b;
      b = b->next;
    }
    tail = tail->next;
  }
  tail->next = a ? a : b;
  return head.next;
}

static struct cnode *sort_list(struct cnode *head) {
  if (!head || !head->next) return head;
  struct cnode *slow = head;
  struct cnode *fast = head->next;
  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
  }
  struct cnode *right = slow->next;
  slow->next = 0;
  return merge_lists(sort_list(head), sort_list(right));
}

static struct cnode *reverse_list(struct cnode *p) {
  struct cnode *prev = 0;
  while (p) {
    struct cnode *next = p->next;
    p->next = prev;
    prev = p;
    p = next;
  }
  return prev;
}

static struct cnode *find_list(struct cnode *p, int want) {
  for (; p; p = p->next)
    if (p->val == want) return p;
  return 0;
}

#define MN 16
static int ma[MN * MN];
static int mb[MN * MN];
static int mc[MN * MN];

static void matrix_init(int seed) {
  for (int i = 0; i < MN * MN; ++i) {
    seed = seed * 1103515245 + 12345;
    ma[i] = (seed >> 8) & 0xff;
    seed = seed * 1103515245 + 12345;
    mb[i] = (seed >> 8) & 0xff;
    mc[i] = 0;
  }
}

static int matrix_mul(void) {
  int sum = 0;
  for (int i = 0; i < MN; ++i) {
    for (int j = 0; j < MN; ++j) {
      int acc = 0;
      for (int k = 0; k < MN; ++k)
        acc += ma[i * MN + k] * mb[k * MN + j];
      mc[i * MN + j] = acc;
      sum += acc % 251;
    }
  }
  return sum;
}

static int state_machine(const char *s, int *err) {
  int state = 0;
  int count = 0;
  for (; *s; ++s) {
    char c = *s;
    switch (state) {
      case 0:
        if (c == 'a' || c == 'b') state = 1;
        else if (c == ' ') state = 0;
        else { *err = *err + 1; state = 4; }
        break;
      case 1:
        if (c == 'c') state = 2;
        else if (c == 'a' || c == 'b') state = 1;
        else if (c == ' ') { state = 0; count++; }
        else { *err = *err + 1; state = 4; }
        break;
      case 2:
        if (c == 'd') state = 3;
        else if (c == 'a' || c == 'b') state = 1;
        else { *err = *err + 1; state = 4; }
        break;
      case 3:
        if (c == ' ') { state = 0; count++; }
        else { *err = *err + 1; state = 4; }
        break;
      default:
        if (c == ' ') state = 0;
        break;
    }
  }
  if (state == 3) count++;
  return count;
}

static unsigned short crc16(const unsigned char *p, int n) {
  unsigned short crc = 0;
  for (int i = 0; i < n; ++i) {
    crc = (unsigned short)(crc ^ ((unsigned short)p[i] << 8));
    for (int b = 0; b < 8; ++b) {
      if (crc & 0x8000) crc = (unsigned short)((crc << 1) ^ 0x1021);
      else crc = (unsigned short)(crc << 1);
    }
  }
  return crc;
}

static int list_iter(int seed, int *sorted_sum) {
  struct cnode *head = 0;
  int n = 32;
  for (int i = 0; i < n; ++i) {
    struct cnode *p = (struct cnode *)malloc(sizeof(struct cnode));
    if (!p) return -1;
    seed = seed * 1103515245 + 12345;
    p->val = (seed >> 12) & 0xffff;
    p->idx = i;
    p->next = head;
    head = p;
  }
  head = sort_list(head);
  int sum = 0;
  int prev = -1;
  for (struct cnode *p = head; p; p = p->next) {
    if (p->val < prev) sum += 100000;
    prev = p->val;
    sum += p->val + p->idx;
  }
  struct cnode *hit = find_list(head, (seed >> 12) & 0xffff);
  if (hit) sum += hit->idx;
  head = reverse_list(head);
  *sorted_sum = sum;
  while (head) {
    struct cnode *next = head->next;
    free(head);
    head = next;
  }
  return 0;
}

static int qsort_check(int seed) {
  struct cnode v[24];
  for (int i = 0; i < 24; ++i) {
    seed = seed * 1103515245 + 12345;
    v[i].val = (seed >> 16) & 0xff;
    v[i].idx = i;
    v[i].next = 0;
  }
  qsort(v, 24, sizeof v[0], cmp_node);
  int sum = 0;
  for (int i = 0; i < 24; ++i) sum = sum * 3 + v[i].val + v[i].idx;
  return sum & 0x7fffffff;
}

int main(void) {
  int seed = 0x1234567;
  int total = 0;
  int errors = 0;
  const char *stream = "ab abcd ab ab abcd abcd ab ab abcd ab abcd ab ";
  for (int iter = 0; iter < 60; ++iter) {
    int lsum = 0;
    if (list_iter(seed + iter, &lsum) != 0) errors++;
    matrix_init(seed + iter * 17);
    int msum = matrix_mul();
    int scount = state_machine(stream, &errors);
    unsigned char buf[128];
    for (int i = 0; i < 128; ++i) buf[i] = (unsigned char)((iter * 31 + i * 17) & 255);
    unsigned short crc = crc16(buf, 128);
    int qsum = qsort_check(seed + iter * 3);
    total = (total + lsum + msum + scount + crc + qsum) & 0x7fffffff;
    seed = total ^ (seed + 0x9e3779b9);
  }
  printf("coremark-like %d errors=%d\n", total, errors);
  return errors ? 1 : 0;
}
