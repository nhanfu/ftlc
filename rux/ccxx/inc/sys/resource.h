// <sys/resource.h> for the Rux front end
#ifndef FTL_RUX_SYS_RESOURCE_H
#define FTL_RUX_SYS_RESOURCE_H
#include <time.h>
struct rlimit {
    unsigned long rlim_cur, rlim_max;
};
struct rusage {
    timeval ru_utime, ru_stime;
    long ru_maxrss, ru_ixrss, ru_idrss, ru_isrss, ru_minflt, ru_majflt, ru_nswap, ru_inblock, ru_oublock, ru_msgsnd, ru_msgrcv,
        ru_nsignals, ru_nvcsw, ru_nivcsw;
};
#define RLIMIT_CPU 0
#define RLIMIT_FSIZE 1
#define RLIMIT_DATA 2
#define RLIMIT_STACK 3
#define RLIMIT_CORE 4
#define RLIMIT_NOFILE 7
#define RLIMIT_AS 9
#define RUSAGE_SELF 0
#define RUSAGE_CHILDREN -1
#define RLIM_INFINITY (~0ul)
extern "C" {
int getrlimit(int which, rlimit *out);
int setrlimit(int which, const rlimit *in);
int getrusage(int who, rusage *out);
}
#endif
