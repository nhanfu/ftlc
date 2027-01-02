// <fcntl.h> for the Rux front end
#ifndef FTL_RUX_FCNTL_H
#define FTL_RUX_FCNTL_H
#include <unistd.h>
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_ACCMODE 3
#define O_CREAT 0100
#define O_EXCL 0200
#define O_NOCTTY 0400
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_NONBLOCK 04000
#define O_DIRECTORY 0200000
#define O_NOFOLLOW 0400000
#define O_CLOEXEC 02000000
#define AT_FDCWD -100
#define AT_SYMLINK_NOFOLLOW 0x100
#define F_DUPFD 0
#define F_GETFD 1
#define F_SETFD 2
#define F_GETFL 3
#define F_SETFL 4
#define FD_CLOEXEC 1
extern "C" {
int open(const char *path, int flags, int mode = 0);
int openat(int dir, const char *path, int flags, int mode = 0);
int fcntl(int fd, int cmd, long arg = 0);
}
#endif
