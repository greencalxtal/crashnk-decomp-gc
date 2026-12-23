// REL unit .text 0x17ED24..0x17EF10: fn_1_17ED24. Builds a temporary 0x24-byte object, reads
// its field at the context offset lbl_802329D0->off and destroys it again.
#include "rel/vv_particle.h"

extern "C" {
void fn_8006BD54(void* block, void* chunk);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_1F84C[];
}

// Handle to a counted string: the chunk header sits 8 bytes before the text.
struct StrRef {
    char* p;
    ~StrRef() {
        if (p) {
            u32* h = (u32*)(p - 8);
            if (--h[1] == 0) fn_8006BD54((void*)h[0], h);
        }
    }
};

struct B0 : ObjBase {
    StrRef f8;
    B0() {
        vt = lbl_1_data_1E2F8;
        f8.p = 0;
    }
    ~B0() { vt = lbl_1_data_1E2F8; }
};
struct B1 : B0 {
    RefT fC, f10;
    B1() {
        vt = lbl_80219D14;
        fC.p = 0;
        f10.p = 0;
    }
    ~B1() { vt = lbl_80219D14; }
};
struct B2 : B1 {
    u8 pad14[8];
    RefT f1C;
    B2() {
        vt = lbl_80218990;
        f1C.p = 0;
    }
    ~B2() { vt = lbl_80218990; }
};
struct D : B2 {
    RefT f20;
    D() {
        vt = lbl_1_data_1F84C;
        f20.p = 0;
    }
    ~D() { vt = lbl_1_data_1F84C; }
};

extern "C" u32 fn_1_17ED24() {
    D* o = new D;
    u32 value = *(u32*)((u8*)o + lbl_802329D0->off);
    delete o;
    return value;
}
