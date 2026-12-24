// Engine unit .text 0x800BB78C..0x800BB79C: fn_800BB78C sets the condition
// register only (cmplwi on r3, then cmplwi on r4) and returns; the caller
// branches on those flags. C cannot express the flags, so the result is the
// same two tests as a value: 0 when a is null, else whether b is null.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;

extern "C" s32 fn_800BB78C(void* a, void* b) {
    if (a == 0) {
        return 0;
    }
    return b == 0;
}
