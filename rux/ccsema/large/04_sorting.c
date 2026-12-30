int printf(const char *fmt, ...);

static unsigned long slen(const char *s) {
  unsigned long n = 0;
  while (s[n] != '\0') {
    n++;
  }
  return n;
}

static int is_sorted(const int *a, int n) {
  int i;
  for (i = 1; i < n; i++) {
    if (a[i - 1] > a[i]) {
      return 0;
    }
  }
  return 1;
}

static int is_sorted_desc(const int *a, int n) {
  int i;
  for (i = 1; i < n; i++) {
    if (a[i - 1] < a[i]) {
      return 0;
    }
  }
  return 1;
}

static void swap_int(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

static void copy_arr(int *dst, const int *src, int n) {
  int i;
  for (i = 0; i < n; i++) {
    dst[i] = src[i];
  }
}

static int checksum(const int *a, int n) {
  int i;
  int h = 0;
  for (i = 0; i < n; i++) {
    h = h * 33 + a[i];
    h = h ^ (h >> 7);
  }
  return h;
}

static void fill_pseudo(int *a, int n, int seed) {
  int i;
  unsigned int x = (unsigned int)seed;
  for (i = 0; i < n; i++) {
    x = x * 1103515245u + 12345u;
    a[i] = (int)((x >> 8) % 1000u) - 500;
  }
}

static void fill_sorted(int *a, int n, int start, int step) {
  int i;
  for (i = 0; i < n; i++) {
    a[i] = start + i * step;
  }
}

static void fill_same(int *a, int n, int v) {
  int i;
  for (i = 0; i < n; i++) {
    a[i] = v;
  }
}

static void insertion_sort(int *a, int n) {
  int i;
  for (i = 1; i < n; i++) {
    int v = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > v) {
      a[j + 1] = a[j];
      j--;
    }
    a[j + 1] = v;
  }
}

static void selection_sort(int *a, int n) {
  int i;
  for (i = 0; i < n; i++) {
    int best = i;
    int j;
    for (j = i + 1; j < n; j++) {
      if (a[j] < a[best]) {
        best = j;
      }
    }
    if (best != i) {
      swap_int(&a[i], &a[best]);
    }
  }
}

static void bubble_sort(int *a, int n) {
  int i;
  for (i = 0; i < n; i++) {
    int swapped = 0;
    int j;
    for (j = 0; j + 1 < n - i; j++) {
      if (a[j] > a[j + 1]) {
        swap_int(&a[j], &a[j + 1]);
        swapped = 1;
      }
    }
    if (!swapped) {
      break;
    }
  }
}

static int partition(int *a, int lo, int hi) {
  int pivot = a[hi];
  int i = lo;
  int j;
  for (j = lo; j < hi; j++) {
    if (a[j] < pivot) {
      swap_int(&a[i], &a[j]);
      i++;
    }
  }
  swap_int(&a[i], &a[hi]);
  return i;
}

static void quick_sort_rec(int *a, int lo, int hi) {
  if (lo < hi) {
    int p = partition(a, lo, hi);
    quick_sort_rec(a, lo, p - 1);
    quick_sort_rec(a, p + 1, hi);
  }
}

static void quick_sort(int *a, int n) {
  if (n > 1) {
    quick_sort_rec(a, 0, n - 1);
  }
}

static void merge_halves(int *a, int *tmp, int lo, int mid, int hi) {
  int i = lo;
  int j = mid + 1;
  int k = lo;
  while (i <= mid && j <= hi) {
    if (a[i] <= a[j]) {
      tmp[k++] = a[i++];
    } else {
      tmp[k++] = a[j++];
    }
  }
  while (i <= mid) {
    tmp[k++] = a[i++];
  }
  while (j <= hi) {
    tmp[k++] = a[j++];
  }
  for (i = lo; i <= hi; i++) {
    a[i] = tmp[i];
  }
}

static void merge_sort_rec(int *a, int *tmp, int lo, int hi) {
  if (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    merge_sort_rec(a, tmp, lo, mid);
    merge_sort_rec(a, tmp, mid + 1, hi);
    merge_halves(a, tmp, lo, mid, hi);
  }
}

static void merge_sort(int *a, int n, int *tmp) {
  if (n > 1) {
    merge_sort_rec(a, tmp, 0, n - 1);
  }
}

static void sift_down(int *a, int start, int end) {
  int root = start;
  while (root * 2 + 1 <= end) {
    int child = root * 2 + 1;
    if (child + 1 <= end && a[child] < a[child + 1]) {
      child++;
    }
    if (a[root] < a[child]) {
      swap_int(&a[root], &a[child]);
      root = child;
    } else {
      root = end + 1;
    }
  }
}

static void heap_sort(int *a, int n) {
  int start;
  int end;
  for (start = (n - 2) / 2; start >= 0; start--) {
    sift_down(a, start, n - 1);
  }
  for (end = n - 1; end > 0; end--) {
    swap_int(&a[0], &a[end]);
    sift_down(a, 0, end - 1);
  }
}

static void shell_sort(int *a, int n) {
  int gap;
  for (gap = n / 2; gap > 0; gap /= 2) {
    int i;
    for (i = gap; i < n; i++) {
      int v = a[i];
      int j = i;
      while (j >= gap && a[j - gap] > v) {
        a[j] = a[j - gap];
        j -= gap;
      }
      a[j] = v;
    }
  }
}

static void counting_sort(int *a, int n, int lo, int hi, int *out) {
  int cnt[2001];
  int size = hi - lo + 1;
  int i;
  if (size > 2001) {
    size = 2001;
  }
  for (i = 0; i < size; i++) {
    cnt[i] = 0;
  }
  for (i = 0; i < n; i++) {
    int idx = a[i] - lo;
    if (idx >= 0 && idx < size) {
      cnt[idx]++;
    }
  }
  for (i = 1; i < size; i++) {
    cnt[i] += cnt[i - 1];
  }
  for (i = n - 1; i >= 0; i--) {
    int idx = a[i] - lo;
    if (idx >= 0 && idx < size) {
      out[--cnt[idx]] = a[i];
    }
  }
}

static void radix_sort(int *a, int n, int *tmp) {
  int base = 16;
  unsigned int mask = 15u;
  int shift;
  int i;
  for (shift = 0; shift < 32; shift += 4) {
    int cnt[16];
    int sum = 0;
    for (i = 0; i < 16; i++) {
      cnt[i] = 0;
    }
    for (i = 0; i < n; i++) {
      cnt[((unsigned int)a[i] >> shift) & mask]++;
    }
    for (i = 0; i < 16; i++) {
      int c = cnt[i];
      cnt[i] = sum;
      sum += c;
    }
    for (i = 0; i < n; i++) {
      unsigned int key = (unsigned int)a[i];
      int bucket = (int)((key >> shift) & mask);
      tmp[cnt[bucket]++] = a[i];
    }
    for (i = 0; i < n; i++) {
      a[i] = tmp[i];
    }
    if (base == 16) {
      base = 16;
    }
  }
}

static int binary_search(const int *a, int n, int key) {
  int lo = 0;
  int hi = n - 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) {
      return mid;
    }
    if (a[mid] < key) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return -1;
}

static int lower_bound(const int *a, int n, int key) {
  int lo = 0;
  int hi = n;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < key) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

static int upper_bound(const int *a, int n, int key) {
  int lo = 0;
  int hi = n;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] <= key) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

struct Person {
  char name[16];
  int age;
  int score;
};

struct By {
  int field;
  int desc;
};

static void copy_name(char *d, const char *s) {
  while ((*d++ = *s++) != '\0') {
    ;
  }
}

static int person_cmp(const struct Person *a, const struct Person *b, struct By by) {
  int r = 0;
  if (by.field == 0) {
    const char *x = a->name;
    const char *y = b->name;
    while (*x != '\0' && *x == *y) {
      x++;
      y++;
    }
    r = (unsigned char)*x - (unsigned char)*y;
  } else if (by.field == 1) {
    r = a->age - b->age;
  } else {
    r = a->score - b->score;
  }
  if (by.desc) {
    r = -r;
  }
  return r;
}

static void sort_people(struct Person *p, int n, struct By by) {
  int i;
  for (i = 1; i < n; i++) {
    struct Person key = p[i];
    int j = i - 1;
    while (j >= 0 && person_cmp(&p[j], &key, by) > 0) {
      p[j + 1] = p[j];
      j--;
    }
    p[j + 1] = key;
  }
}

static void make_people(struct Person *p) {
  copy_name(p[0].name, "zoe");
  p[0].age = 31;
  p[0].score = 88;
  copy_name(p[1].name, "adam");
  p[1].age = 25;
  p[1].score = 95;
  copy_name(p[2].name, "mira");
  p[2].age = 41;
  p[2].score = 73;
  copy_name(p[3].name, "liam");
  p[3].age = 25;
  p[3].score = 90;
  copy_name(p[4].name, "noah");
  p[4].age = 35;
  p[4].score = 88;
  copy_name(p[5].name, "eva");
  p[5].age = 29;
  p[5].score = 99;
}

static void print_people(const struct Person *p, int n) {
  int i;
  printf("people:");
  for (i = 0; i < n; i++) {
    printf(" %s/%d/%d", p[i].name, p[i].age, p[i].score);
  }
  printf("\n");
}

static int test_small_sorts(void) {
  int base[32];
  int work[32];
  int tmp[32];
  int total = 0;
  int i;
  int methods = 6;
  for (i = 0; i < methods; i++) {
    fill_pseudo(base, 32, 1000 + i * 17);
    copy_arr(work, base, 32);
    if (i == 0) {
      insertion_sort(work, 32);
    } else if (i == 1) {
      selection_sort(work, 32);
    } else if (i == 2) {
      bubble_sort(work, 32);
    } else if (i == 3) {
      quick_sort(work, 32);
    } else if (i == 4) {
      merge_sort(work, 32, tmp);
    } else {
      heap_sort(work, 32);
    }
    if (!is_sorted(work, 32)) {
      total += 100000;
    }
    total += checksum(work, 32);
  }
  return total;
}

static int test_large_sorts(int n) {
  int base[2048];
  int work[2048];
  int tmp[2048];
  int out[2048];
  int total = 0;
  int i;
  fill_pseudo(base, n, 424242);
  copy_arr(work, base, n);
  quick_sort(work, n);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  copy_arr(work, base, n);
  merge_sort(work, n, tmp);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  copy_arr(work, base, n);
  heap_sort(work, n);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  copy_arr(work, base, n);
  shell_sort(work, n);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  copy_arr(work, base, n);
  radix_sort(work, n, tmp);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  fill_sorted(base, n, -100, 3);
  copy_arr(work, base, n);
  insertion_sort(work, n);
  total += checksum(work, n);
  fill_same(base, n, 7);
  copy_arr(work, base, n);
  quick_sort(work, n);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  copy_arr(work, base, n);
  merge_sort(work, n, tmp);
  if (!is_sorted(work, n)) {
    total += 1000000;
  }
  total += checksum(work, n);
  fill_pseudo(base, n, 987);
  copy_arr(work, base, n);
  for (i = 0; i < n; i++) {
    work[i] = (work[i] + 500) % 401;
  }
  counting_sort(work, n, 0, 400, out);
  if (!is_sorted(out, n)) {
    total += 1000000;
  }
  total += checksum(out, n);
  return total;
}

static int test_search(void) {
  int a[128];
  int total = 0;
  int i;
  fill_sorted(a, 128, -50, 2);
  for (i = -60; i <= 220; i += 7) {
    int p = binary_search(a, 128, i);
    int l = lower_bound(a, 128, i);
    int u = upper_bound(a, 128, i);
    total += p + l * 3 + u * 5 + i;
  }
  for (i = 0; i < 20; i++) {
    int p = binary_search(a, 128, -50 + 2 * i);
    if (p != i) {
      total += 1000;
    }
  }
  {
    int dup[40];
    for (i = 0; i < 40; i++) {
      dup[i] = i / 4;
    }
    for (i = 0; i < 12; i++) {
      total += lower_bound(dup, 40, i) * 7 + upper_bound(dup, 40, i) * 11;
      total += binary_search(dup, 40, 100 + i);
    }
  }
  return total;
}

static int test_people(void) {
  struct Person p[6];
  struct By by;
  int total = 0;
  int i;
  make_people(p);
  print_people(p, 6);
  by.field = 0;
  by.desc = 0;
  sort_people(p, 6, by);
  print_people(p, 6);
  total += p[0].age + p[1].age * 3 + p[2].age * 5 + p[3].age * 7 + p[4].age * 11 + p[5].age * 13;
  by.field = 1;
  by.desc = 1;
  sort_people(p, 6, by);
  print_people(p, 6);
  total += p[0].age + p[1].age * 3 + p[2].age * 5 + p[3].age * 7 + p[4].age * 11 + p[5].age * 13;
  by.field = 2;
  by.desc = 1;
  sort_people(p, 6, by);
  print_people(p, 6);
  for (i = 0; i < 6; i++) {
    total += p[i].score * (i + 1);
  }
  by.field = 0;
  by.desc = 1;
  sort_people(p, 6, by);
  printf("desc_name: %s %s\n", p[0].name, p[5].name);
  return total;
}

int main(void) {
  int a = test_small_sorts();
  int b = test_large_sorts(1024);
  int c = test_search();
  int d = test_people();
  printf("small=%d large=%d search=%d people=%d\n", a, b, c, d);
  printf("total=%d\n", a + b + c + d);
  return (a + b + c + d) & 255;
}
