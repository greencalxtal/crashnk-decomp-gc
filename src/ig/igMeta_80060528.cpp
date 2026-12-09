// Engine unit .text 0x80060528..0x80060534: scaled index of a 14-bit field.
#include "ig/ig_types.h"

extern "C" igU32 fn_80060528(void* self) {
    return (*(igU32*)((char*)self + 0x38) & 0x3FFF) << 2;
}
