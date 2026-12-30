// the unit includes syslog.h after the use: FTLC enables LOG_ERR and BYTE_ORDER from the whole unit, pp only from the
// includes before the use (a known difference, see FINDINGS.md)
#if LOG_ERR == 3
later1
#endif
#if BYTE_ORDER == 1234
later2
#endif
#include <stdlib.h>
#include <syslog.h>
