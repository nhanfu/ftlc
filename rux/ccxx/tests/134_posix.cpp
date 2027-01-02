// the C and POSIX headers: layouts, constants and calls
#include <cerrno>
#include <csetjmp>
#include <csignal>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fcntl.h>
#include <glob.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t got;
static void on(int s) { got = s; }
static jmp_buf jb;
static void leave() { longjmp(jb, 3); }
static int counter;
static pthread_mutex_t pm = PTHREAD_MUTEX_INITIALIZER;
static void *bump(void *) {
    for (int i = 0; i < 1000; i++) {
        pthread_mutex_lock(&pm);
        counter++;
        pthread_mutex_unlock(&pm);
    }
    return nullptr;
}

int main() {
    printf("%zu %zu %zu %zu\n", sizeof(struct stat), sizeof(struct tm), sizeof(struct timespec), sizeof(struct dirent));
    printf("%zu %zu %zu %zu %zu\n", sizeof(struct rusage), sizeof(struct utsname), sizeof(glob_t), sizeof(struct sigaction),
           sizeof(sigset_t));
    printf("%zu %zu %zu %zu %zu\n", sizeof(pthread_attr_t), sizeof(pthread_mutex_t), sizeof(pthread_cond_t), sizeof(jmp_buf),
           sizeof(cpu_set_t));

    char path[] = "/tmp/ftlc-cxx-XXXXXX";
    int fd = mkstemp(path);
    printf("%d %zd ", fd > 2, write(fd, "hello\n", 6));
    printf("%ld ", (long)lseek(fd, 0, SEEK_SET));
    char buf[16] = {0};
    printf("%zd %s", read(fd, buf, 15), buf);
    struct stat st;
    int rs = stat(path, &st);
    printf("%d %ld %d %d\n", rs, (long)st.st_size, S_ISREG(st.st_mode), st.st_mtime > 0);
    close(fd);
    int f2 = open(path, O_WRONLY | O_APPEND);
    int f3 = open("/tmp/ftlc-cxx-none/x", O_CREAT | O_WRONLY, 0644);
    printf("%d %d %d %s\n", f2 > 2, f3, errno == ENOENT, std::strerror(errno));
    close(f2);
    printf("%d ", access(path, R_OK));
    printf("%d ", unlink(path));
    printf("%d\n", access(path, F_OK));

    DIR *d = opendir("/proc/self");
    int seen = 0;
    for (dirent *e = readdir(d); e; e = readdir(d))
        if (std::strcmp(e->d_name, "status") == 0)
            seen = e->d_type == DT_REG;
    closedir(d);
    printf("%d\n", seen);

    fflush(stdout);
    pid_t child = fork();
    if (child == 0)
        _exit(7);
    int status = 0;
    waitpid(child, &status, 0);
    printf("%d %d %d\n", WIFEXITED(status), WEXITSTATUS(status), WIFSIGNALED(status));

    struct sigaction sa {};
    sa.sa_handler = on;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &sa, nullptr);
    std::raise(SIGUSR1);
    printf("%d ", got == SIGUSR1);
    signal(SIGINT, on);
    kill(getpid(), SIGINT);
    printf("%d\n", got == SIGINT);

    int r = setjmp(jb);
    if (r == 0) {
        printf("set ");
        leave();
    }
    printf("%d\n", r);

    pthread_t t1, t2;
    pthread_create(&t1, nullptr, bump, nullptr);
    pthread_create(&t2, nullptr, bump, nullptr);
    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    printf("%d\n", counter);

    time_t zero = 86400 * 365;
    std::tm tm;
    gmtime_r(&zero, &tm);
    char when[32];
    std::strftime(when, sizeof when, "%Y-%m-%d %H:%M", &tm);
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    usleep(2000);
    clock_gettime(CLOCK_MONOTONIC, &b);
    printf("%s %d %d\n", when, std::time(nullptr) > 1000000, (b.tv_sec - a.tv_sec) * 1000000000 + b.tv_nsec - a.tv_nsec >= 2000000);

    struct rlimit rl;
    struct rusage ru;
    struct utsname un;
    cpu_set_t cpus;
    CPU_ZERO(&cpus);
    printf("%d %d %d ", getrlimit(RLIMIT_STACK, &rl), getrusage(RUSAGE_SELF, &ru), uname(&un));
    printf("%d ", sched_getaffinity(0, sizeof cpus, &cpus));
    printf("%d %s\n", CPU_COUNT(&cpus) > 0, un.sysname);
    char *page = (char *)mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    page[5] = 'x';
    printf("%d %c ", page == (char *)MAP_FAILED, page[5]);
    printf("%d\n", munmap(page, 4096));
    int fds[2];
    printf("%d ", pipe(fds));
    struct pollfd p = {fds[0], POLLIN, 0};
    printf("%d ", poll(&p, 1, 0));
    write(fds[1], "z", 1);
    printf("%d ", poll(&p, 1, 0));
    printf("%d\n", p.revents == POLLIN);
    printf("%d %d\n", syscall(SYS_getpid) == getpid(), sysconf(_SC_PAGESIZE) == 4096);
    glob_t g;
    printf("%d ", glob("/proc/self/stat*", 0, nullptr, &g));
    printf("%d\n", g.gl_pathc >= 2);
    globfree(&g);
    return 0;
}
