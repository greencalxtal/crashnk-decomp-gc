//@ reference: fn_1_259098
// An accessor on a 0x24-byte object: returns field 0x20 when the flag is set,
// otherwise field 0x1C when it is non-zero, otherwise field 0x20 (1 copy).
#include "rel/twins.h"

extern "C" u32 ${name}(void* self, int flag) {
    if (flag) {
        return *(u32*)((char*)self + 0x20);
    }
    u32 value = *(u32*)((char*)self + 0x1c) ? *(u32*)((char*)self + 0x1c)
                                           : *(u32*)((char*)self + 0x20);
    return value;
}
