// <poll.h> for the Rux front end
#ifndef FTL_RUX_POLL_H
#define FTL_RUX_POLL_H
struct pollfd {
    int fd;
    short events;
    short revents;
};
#define POLLIN 1
#define POLLPRI 2
#define POLLOUT 4
#define POLLERR 8
#define POLLHUP 16
#define POLLNVAL 32
extern "C" {
int poll(pollfd *fds, unsigned long n, int timeout_ms);
}
#endif
