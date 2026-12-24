// ig unit .text 0x800CCF78-0x800CCFB4
// Engine unit (1 function): drops its first argument and forwards the other
// seven to fn_800CB130.
#include "ig/ig_types.h"

extern "C" {
void fn_800CB130(void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10, igS32* stride);
}

extern "C" void fn_800CCF78(void* unused, void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10, igS32* stride) {
    (void)unused;
    fn_800CB130(self, fmt, width, height, size, out10, stride);
}
