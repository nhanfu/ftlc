// <sched.h> for the Rux front end
#ifndef FTL_RUX_SCHED_H
#define FTL_RUX_SCHED_H
#include <cstddef>
typedef int pid_t;
struct cpu_set_t {
    unsigned long __bits[16];
};
inline void __cpu_zero(cpu_set_t *s) {
    for (int i = 0; i < 16; i++)
        s->__bits[i] = 0;
}
inline int __cpu_count(const cpu_set_t *s) {
    int n = 0;
    for (int i = 0; i < 16; i++)
        for (unsigned long w = s->__bits[i]; w; w &= w - 1)
            n++;
    return n;
}
#define CPU_ZERO(s) __cpu_zero(s)
#define CPU_SET(c, s) ((s)->__bits[(c) / 64] |= 1ul << ((c) % 64))
#define CPU_ISSET(c, s) (((s)->__bits[(c) / 64] >> ((c) % 64) & 1) != 0)
#define CPU_COUNT(s) __cpu_count(s)
extern "C" {
int sched_yield();
int sched_getaffinity(pid_t pid, size_t n, cpu_set_t *set);
int sched_setaffinity(pid_t pid, size_t n, const cpu_set_t *set);
}
#endif
