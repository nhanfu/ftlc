int open(const char *path, int flags, ...);
int main(void) {
  int fd = open("/definitely/not/here", 0, 0644);
  return fd < 0 ? 7 : 0;
}
