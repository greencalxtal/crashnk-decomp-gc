// ig unit .text 0x800481C8-0x80048268
// Engine unit: formats a 64-bit value and interns the string (fn_800481C8).
#include "ig/ig_types.h"

extern "C" {
extern char lbl_801F7F90[];
extern void* lbl_802333A8;
int sprintf(char*, const char*, ...);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
}

extern "C" void fn_800481C8(void** out, void* field, igS64* value) {
    char buf[0x404];
    sprintf(buf, lbl_801F7F90, *value);
    void* interned;
    if (buf != 0) {
        if (lbl_802333A8 == 0) {
            igU32 pool = fn_80046988(0x10);
            if (pool != 0)
                pool = (igU32)fn_8004679C((void*)pool);
            lbl_802333A8 = (void*)pool;
        }
        interned = fn_800468DC(lbl_802333A8, buf);
    } else {
        interned = 0;
    }
    *out = interned;
}
