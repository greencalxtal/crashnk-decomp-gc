// ig unit .text 0x80021454-0x800214F0
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_types.h"

extern "C" {
int sprintf(char*, const char*, ...);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
extern void* lbl_802333A8;
}

// Inlined string-pool intern: the pool is created on first use.
static inline char* intern(const char* text) {
    if (!text)
        return 0;
    if (!lbl_802333A8) {
        void* pool = (void*)fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

extern "C" char lbl_801F13E8[];

// Signed byte to interned string.
extern "C" void fn_80021454(char** out, void* self, const signed char* value) {
    char buf[0x400];
    sprintf(buf, lbl_801F13E8, *value);
    *out = intern(buf);
}
