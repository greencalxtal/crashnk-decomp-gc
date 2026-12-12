// Engine unit .text 0x80054B30..0x80054C0C: binds a name and the array
// parameters into a meta field and refreshes its buffer (fn_80054B30).
#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_802333A8;
}

extern "C" igU32 fn_80046988(igS32 size);
extern "C" igU32 fn_8004679C(void* self);
extern "C" char* fn_800468DC(igU32 pool, const char* value, ...);
extern "C" void fn_80054C0C(void* self);
extern "C" void fn_80054CEC(void* self, void** value);

extern "C" void fn_80054B30(void* self, const char* name, igS32 a2, igS32 a3,
                            igS32 a4) {
    char* interned;
    if (!name) {
        interned = 0;
    } else {
        if (lbl_802333A8 == 0) {
            igU32 pool = fn_80046988(0x10);
            if (pool)
                pool = fn_8004679C((void*)pool);
            lbl_802333A8 = pool;
        }
        interned = fn_800468DC(lbl_802333A8, name);
    }
    char* value = interned;
    fn_80054CEC(self, (void**)&value);
    if (value) {
        igStringHeader* h = (igStringHeader*)(value - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block);
    }
    *(igS32*)((char*)self + 0x1C) = a2;
    *(igS32*)((char*)self + 8) = a3;
    *(igS32*)((char*)self + 0x18) = a4;
    fn_80054C0C(self);
}
