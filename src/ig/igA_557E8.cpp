// Engine unit .text 0x800557E8..0x80055860: setter forwards.
#include "ig/ig_types.h"

extern "C" void fn_80055750(void* self, void* a2, void* a3, igS8 value);

extern "C" void fn_800557E8(void* self, void* a2, void* a3) {
    fn_80055750(self, a2, a3, *(igS8*)((char*)self + 0x2A));
}

extern "C" void fn_80055810(void* self, void* a2, void* a3) {
    fn_80055750(self, a2, a3, *(igS8*)((char*)self + 0x2B));
}

extern "C" void fn_80055838(void* self, void* a2, void* a3) {
    fn_80055750(self, a2, a3, *(igS8*)((char*)self + 0x2C));
}
