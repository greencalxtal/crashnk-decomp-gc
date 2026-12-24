// ig unit .text 0x80039250-0x800392F8: intern a string into self+0xC, releasing the old one.
#include "ig/ig_object.h"

extern "C" {
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, igS32 text);
void fn_8006BD54(void* block, void* header);
extern igU32 lbl_802333A8;
}

extern "C" void fn_80039250(void* self, igS32 value) {
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, value);
    char* old = *(char**)((char*)self + 0xC);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *(igU32*)((char*)self + 0xC) = interned;
}
