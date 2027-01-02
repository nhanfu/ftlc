// <signal.h> for the Rux front end: no sa_sigaction and no siginfo_t
#ifndef FTL_RUX_SIGNAL_H
#define FTL_RUX_SIGNAL_H
typedef int sig_atomic_t;
typedef int pid_t;
typedef void (*sighandler_t)(int);
struct sigset_t {
    unsigned long __val[16];
};
#define SIGHUP 1
#define SIGINT 2
#define SIGQUIT 3
#define SIGILL 4
#define SIGTRAP 5
#define SIGABRT 6
#define SIGBUS 7
#define SIGFPE 8
#define SIGKILL 9
#define SIGUSR1 10
#define SIGSEGV 11
#define SIGUSR2 12
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15
#define SIGCHLD 17
#define SIGCONT 18
#define SIGSTOP 19
#define SIGTSTP 20
#define SIGWINCH 28
#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2
#define SA_NOCLDSTOP 1
#define SA_ONSTACK 0x08000000
#define SA_RESTART 0x10000000
#define SA_NODEFER 0x40000000
#define SA_RESETHAND 0x80000000
#define SIG_DFL ((sighandler_t)0)
#define SIG_IGN ((sighandler_t)1)
#define SIG_ERR ((sighandler_t)-1)
struct sigaction {
    sighandler_t sa_handler;
    sigset_t sa_mask;
    int sa_flags;
    void (*sa_restorer)();
};
extern "C" {
sighandler_t signal(int sig, sighandler_t h);
int raise(int sig);
int kill(pid_t pid, int sig);
unsigned alarm(unsigned seconds);
int sigemptyset(sigset_t *s);
int sigfillset(sigset_t *s);
int sigaddset(sigset_t *s, int sig);
int sigdelset(sigset_t *s, int sig);
int sigprocmask(int how, const sigset_t *set, sigset_t *old);
int __cxxrt_sigaction(int sig, int set, sighandler_t handler, const sigset_t *mask, int flags, void *old);
}
// The handler goes to C as an argument of its own: in memory the front end keeps a function pointer as a number of
// its own, and turns it into an address where it is passed to a function. A handler that old gets back is an address.
inline int __sigaction(int sig, const struct sigaction *act, struct sigaction *old) {
    if (!act)
        return __cxxrt_sigaction(sig, 0, SIG_DFL, nullptr, 0, old);
    return __cxxrt_sigaction(sig, 1, act->sa_handler, &act->sa_mask, act->sa_flags, old);
}
// a macro, as the function and the struct share the name
#define sigaction(sig, act, old) __sigaction(sig, act, old)
// std::name and the plain name are one function, so both work with and without `using namespace std`
inline sighandler_t __signal_t(int sig, sighandler_t h) { return signal(sig, h); }
#define signal(sig, h) __signal_t(sig, h)
inline int __raise_t(int sig) { return raise(sig); }
#define raise(sig) __raise_t(sig)
#endif
