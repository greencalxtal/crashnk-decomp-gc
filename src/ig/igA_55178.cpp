// Engine unit .text 0x80055178..0x800551F0: setter forwards.
#include "ig/ig_types.h"

extern "C" void fn_800550D0(void* self, void* a, void* b, igS32 value);

extern "C" void fn_80055178(void* self, void* a, void* b) {
    fn_800550D0(self, a, b, (igS8)*(igU8*)((char*)self + 0x27));
}

extern "C" void fn_800551A0(void* self, void* a, void* b) {
    fn_800550D0(self, a, b, (igS8)*(igU8*)((char*)self + 0x28));
}

extern "C" void fn_800551C8(void* self, void* a, void* b) {
    fn_800550D0(self, a, b, (igS8)*(igU8*)((char*)self + 0x29));
}
