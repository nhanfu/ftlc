// <unistd.h> for the Rux front end: no execl and no environ
#ifndef FTL_RUX_UNISTD_H
#define FTL_RUX_UNISTD_H
#include <cstddef>
typedef int pid_t;
typedef unsigned uid_t;
typedef unsigned gid_t;
typedef long off_t;
typedef unsigned mode_t;
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define F_OK 0
#define X_OK 1
#define W_OK 2
#define R_OK 4
#define _SC_ARG_MAX 0
#define _SC_CLK_TCK 2
#define _SC_OPEN_MAX 4
#define _SC_PAGESIZE 30
#define _SC_PAGE_SIZE 30
#define _SC_NPROCESSORS_CONF 83
#define _SC_NPROCESSORS_ONLN 84
#define _SC_PHYS_PAGES 85
extern "C" {
ssize_t read(int fd, void *buf, size_t n);
ssize_t write(int fd, const void *buf, size_t n);
int close(int fd);
off_t lseek(int fd, off_t at, int whence);
int unlink(const char *path);
int rmdir(const char *path);
int chdir(const char *path);
char *getcwd(char *buf, size_t n);
int access(const char *path, int mode);
pid_t fork();
int execv(const char *path, char *const argv[]);
int execvp(const char *file, char *const argv[]);
int execve(const char *path, char *const argv[], char *const envp[]);
int pipe(int fds[2]);
int dup(int fd);
int dup2(int from, int to);
pid_t getpid();
pid_t getppid();
uid_t getuid();
uid_t geteuid();
gid_t getgid();
long sysconf(int name);
int isatty(int fd);
ssize_t readlink(const char *path, char *buf, size_t n);
int symlink(const char *target, const char *path);
int link(const char *from, const char *to);
int ftruncate(int fd, off_t n);
int fsync(int fd);
void _exit(int status);
unsigned sleep(unsigned seconds);
int usleep(unsigned micros);
unsigned alarm(unsigned seconds);
int gethostname(char *name, size_t n);
long syscall(long n, long a = 0, long b = 0, long c = 0, long d = 0, long e = 0, long f = 0);
}
#endif
