// ig unit (fn_8012FD24): stores the 64-bit tick value at +0x38.
#include "global.h"

extern "C" void fn_8012FD24(void* self, s32 unused, u64 v) {
    (void)unused;
    *(u64*)((u8*)self + 0x38) = v;
}
