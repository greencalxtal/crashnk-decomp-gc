// Engine unit .text 0x80100904..0x80100948: store a word pair either in the
// object's inline slot or in the last element of the owner's pair array
// (retail fn_80100904, 1 function). Flags: cflags_engine in configure.py
// (GC/2.7). Equivalent: same instructions and length as retail except the
// last-element address folds the -8 into the scaled-index register
// (addi r3,r3,-8; add r3,r4,r3) where retail materialises it in r0
// (subi r0,r3,8; add r3,r4,r0); see docs/EQUIVALENT.md.
//
// The second argument register is overwritten by the owner load before any
// use; retail reads no caller value from it. The owner's count is volatile:
// retail loads it again in the array branch instead of reusing the value
// from the test.

typedef unsigned int u32;
typedef signed int s32;

struct Fn80100904Pair {
    u32 first;
    u32 second;
};

struct Fn80100904Owner {
    char _00[8];
    volatile s32 count;
    char _0C[4];
    Fn80100904Pair* base;
};

struct Fn80100904Self {
    char _00[0x10];
    Fn80100904Pair pair;
    char _18[0x18];
    unsigned char flag30;
    char _31[0xBF];
    Fn80100904Owner* owner;
};

extern "C" void fn_80100904(Fn80100904Self* self, void* unused, u32 a, u32 b) {
    if (self->owner->count == 0) {
        self->flag30 = 0;
        self->pair.second = b;
        self->pair.first = a;
    } else {
        Fn80100904Pair* elem = self->owner->base;
        elem = elem + self->owner->count - 1;
        elem->second = b;
        elem->first = a;
    }
}
