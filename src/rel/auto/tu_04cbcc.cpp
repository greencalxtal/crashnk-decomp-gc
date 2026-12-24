// main_rel unit .text 0x4CBCC-0x4CBF0
#include "global.h"

struct Rand {
    u8 pad0[8];
    u32 seed;
};

extern "C" u32 fn_1_4CBCC(Rand* self) {
    self->seed = (self->seed * 0x41C64E6D + 0x3039) & 0x7FFFFFFF;
    return self->seed;
}
