// Engine unit .text 0x80070FF8..0x800710F0: parse an unsigned byte from text
// and intern a formatted byte (2 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern char lbl_801FD5A0[]; /* "%u%n" */
extern char lbl_801FD5A8[]; /* "%u" */
extern void* lbl_802333A8;  /* interned-string pool, created on first use */

igU32 fn_80046988(igS32 size);
igU32 fn_8004679C();
void* fn_800468DC(void* pool, const char* text);
igS32 sscanf(const char* text, const char* fmt, ...);
igS32 sprintf(char* buf, const char* fmt, ...);
}

// The first argument is unused by the body (retail keeps r3 untouched and
// parses r5 into the r4 destination); it is kept so the ABI is the retail one.
extern "C" igS32 fn_80070FF8(void* unused, igU8* out, const char* text) {
    igS32 value = 0;
    igS32 consumed = 0;
    sscanf(text, lbl_801FD5A0, &value, &consumed);
    *out = (igU8)value;
    return consumed;
}

// r4 is the field (unused): the value pointer comes in r5.
extern "C" void fn_80071058(void** out, void* field, igU8* value) {
    char buf[0x404];
    sprintf(buf, lbl_801FD5A8, *value);
    if (lbl_802333A8 == 0) {
        void* pool = (void*)fn_80046988(0x10);
        if (pool)
            pool = (void*)fn_8004679C();
        lbl_802333A8 = pool;
    }
    *out = fn_800468DC(lbl_802333A8, buf);
}
