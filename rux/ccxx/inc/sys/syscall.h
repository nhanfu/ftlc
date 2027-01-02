// <sys/syscall.h> for the Rux front end: the x86-64 numbers in common use
#ifndef FTL_RUX_SYS_SYSCALL_H
#define FTL_RUX_SYS_SYSCALL_H
#define SYS_read 0
#define SYS_write 1
#define SYS_open 2
#define SYS_close 3
#define SYS_mmap 9
#define SYS_mprotect 10
#define SYS_munmap 11
#define SYS_getpid 39
#define SYS_exit 60
#define SYS_gettid 186
#define SYS_futex 202
#define SYS_exit_group 231
#define SYS_tgkill 234
#define SYS_openat 257
#define SYS_personality 135
#define SYS_perf_event_open 298
#define SYS_getrandom 318
#define SYS_memfd_create 319
#define SYS_statx 332
#define SYS_pidfd_send_signal 424
#define SYS_pidfd_open 434
#define SYS_close_range 436
#endif
