// the limit names that wait for a header: a live include before the use switches them on, a skipped group does not,
// and an #undef leaves the name defined
#if 0
#include <net/if.h>
#include <syslog.h>
#endif
#include <stdlib.h>
#include <syslog.h>
#if BYTE_ORDER == 1234
a1
#endif
#if LOG_ERR == 3
a2
#endif
#if FLT_EVAL_METHOD == 0
a3
#endif
#include <float.h>
#if FLT_EVAL_METHOD == 0
a4
#endif
#undef ULONG_MAX
#ifdef ULONG_MAX
a5
#endif
#if UINT_MAX == 4294967295u && ULONG_MAX > 0
a6
#endif
