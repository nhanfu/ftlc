#if (1 << 63) < 0
S1
#endif
#if (1u << 63) > 0
S2
#endif
#if 1 << 64
S3
#endif
#if (1 << -1) == 0
S4
#endif
