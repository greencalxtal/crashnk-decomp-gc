// Engine unit .text 0x800BC568..0x800BC574: fn_800BC568, stores the low 16 bits
// of its second argument as a 32-bit word at +0x10 of the object.

#include "ig/ig_types.h"

extern "C" void fn_800BC568(void* self, igU32 value) {
    *(igU32*)((char*)self + 0x10) = (igU16)value;
}
