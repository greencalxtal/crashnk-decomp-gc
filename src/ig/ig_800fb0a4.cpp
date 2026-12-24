// ig unit .text 0x800FB0A4-0x800FB190
// fn_800FB0A4: when fn_800FB190 says so, runs the two sub-object hooks (vtable slot 0x78)
// and fn_800FAD98; otherwise forwards to fn_801362B8. fn_800FB148 sets or clears one flag
// bit of the byte at +0x40; fn_800FB188 reads that byte.

#include "ig/ig_twins.h"

extern "C" {
igU8 fn_800FB190(void* self);
void fn_800FB27C(void* self, void* other);
void fn_800FB310(void* self, void* other);
void fn_800FAD98(void* self, void* other);
igS32 fn_801362B8(void* a, void* b);
}

struct Hook {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void set(igU32 arg); // +0x78
};

extern "C" void fn_800FB0A4(void* self, void* other) {
    igU8* s = (igU8*)self;
    if (fn_800FB190(self) == 0) {
        fn_801362B8(other, self);
        return;
    }
    fn_800FB27C(self, other);
    fn_800FB310(self, other);
    (*(Hook**)(s + 0xB0))->set(*(igU32*)(s + 0x30));
    (*(Hook**)(s + 0xB4))->set(*(igU32*)(s + 0x34));
    fn_800FAD98(self, other);
}

extern "C" void fn_800FB148(void* self, igS32 idx, igU8 flag) {
    if (idx >= 8)
        return;
    igU8* f = (igU8*)self + 0x40;
    if (flag != 0)
        *f = (igU8)(*f | (1 << idx));
    else
        *f = (igU8)(*f & ~(1 << idx));
}

extern "C" igU8 fn_800FB188(void* self) {
    return *((igU8*)self + 0x40);
}
