// Engine unit .text 0x800569A0..0x800569A8: accessor returning a field.
#include "ig/ig_types.h"

extern "C" igS32 fn_800569A0(void* self) {
    return *(igS32*)((char*)self + 0x34);
}
