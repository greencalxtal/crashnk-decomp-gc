// ig unit .text 0x800E5780-0x800E57E8

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igS32 s32;

// Forwards to virtual slot 0x3F4.
extern "C" void fn_800E5780(void* self) {
    (*(void (**)(void*))(*(u8**)self + 0x3F4))(self);
}

// Which frame metrics (see fn_800E592C) are supported.
extern "C" s32 fn_800E57AC(void* self, s32 metric) {
    s32 supported = 0;
    switch (metric) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x2A:
    case 0x3A:
    case 0x3B:
        supported = 1;
        break;
    }
    return supported;
}
