// ig unit .text 0x8001F204-0x8001F2B0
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

extern "C" char lbl_801F0F38[];

// Bool to interned string.
extern "C" void fn_8001F204(char** out, void* self, const igU8* value) {
    char buf[0x400];
    char* base = lbl_801F0F38;
    sprintf(buf, base + 0x18, *value ? base + 8 : base + 0x10);
    *out = intern(buf);
}
