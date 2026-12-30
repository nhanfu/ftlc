#define H "inc/a.h"
#include H
#define A1 <inc/a.h>
#include A1
#define HDR(x) x
#include HDR("inc/a.h")
