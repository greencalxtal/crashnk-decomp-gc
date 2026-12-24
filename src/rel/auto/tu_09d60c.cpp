// REL unit .text 0x9D60C..0x9D678 (Kart physics).
// fn_1_9D60C: factory. Allocates a 0xB0-byte object (align 0x11), stores its
// size word at +4, and hands the three arguments to the constructor fn_1_9D6B0
// (returns the object itself). The null check guards only the constructor call.
#include "fake_tgmath.h"

typedef unsigned int u32;

extern "C" {
void* fn_1_236D64(int size, int align);
void* fn_1_9D6B0(void* self, void* a, void* b, void* c);
}

extern "C" void* fn_1_9D60C(void* a, void* b, void* c) {
    u32* o = (u32*)fn_1_236D64(0xB0, 0x11);
    o[1] = 0xB0;
    if (o == 0) {
        return o;
    }
    return fn_1_9D6B0(o, a, b, c);
}
