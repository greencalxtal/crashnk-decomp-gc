// ig unit .text 0x800D7F3C..0x800D8010 (fn_800D7F3C): creates a 0x30-byte helper object,
// reads one word through the context offset at +0x390 and releases the helper again.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_class.h"
#include "ig/ig_named_chain.h"

extern "C" {
extern char lbl_80209F78[];
extern char lbl_80211118[];
extern char lbl_80210FAC[];
}

extern "C" void* fn_800D7F3C(void) {
    void* o = __nw__8igObjectFUlP12igMemoryPool(0x30, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(void**)o = lbl_80209F78;
        *(void**)o = lbl_80211118;
        *(void**)o = lbl_80210FAC;
        *(igU32*)((char*)o + 8) = 0;
    }
    /* the context offset is read before the null test, as in retail */
    void* result = *(void**)((char*)o + *(igU32*)((char*)lbl_802329D0 + 0x390));
    if (o) {
        *(void**)o = lbl_80210FAC;
        void* held = *(void**)((char*)o + 8);
        if (held) {
            igS32* rc = (igS32*)((char*)held + 4);
            *rc -= 1;
            if (!(*rc & 0x7FFFFF)) {
                fn_800590E4((igObject*)held);
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
