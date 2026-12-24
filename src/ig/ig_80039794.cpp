// ig unit .text 0x80039794-0x8003965C: intern a string into self+0x28, releasing the old one; returns the argument.
#include "ig/ig_object.h"

extern "C" {
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
void fn_8006BD54(void* block, void* header);
extern igU32 lbl_802333A8;
}

extern "C" char* fn_80039794(char* self, char* a) {
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, a);
    char* old = *(char**)(self + 0x28);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *(igU32*)(self + 0x28) = interned;
    return a;
}
