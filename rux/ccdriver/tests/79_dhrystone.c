#include <stdio.h>
#include <string.h>

enum { Ident_1, Ident_2, Ident_3, Ident_4, Ident_5 };

struct drecord {
  struct drecord *ptr_comp;
  int discrim;
  int enum_comp;
  int int_comp;
  char string_comp[31];
};

static struct drecord rec_glob;
static struct drecord *ptr_glob;
static int int_glob = 5;
static int bool_glob = 1;
static char char_glob = 'A';
static char str_1[31] = "DHRYSTONE PROGRAM, 1'ST STRING";
static char str_2[31] = "DHRYSTONE PROGRAM, 2'ND STRING";
static int arr1_glob[50];
static int arr2_glob[50][50];

static char func_1(char par1, char par2) {
  char loc1 = par1;
  char loc2 = loc1;
  if (loc2 != par2) return func_1(par2, par2);
  return loc1;
}

static int func_2(const char *s1, const char *s2) {
  int int_loc;
  char char_loc = 'A';
  char char_loc1 = 'A';
  int_loc = 2;
  while (int_loc <= 2) {
    if (func_1(char_loc, s1[int_loc]) == 'A') {
      int_loc++;
    } else {
      int_loc++;
      char_loc1 = 'B';
    }
  }
  if (char_loc >= 'W' && char_loc < 'Z') int_loc = 7;
  if (char_loc == 'R') return 1;
  if (strcmp(s1, s2) > 0) {
    int_loc += 7;
    return 1;
  }
  return char_loc1 == 'A' ? 0 : 0;
}

static int func_3(int i) {
  return i == 2;
}

static void proc_6(int val, int *out) {
  *out = val;
  if (!func_3(val)) *out = 3;
  if (val == 2) *out = 0;
  switch (val) {
    case 1: *out = 1; break;
    case 3: *out = 0; break;
    default: break;
  }
}

static void proc_7(int a, int b, int *out) {
  int loc = a + 2;
  *out = a + b + loc;
}

static void proc_8(int arr1[50], int arr2[50][50], int i, int j) {
  arr1[i] = j;
  arr1[i + 1] = arr1[i] + 2;
  arr2[i][j] = i;
  arr2[j][i] = j;
  arr2[i][j] += arr1[i];
}

static void proc_3(struct drecord **p) {
  if (ptr_glob != 0) *p = ptr_glob;
  proc_7(10, int_glob, &int_glob);
}

static void proc_1(struct drecord *p) {
  struct drecord next = *p->ptr_comp;
  *p->ptr_comp = rec_glob;
  p->ptr_comp->int_comp = 5;
  p->ptr_comp->ptr_comp = rec_glob.ptr_comp;
  proc_3(&p->ptr_comp->ptr_comp);
  p->discrim = 6;
  p->int_comp = p->int_comp + 1;
  p->discrim = p->discrim + 1;
  rec_glob.int_comp = 5;
  if (next.discrim == 1) p->int_comp = p->int_comp + 1;
}

static void proc_2(int *out) {
  int int_loc = *out + 10;
  char char_loc = 'A';
  *out = int_loc - 10;
  if (char_loc == 'A') *out = *out - 1;
}

static void proc_4(void) {
  int bool_loc = bool_glob == 1;
  bool_loc = bool_loc | (char_glob == 'B');
  bool_glob = bool_loc != 0;
  char_glob = 'B';
  if (bool_loc) char_glob = 'A';
}

static void proc_5(void) {
  char_glob = 'A';
  bool_glob = 0;
}

int main(void) {
  int int_loc1 = 2;
  int int_loc2 = 3;
  char char_loc = 'A';
  char char_index;
  int int_1_loc;
  int int_2_loc;
  int int_3_loc;
  int run = 30000;
  int sum = 0;

  rec_glob.ptr_comp = &rec_glob;
  rec_glob.discrim = 0;
  rec_glob.enum_comp = Ident_1;
  rec_glob.int_comp = 40;
  strcpy(rec_glob.string_comp, str_1);
  ptr_glob = &rec_glob;

  for (int i = 0; i < run; ++i) {
    proc_5();
    proc_4();
    int_loc1 = 2;
    int_loc2 = 3;
    strcpy(str_2, "DHRYSTONE PROGRAM, 2'ND STRING");
    rec_glob.enum_comp = Ident_2;
    bool_glob = 0;

    proc_1(ptr_glob);
    proc_2(&int_loc1);
    int_1_loc = 5 / int_loc1;
    int_2_loc = 5 - int_loc1;
    int_3_loc = 5 * int_loc1;
    proc_6(Ident_1, &int_2_loc);
    int_2_loc = int_2_loc + 1;
    proc_8(arr1_glob, arr2_glob, int_loc1, int_loc2);
    for (int k = 2; k <= int_loc2; ++k) {
      if (func_2(str_1, str_2) > 0) int_loc2 = k + 1;
      else int_loc2 = k;
    }
    char_index = 'A';
    while (char_index < char_glob) {
      if (int_1_loc + 4 == int_loc2) char_index = 'A';
      else char_index = 'B';
      char_index = (char)(char_index + 1);
    }
    sum = (sum + int_1_loc + int_2_loc + int_3_loc + int_loc1 + int_loc2
           + (int)char_index + (int)char_loc) & 0x0fffffff;
  }

  printf("dhrystone-like %d %d %d %d\n", sum, int_glob, rec_glob.int_comp, bool_glob);
  return 0;
}
