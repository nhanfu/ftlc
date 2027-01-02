// <time.h> for the Rux front end
#ifndef FTL_RUX_TIME_H
#define FTL_RUX_TIME_H
#include <cstddef>
typedef long time_t;
typedef long clock_t;
typedef int clockid_t;
struct tm {
    int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
    long tm_gmtoff;
    const char *tm_zone;
};
namespace std {
typedef struct tm tm;
}
struct timespec {
    time_t tv_sec;
    long tv_nsec;
};
struct timeval {
    time_t tv_sec;
    long tv_usec;
};
#define CLOCKS_PER_SEC 1000000
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
#define CLOCK_PROCESS_CPUTIME_ID 2
#define CLOCK_THREAD_CPUTIME_ID 3
extern "C" {
time_t time(time_t *t);
clock_t clock();
int clock_gettime(clockid_t id, timespec *ts);
int nanosleep(const timespec *req, timespec *rem);
double difftime(time_t a, time_t b);
time_t mktime(tm *t);
time_t timegm(tm *t);
tm *localtime(const time_t *t);
tm *gmtime(const time_t *t);
tm *localtime_r(const time_t *t, tm *out);
tm *gmtime_r(const time_t *t, tm *out);
size_t strftime(char *s, size_t n, const char *fmt, const tm *t);
char *asctime(const tm *t);
char *ctime(const time_t *t);
}
// std::name and the plain name are one function, so both work with and without `using namespace std`
inline double __difftime_t(time_t a, time_t b) { return difftime(a, b); }
#define difftime(a, b) __difftime_t(a, b)
inline time_t __mktime_t(tm *t) { return mktime(t); }
#define mktime(t) __mktime_t(t)
inline tm *__localtime_t(const time_t *t) { return localtime(t); }
#define localtime(t) __localtime_t(t)
inline tm *__gmtime_t(const time_t *t) { return gmtime(t); }
#define gmtime(t) __gmtime_t(t)
inline size_t __strftime_t(char *s, size_t n, const char *fmt, const tm *t) { return strftime(s, n, fmt, t); }
#define strftime(s, n, fmt, t) __strftime_t(s, n, fmt, t)
inline char *__asctime_t(const tm *t) { return asctime(t); }
#define asctime(t) __asctime_t(t)
inline char *__ctime_t(const time_t *t) { return ctime(t); }
#define ctime(t) __ctime_t(t)
#endif
