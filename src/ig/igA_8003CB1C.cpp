// Engine unit .text 0x8003CB1C..0x8003CDA4: timer helpers (continues
// igA_8003CA1C.cpp, same Timer layout).
//
// EQUIVALENT, not matching (see the EQUIVALENT doc).
//
// Timer: base (0x08) is the last clock read, elapsed (0x10) accumulates while
// running, limit (0x18) is the value elapsed is reset to, stopped (0x20) is the
// stopped flag. The clock is virtual slot 0x88 (64-bit ns ticks), slot 0x5C
// returns a 64-bit ns count that fn_8003CB1C converts to seconds, slot 0x78
// takes a 64-bit ns count (fn_8003CD44 passes seconds * 1e9). Names are
// placeholders; only offsets and vtable slots are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

struct VObject {
    void** vtable;   // 0x00
};

struct Timer {
    void** vtable;   // 0x00
    u32 w04;         // 0x04
    u64 base;        // 0x08
    u64 elapsed;     // 0x10
    u64 limit;       // 0x18
    u8 stopped;      // 0x20
};

typedef u64 (*ReadFn)(void*);
typedef void (*SetFn)(void*, u64);

static inline u64 readClock(Timer* t) {
    return ((ReadFn)t->vtable[0x88 / 4])(t);
}

extern "C" double fn_8003CB1C(void* o) {
    long long v = (long long)((ReadFn)((VObject*)o)->vtable[0x5C / 4])(o);
    long long r = v % 1000000000LL;
    long long q = v / 1000000000LL;
    return (double)q + (double)r / 1000000000.0;
}

extern "C" void fn_8003CBAC(Timer* t) {
    if (t->stopped != 0) {
        t->stopped = 0;
        t->base = readClock(t);
    }
}

extern "C" void fn_8003CC00(Timer* t) {
    if (t->stopped == 0) {
        u64 now = readClock(t);
        t->elapsed = t->elapsed + (now - t->base);
        t->stopped = 1;
    }
}

extern "C" void fn_8003CC74(Timer* t) {
    t->elapsed = t->limit;
    if (t->stopped == 0) {
        t->base = readClock(t);
    }
}

extern "C" void fn_8003CCD0(Timer* t) {
    t->stopped = 1;
    t->elapsed = t->limit;
}

extern "C" void fn_8003CCEC(Timer* t) {
    t->stopped = 0;
    t->elapsed = t->limit;
    t->base = readClock(t);
}

extern "C" void fn_8003CD44(Timer* t, double seconds) {
    u64 ns = (u64)(1000000000.0 * seconds);
    ((SetFn)t->vtable[0x78 / 4])(t, ns);
}

extern "C" void fn_8003CD98(Timer* t, u64 v) {
    t->limit = v;
}
