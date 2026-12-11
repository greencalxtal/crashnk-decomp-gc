// Engine unit .text 0x8003C9AC..0x8003CA0C: a 64-bit time conversion and a
// small constant pair.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_8003C9AC scales OSGetTime() by 8000 and divides by the bus-clock derived
// tick count; fn_8003CA00 returns a two-word constant. Flags: cflags_engine
// in configure.py (GC/2.7).

typedef unsigned int u32;
typedef unsigned long long u64;

// The vendored SDK headers cannot be included from an engine unit (the repo
// include/dolphin/types.h shadows the SDK one), so the two OS facts this unit
// needs are spelled out: the public OSGetTime symbol and the bus clock word
// the retail code reads at 0x800000F8.
extern "C" u64 OSGetTime();

struct Pair {
    u32 first;
    u32 second;
};

extern "C" long long fn_8003C9AC() {
    u64 t = OSGetTime();
    u32 busClock = *(volatile u32*)0x800000F8;
    u32 divisor = (busClock >> 2) / 125000;
    long long scaled = (long long)(t * 8000ULL);
    return scaled / (long long)divisor;
}

extern "C" Pair fn_8003CA00() {
    Pair p;
    p.first = 0;
    p.second = 0x14;
    return p;
}
