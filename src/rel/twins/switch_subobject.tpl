//@ reference: fn_1_EC54
// reports the size and address of one sub-object of a container
#include "rel/twins.h"
extern "C" s32 ${name}(char* self, s32 mode, s32* size, s32* address) {
    switch (mode) {
    case 0:
        *size = 12;
        *address = (s32)(self + 0x11944);
        return 1;
    case 1:
        *size = 0x11940;
        *address = (s32)(self + 4);
        return 1;
    case 2:
        *size = 0x4C2C0;
        *address = *(s32*)(self + 0x1195C);
        return 1;
    default:
        return 0;
    }
}
