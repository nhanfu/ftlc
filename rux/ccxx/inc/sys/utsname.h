// <sys/utsname.h> for the Rux front end
#ifndef FTL_RUX_SYS_UTSNAME_H
#define FTL_RUX_SYS_UTSNAME_H
struct utsname {
    char sysname[65], nodename[65], release[65], version[65], machine[65], domainname[65];
};
extern "C" {
int uname(utsname *out);
}
#endif
