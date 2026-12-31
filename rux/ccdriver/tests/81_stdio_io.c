#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void show_file(const char *name) {
  FILE *f = fopen(name, "r");
  if (!f) { puts("open failed"); return; }
  char buf[32];
  int total = 0;
  while (fgets(buf, sizeof buf, f)) {
    total += (int)strlen(buf);
    char *nl = strchr(buf, '\n');
    if (nl) *nl = 0;
    if (buf[0]) printf("[%s]", buf);
  }
  printf(" total=%d feof=%d ferr=%d tell=%ld\n", total, feof(f) != 0, ferror(f) != 0, ftell(f));
  fclose(f);
}

int main(void) {
  const char *name = "rux_io_test.tmp";
  FILE *f = fopen(name, "w+");
  if (!f) { puts("create failed"); return 1; }
  fprintf(f, "alpha\nbeta %d %.2f\n", 42, 3.5);
  fputs("gamma", f);
  fputc('!', f);
  long pos = ftell(f);
  printf("pos=%ld\n", pos);
  rewind(f);
  char block[8];
  size_t got = fread(block, 1, 5, f);
  block[got] = 0;
  printf("read=%d/%s err=%d\n", (int)got, block, ferror(f) != 0);
  fseek(f, 0, SEEK_END);
  fputc('\n', f);
  fputc('z', f);
  fflush(f);
  fclose(f);

  show_file(name);

  f = fopen(name, "r");
  if (f) {
    int c1 = fgetc(f);
    int c2 = fgetc(f);
    ungetc(c1, f);
    int c3 = fgetc(f);
    printf("chars=%c%c%c\n", c1, c2, c3);
    fclose(f);
  }

  if (rename(name, "rux_io_renamed.tmp") != 0) puts("rename failed");
  if (remove("rux_io_renamed.tmp") != 0) puts("remove failed");
  FILE *tf = tmpfile();
  if (tf) {
    fwrite("tmpdata", 1, 7, tf);
    rewind(tf);
    char tb[16] = {0};
    size_t n = fread(tb, 1, 7, tf);
    printf("tmp=%d:%s\n", (int)n, tb);
    fclose(tf);
  }
  return 0;
}
