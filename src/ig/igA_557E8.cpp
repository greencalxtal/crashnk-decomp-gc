// Engine unit .text 0x800557E8..0x80055860: setter forwards. Each passes
// its three arguments through to fn_80055750 and adds the mode byte at
// +0x2A/+0x2B/+0x2C of the first one as the fourth argument.
#include "ig/ig_types.h"

extern "C" igS32 fn_80055750(void* self, void* a, void* b, igS32 which);

extern "C" igS32 fn_800557E8(void* self, void* a, void* b) {
    return fn_80055750(self, a, b, (igS8)*(igU8*)((char*)self + 0x2A));
}

extern "C" igS32 fn_80055810(void* self, void* a, void* b) {
    return fn_80055750(self, a, b, (igS8)*(igU8*)((char*)self + 0x2B));
}

extern "C" igS32 fn_80055838(void* self, void* a, void* b) {
    return fn_80055750(self, a, b, (igS8)*(igU8*)((char*)self + 0x2C));
}
