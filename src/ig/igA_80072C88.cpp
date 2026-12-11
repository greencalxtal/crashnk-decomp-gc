// Engine unit .text 0x80072C88..0x80072D20: format a 16-bit value and
// intern the text in the engine string pool (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_802333A8;
extern char lbl_801FDC58[];
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C();
void* fn_800468DC(void* pool, const char* text);
igS32 sprintf(char* buf, const char* fmt, ...);
}

// r4 is the field (unused): the value pointer comes in r5.
extern "C" void fn_80072C88(void** out, void* field, igU16* value) {
    char buf[0x404];
    sprintf(buf, lbl_801FDC58, *value);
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
