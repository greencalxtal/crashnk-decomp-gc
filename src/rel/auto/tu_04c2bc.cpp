// main_rel unit .text 0x4C2BC-0x4C3E4
#include "global.h"

// Embedded object at +0x14 of the constructed object (vtable slots 0xC, 0x10).
class Member {
public:
    virtual void v08();
    virtual void v0c();
    virtual void v10();
};

struct RefObj {
    void* vtable;
    u32 refs;
};

struct Obj4C2BC {
    void* owner;
    u8 b4;
    u8 b5;
    u8 pad6[6];
    s32 fC;
    s32 f10;
    void* memberVtable;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
};

extern "C" {
extern char lbl_1_data_AAC0[];
void fn_800590E4(void* p);
RefObj* fn_80070994(void* arg);
long long fn_1_4C3F8(void);
}

static inline void Release(RefObj*& p) {
    if (p != 0) {
        if ((--p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
    p = 0;
}

extern "C" Obj4C2BC* fn_1_4C2BC(Obj4C2BC* self, void* owner) {
    self->owner = owner;
    self->b4 = 0;
    self->b5 = 0;
    self->fC = 3;
    self->f10 = 2;
    self->memberVtable = lbl_1_data_AAC0;
    self->f18 = 1;
    self->f1C = 1;
    self->f20 = 45000;
    self->f24 = 60000;

    RefObj* ref = 0;
    ref = fn_80070994(0);
    fn_1_4C3F8();
    ((Member*)&self->memberVtable)->v0c();
    ((Member*)&self->memberVtable)->v10();
    Release(ref);
    return self;
}
