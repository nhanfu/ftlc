/* cpuid, as gcc's cpuid.h gives it */
#ifndef __FTL_CPUID_H
#define __FTL_CPUID_H

static __inline__ void __ftl_cpuid(unsigned int __leaf, unsigned int __sub, unsigned int *__regs) {
  __asm__ __volatile__("cpuid" : "=a"(__regs[0]), "=b"(__regs[1]), "=c"(__regs[2]), "=d"(__regs[3])
                       : "a"(__leaf), "c"(__sub));
}
#define __cpuid(level, a, b, c, d) \
  do { unsigned int __r[4]; __ftl_cpuid((level), 0, __r); (a) = __r[0]; (b) = __r[1]; (c) = __r[2]; (d) = __r[3]; } while (0)
#define __cpuid_count(level, count, a, b, c, d) \
  do { unsigned int __r[4]; __ftl_cpuid((level), (count), __r); (a) = __r[0]; (b) = __r[1]; (c) = __r[2]; (d) = __r[3]; } while (0)

static __inline__ unsigned int __get_cpuid_max(unsigned int __ext, unsigned int *__sig) {
  unsigned int __r[4];
  __ftl_cpuid(__ext, 0, __r);
  if (__sig) *__sig = __r[1];
  return __r[0];
}
static __inline__ int __get_cpuid_count(unsigned int __leaf, unsigned int __sub, unsigned int *__a, unsigned int *__b,
                                        unsigned int *__c, unsigned int *__d) {
  unsigned int __max = __get_cpuid_max(__leaf & 0x80000000, 0);
  if (__max == 0 || __max < __leaf) return 0;
  __cpuid_count(__leaf, __sub, *__a, *__b, *__c, *__d);
  return 1;
}
static __inline__ int __get_cpuid(unsigned int __leaf, unsigned int *__a, unsigned int *__b, unsigned int *__c,
                                  unsigned int *__d) {
  return __get_cpuid_count(__leaf, 0, __a, __b, __c, __d);
}

#endif
