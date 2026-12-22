// Engine unit .text 0x80057B94..0x80057C3C: interns a string into the engine
// pool and stores it in the slot at +8, releasing the old value
// (fn_80057B94).
#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_802333A8;
}

extern "C" igU32 fn_80046988(igS32 size);
extern "C" igU32 fn_8004679C(igU32);
extern "C" igU32 fn_800468DC(igU32 pool, igS32 value);

extern "C" void fn_80057B94(void* self, igS32 value) {
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    char* old = *(char**)((char*)self + 8);
    igU32 interned = fn_800468DC(lbl_802333A8, value);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *(igU32*)((char*)self + 8) = interned;
}
