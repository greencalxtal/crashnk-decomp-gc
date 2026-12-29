// Engine unit .text 0x8003CA1C..0x8003CB1C: long-timer helpers.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_8003CA1C asks the object (vtable slot 0x54) for a 64-bit tick count and
// turns it into seconds (quotient + remainder / 1e9). fn_8003CAAC returns the
// cached elapsed value when the cached flag is set, else the difference
// between the base and the sum of the cache and a fresh virtual read
// (slot 0x88). Names are local placeholders: only offsets and vtable slots are
// verified from retail. Flags: cflags_engine in configure.py (GC/2.7).
// PORT builds use sum minus base (the sign the port's timer needs).

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

struct VObject {
    void** vtable;   // 0x00
};

struct Timer {
    u32 w00;   // 0x00
    u32 w04;   // 0x04
    u32 w08;   // 0x08
    u32 w0C;   // 0x0C
    u32 w10;   // 0x10
    u32 w14;   // 0x14
    u32 w18;   // 0x18
    u32 w1C;   // 0x1C
    u8 b20;    // 0x20
};

static inline u64 join(u32 hi, u32 lo) {
    return ((u64)hi << 32) | lo;
}

extern "C" double fn_8003CA1C(void* o) {
    u64 (*read)(void*) = (u64 (*)(void*))((VObject*)o)->vtable[0x54 / 4];
    long long v = (long long)read(o);
    long long q = v / 1000000000LL;
    long long r = v % 1000000000LL;
    return (double)q + (double)r / 1000000000.0;
}

extern "C" u64 fn_8003CAAC(Timer* t) {
    if (t->b20 != 0) {
        return join(t->w10, t->w14);
    }
    u64 (*read)(void*) = (u64 (*)(void*))((VObject*)t)->vtable[0x88 / 4];
    u64 v = read(t);
    u64 sum = join(t->w10, t->w14) + v;
#ifdef PORT
    return sum - join(t->w08, t->w0C);
#else
    return join(t->w08, t->w0C) - sum;
#endif
}
