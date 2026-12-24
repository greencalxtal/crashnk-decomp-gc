// ig unit .text 0x80039148-0x80039250: lazily create the singleton string holder lbl_80232F90 and intern its text.
#include "ig/ig_object.h"

extern "C" {
void* fn_8004B0E8(igU32 size);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
void fn_8006BD54(void* block, void* header);
extern char lbl_80232F94;
extern void* lbl_80232F90;
extern igU32 lbl_802333A8;
extern char* lbl_801F5C3C;
}

extern "C" void** fn_80039148(void) {
    if (!lbl_80232F94) {
        lbl_80232F94 = 1;
        lbl_80232F90 = 0;
    }
    if (!lbl_80232F90) {
        void* o = fn_8004B0E8(4);
        if (o)
            *(void**)o = 0;
        lbl_80232F90 = o;
        if (lbl_802333A8 == 0) {
            igU32 pool = fn_80046988(0x10);
            if (pool)
                pool = fn_8004679C(pool);
            lbl_802333A8 = pool;
        }
        igU32 interned = fn_800468DC(lbl_802333A8, lbl_801F5C3C);
        char* old = *(char**)o;
        if (old) {
            igStringHeader* h = (igStringHeader*)(old - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        *(igU32*)o = interned;
    }
    return &lbl_80232F90;
}
