// ig unit .text 0x800459B0-0x80045A48
// Engine unit (1 function): format an unsigned value and intern the text in
// the engine string pool (same code as fn_80071934).
#include "ig/ig_types.h"

extern "C" {
extern void* lbl_802333A8;
extern char lbl_801F7A70[];
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
void* fn_800468DC(void* pool, const char* text);
igS32 sprintf(char* buf, const char* fmt, ...);
}

static inline void* intern(const char* text) {
    if (!text)
        return 0;
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool != 0)
            pool = fn_8004679C(pool);
        lbl_802333A8 = (void*)pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

extern "C" void fn_800459B0(void** out, void* field, igU32* value) {
    char buf[0x400];
    sprintf(buf, lbl_801F7A70, *value);
    *out = intern(buf);
}
