struct __cxx_u128 {
    unsigned long lo, hi;
    __cxx_u128() = default;
    __cxx_u128(unsigned long v) : lo(v), hi(0) {}
    __cxx_u128(unsigned int v) : lo(v), hi(0) {}
    __cxx_u128(long v) : lo((unsigned long)v), hi(v < 0 ? ~0ul : 0ul) {}
    __cxx_u128(int v) : lo((unsigned long)v), hi(v < 0 ? ~0ul : 0ul) {}
    explicit operator unsigned long() const { return lo; }
    explicit operator unsigned int() const { return (unsigned int)lo; }
    explicit operator bool() const { return lo != 0 || hi != 0; }

    __cxx_u128 operator<<(int s) const {
        __cxx_u128 r;
        r.lo = 0, r.hi = 0;
        if (s >= 64)
            r.hi = lo << (s - 64);
        else if (s > 0) {
            r.lo = lo << s;
            r.hi = (hi << s) | (lo >> (64 - s));
        } else {
            r.lo = lo;
            r.hi = hi;
        }
        return r;
    }
    __cxx_u128 operator>>(int s) const {
        __cxx_u128 r;
        r.lo = 0, r.hi = 0;
        if (s >= 64)
            r.lo = hi >> (s - 64);
        else if (s > 0) {
            r.hi = hi >> s;
            r.lo = (lo >> s) | (hi << (64 - s));
        } else {
            r.lo = lo;
            r.hi = hi;
        }
        return r;
    }
    __cxx_u128 operator|(const __cxx_u128 &o) const {
        __cxx_u128 r;
        r.lo = lo | o.lo, r.hi = hi | o.hi;
        return r;
    }
    __cxx_u128 operator&(const __cxx_u128 &o) const {
        __cxx_u128 r;
        r.lo = lo & o.lo, r.hi = hi & o.hi;
        return r;
    }
    __cxx_u128 operator^(const __cxx_u128 &o) const {
        __cxx_u128 r;
        r.lo = lo ^ o.lo, r.hi = hi ^ o.hi;
        return r;
    }
    __cxx_u128 operator+(const __cxx_u128 &o) const {
        __cxx_u128 r;
        r.lo = lo + o.lo;
        r.hi = hi + o.hi + (r.lo < lo ? 1ul : 0ul);
        return r;
    }
    __cxx_u128 operator-(const __cxx_u128 &o) const {
        __cxx_u128 r;
        r.lo = lo - o.lo;
        r.hi = hi - o.hi - (lo < o.lo ? 1ul : 0ul);
        return r;
    }
    __cxx_u128 operator*(const __cxx_u128 &o) const {
        unsigned long a0 = lo & 0xffffffffu, a1 = lo >> 32, b0 = o.lo & 0xffffffffu, b1 = o.lo >> 32;
        unsigned long p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
        unsigned long mid = (p00 >> 32) + (p01 & 0xffffffffu) + (p10 & 0xffffffffu);
        __cxx_u128 r;
        r.lo = (p00 & 0xffffffffu) | (mid << 32);
        r.hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32) + lo * o.hi + hi * o.lo;
        return r;
    }
    bool operator==(const __cxx_u128 &o) const { return lo == o.lo && hi == o.hi; }
    bool operator!=(const __cxx_u128 &o) const { return lo != o.lo || hi != o.hi; }
    bool operator<(const __cxx_u128 &o) const { return hi < o.hi || (hi == o.hi && lo < o.lo); }
    bool operator>(const __cxx_u128 &o) const { return o.hi < hi || (hi == o.hi && o.lo < lo); }
    bool operator<=(const __cxx_u128 &o) const { return hi < o.hi || (hi == o.hi && lo <= o.lo); }
    bool operator>=(const __cxx_u128 &o) const { return o.hi < hi || (hi == o.hi && o.lo <= lo); }
    __cxx_u128 &operator+=(const __cxx_u128 &o) { *this = *this + o; return *this; }
    __cxx_u128 &operator-=(const __cxx_u128 &o) { *this = *this - o; return *this; }
    __cxx_u128 &operator*=(const __cxx_u128 &o) { *this = *this * o; return *this; }
    __cxx_u128 &operator|=(const __cxx_u128 &o) { *this = *this | o; return *this; }
    __cxx_u128 &operator&=(const __cxx_u128 &o) { *this = *this & o; return *this; }
    __cxx_u128 &operator^=(const __cxx_u128 &o) { *this = *this ^ o; return *this; }
    __cxx_u128 &operator<<=(int s) { *this = *this << s; return *this; }
    __cxx_u128 &operator>>=(int s) { *this = *this >> s; return *this; }
};
