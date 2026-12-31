#ifndef LOCAL_HEADER_H
#define LOCAL_HEADER_H
#include <stddef.h>
#define LIMIT 8
typedef struct { int x; long y; char name[LIMIT]; } point;
enum color { RED, GREEN, BLUE };
struct list { struct list *next; const char *text; };
extern int total;
long area(const point *p, int scale);
size_t count(struct list *head);
#endif
