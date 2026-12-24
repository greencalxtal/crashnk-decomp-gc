// ig unit .text 0x80039420-0x80039518: set (or clear and free) the singleton holder's string.
#include "ig/ig_object.h"

extern "C" {
void** fn_80039148(void);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
void fn_8006BD54(void* block, void* header);
void fn_8004B2E0(void* p);
extern igU32 lbl_802333A8;
}

static void releaseStr(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" void fn_80039420(char* a) {
    if (!a) {
        char* obj = (char*)*fn_80039148();
        if (!obj)
            return;
        releaseStr(*(char**)obj);
        fn_8004B2E0(obj);
        return;
    }
    char* obj = (char*)*fn_80039148();
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, a);
    releaseStr(*(char**)obj);
    *(igU32*)obj = interned;
}
