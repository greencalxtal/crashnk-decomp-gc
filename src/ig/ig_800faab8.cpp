// ig unit .text 0x800FAAB8-0x800FABAC
// fn_800FAAB8: calls virtual slot 0x50 of the object at +0x68 with +0x20 of self.
// fn_800FAAF8: returns the last (hi, lo) entry of the list at +0xF0; when the list
// is empty, it fills +0x28/+0x2C once (from +0x10/+0x14 or from the global at lbl_80233CF8).

#include "ig/ig_twins.h"

extern "C" {
extern struct Clock* lbl_80233CF8;
}

struct Inner {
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
    virtual void slot50(void* arg); // +0x50
};

struct Clock {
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
    virtual igU64 now(); // +0x5C
};

extern "C" void fn_800FAAB8(void* self) {
    igU8* s = (igU8*)self;
    Inner* inner = *(Inner**)(s + 0x68);
    if (inner)
        inner->slot50(s + 0x20);
}

extern "C" igU64 fn_800FAAF8(void* self) {
    igU8* s = (igU8*)self;
    igS32 count;
    igU8* list = *(igU8**)(s + 0xF0);
    count = *(igS32*)(list + 0x8);
    if (count == 0) {
        if (s[0x30] == 0) {
            if (s[0x18] != 0)
                *(igU64*)(s + 0x28) = *(igU64*)(s + 0x10);
            else
                *(igU64*)(s + 0x28) = lbl_80233CF8->now();
            s[0x30] = 1;
        }
        return *(igU64*)(s + 0x28);
    }
    return *(igU64*)(*(igU8**)(list + 0x10) + (count - 1) * 8);
}
