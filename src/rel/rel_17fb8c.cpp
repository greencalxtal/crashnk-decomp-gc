// REL unit .text 0x17FB8C..0x17FD74: fn_1_17FB8C. Builds a temporary 0x48-byte object, reads
// its field at the context offset lbl_802329D0->off and destroys it again.
#include "rel/vv_particle.h"

extern "C" {
void fn_8006BD54(void* block, void* chunk);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_1F62C[];
extern void* lbl_80213808[];
extern void* lbl_1_data_1F5BC[];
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
    RefT fC;
    B1() {
        vt = lbl_1_data_1F62C;
        fC.p = 0;
    }
    ~B1() { vt = lbl_1_data_1F62C; }
};
struct B2 : B1 {
    RefT f10, f14, f18;
    B2() {
        vt = lbl_80213808;
        f10.p = 0;
        f14.p = 0;
        f18.p = 0;
    }
    ~B2() { vt = lbl_80213808; }
};
struct D : B2 {
    u8 pad1C[0x48 - 0x1C];
    D() { vt = lbl_1_data_1F5BC; }
    ~D() { vt = lbl_1_data_1F5BC; }
};

extern "C" u32 fn_1_17FB8C() {
    D* o = new D;
    u32 value = *(u32*)((u8*)o + lbl_802329D0->off);
    delete o;
    return value;
}
