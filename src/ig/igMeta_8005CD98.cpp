// Engine unit .text 0x8005CD98..0x8005CDA4: scaled index of a 14-bit field.
#include "ig/ig_types.h"

extern "C" igU32 fn_8005CD98(void* self) {
    return (*(igU32*)((char*)self + 0x40) & 0x3FFF) << 2;
}
