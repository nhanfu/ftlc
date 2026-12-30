#ifndef COMMON_H
#define COMMON_H

struct Pair { int a; int b; };

#define SCALE 3

extern int counter;
extern int table[4];
extern const char *label;

int add_pair(const struct Pair *p);
int bump(int by);
int other_value(int x);

#endif
