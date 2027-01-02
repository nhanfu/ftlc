// <glob.h> for the Rux front end
#ifndef FTL_RUX_GLOB_H
#define FTL_RUX_GLOB_H
#include <cstddef>
struct glob_t {
    size_t gl_pathc;
    char **gl_pathv;
    size_t gl_offs;
    int gl_flags;
    void *__funcs[5];
};
#define GLOB_ERR 1
#define GLOB_MARK 2
#define GLOB_NOSORT 4
#define GLOB_NOCHECK 16
#define GLOB_APPEND 32
#define GLOB_NOESCAPE 64
#define GLOB_NOSPACE 1
#define GLOB_ABORTED 2
#define GLOB_NOMATCH 3
extern "C" {
int glob(const char *pattern, int flags, int (*on_error)(const char *, int), glob_t *out);
void globfree(glob_t *g);
}
#endif
