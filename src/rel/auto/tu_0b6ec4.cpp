// REL unit .text 0xB6EC4..0xB6F0C: sets the direction; one-shot flag at 0x94.
#include "global.h"

extern "C" void fn_1_B6EC4(char* self, f32* dir) {
    *(f32*)(self + 0x80) = dir[0];
    *(f32*)(self + 0x84) = dir[1];
    *(f32*)(self + 0x88) = dir[2];
    *(f32*)(self + 0x8C) = dir[3];
}

extern "C" s32 fn_1_B6EE8(char* self) {
    if (*(u8*)(self + 0x94) != 0) {
        return 0;
    }
    *(u8*)(self + 0x94) = 1;
    return 1;
}
