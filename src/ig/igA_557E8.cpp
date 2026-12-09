// Engine unit .text 0x800557E8..0x80055860: setter forwards.
#include "ig/ig_types.h"

extern "C" void fn_80055750(igS8 value);

extern "C" void fn_800557E8(void* self) {
    fn_80055750(*(igS8*)((char*)self + 0x2A));
}

extern "C" void fn_80055810(void* self) {
    fn_80055750(*(igS8*)((char*)self + 0x2B));
}

extern "C" void fn_80055838(void* self) {
    fn_80055750(*(igS8*)((char*)self + 0x2C));
}
