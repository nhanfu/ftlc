// C library names under `using namespace std`, plain and as std::name
#include <cctype>
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
using namespace std;

static volatile sig_atomic_t got = 0;
static void on_signal(int s) { got = got * 100 + s; }

struct Event {
    int signal;
    int raise(int by) const { return signal + by; }
};

int main() {
    printf("%s\n", strerror(ENOENT));
    printf("%s\n", std::strerror(EACCES));
    signal(SIGUSR1, on_signal);
    raise(SIGUSR1);
    std::signal(SIGUSR2, on_signal);
    std::raise(SIGUSR2);
    printf("got %d\n", (int)got);
    sighandler_t old = signal(SIGUSR1, SIG_IGN);
    printf("old %d\n", old != SIG_DFL && old != SIG_IGN);
    int signal = 5;
    Event e{signal};
    printf("%d %d\n", signal, e.signal);
    const char *s = "abc123 def";
    printf("%zu %zu %s\n", strspn(s, "abc"), std::strcspn(s, " "), strpbrk(s, "123"));
    printf("%s\n", strsignal(SIGINT));
    printf("%d %d %d\n", isprint('a') != 0, std::isblank(' ') != 0, iscntrl(7) != 0);
    long long big = strtoll("-9000000000", nullptr, 10);
    printf("%lld %lld %llu\n", big, std::llabs(big), strtoull("123", nullptr, 10));
    printf("%.2f\n", (double)strtof("1.5", nullptr));
    time_t t = 86400;
    tm *g = gmtime(&t);
    char buf[32];
    strftime(buf, sizeof buf, "%Y-%m-%d", g);
    printf("%s %.0f\n", buf, difftime(t, 0));
    printf("%s", asctime(std::gmtime(&t)));
    FILE *f = tmpfile();
    printf("%d\n", ferror(f));
    fclose(f);
    return system("exit 0");
}
