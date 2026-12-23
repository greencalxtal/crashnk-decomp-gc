// REL unit .text 0x1E9808..0x1E9938: create-read-delete of a 0x14-byte SplitRegister object.
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_1_data_2B004[];
extern char lbl_1_data_2B2F8[];
}

#pragma always_inline on
struct RefZ {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    RefZ() { p = 0; }
    ~RefZ() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct Base : ObjBase {
    Base() { vt = (void**)lbl_1_data_2B004; }
};

// Only stores the vtable; its members live in Obj so the store precedes them.
struct Mid : Base {
    Mid() { vt = (void**)lbl_1_data_2B2F8; }
};

struct Obj : Mid {
    RefZ r8, rC, r10;
    ~Obj() { vt = (void**)lbl_1_data_2B2F8; }
};

extern "C" u32 fn_1_1E9808() {
    Obj* obj = new Obj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
