// Engine unit .text 0x800722D8..0x80072378: format a 64-bit value and
// intern the text in the engine string pool (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm (the two words of the value are passed in r5/r6).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_802333A8;
extern char lbl_801FDA18[];
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C();
void* fn_800468DC(void* pool, const char* text);
igS32 sprintf(char* buf, const char* fmt, ...);
}

// r4 is the field (unused): the value pointer comes in r5.
extern "C" void fn_800722D8(void** out, void* field, igS64* value) {
    char buf[0x404];
    sprintf(buf, lbl_801FDA18, *value);
    void* interned;
    if (buf != 0) {
        if (lbl_802333A8 == 0) {
            igU32 pool = fn_80046988(0x10);
            if (pool != 0)
                pool = fn_8004679C();
            lbl_802333A8 = (void*)pool;
        }
        interned = fn_800468DC(lbl_802333A8, buf);
    } else {
        interned = 0;
    }
    *out = interned;
}
