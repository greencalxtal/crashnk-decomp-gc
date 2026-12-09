// Engine unit .text 0x800528DC..0x800528E8: scaled index of a 14-bit field.
#include "ig/ig_types.h"

extern "C" igU32 fn_800528DC(void* self) {
    return (*(igU32*)((char*)self + 0x4C) & 0x3FFF) << 2;
}
