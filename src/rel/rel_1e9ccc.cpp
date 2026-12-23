// REL unit .text 0x1E9CCC..0x1E9E2C: create-read-delete of a 0x14-byte SplitDispatcher object.
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_80205C78[];
extern char lbl_8021F7B8[];
extern char lbl_1_data_2B0F0[];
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

// The *Vt bases only store the vtable, so the store precedes the members.
struct BaseVt : ObjBase {
    BaseVt() { vt = (void**)lbl_80205C78; }
};

struct Base : BaseVt {
    RefZ r8;
    ~Base() { vt = (void**)lbl_80205C78; }
};

struct MidVt : Base {
    MidVt() { vt = (void**)lbl_8021F7B8; }
};

struct Mid : MidVt {
    RefZ rC, r10;
    ~Mid() { vt = (void**)lbl_8021F7B8; }
};

struct Obj : Mid {
    Obj() { vt = (void**)lbl_1_data_2B0F0; }
    ~Obj() { vt = (void**)lbl_1_data_2B0F0; }
};

extern "C" u32 fn_1_1E9CCC() {
    Obj* obj = new Obj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
