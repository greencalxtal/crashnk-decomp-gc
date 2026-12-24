// Engine unit .text 0x800EBFD4..0x800EBFFC (fn_800EBFD4): sets or clears flag bits at +0x14.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct FlagOwner {
    igU8 _00[0x14];
    igU32 flags; // 0x14
};

extern "C" void fn_800EBFD4(FlagOwner* self, igU32 mask, igU8 on) {
    if (on)
        self->flags |= mask;
    else
        self->flags &= ~mask;
}
