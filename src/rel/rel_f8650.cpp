// REL unit .text 0xF8650..0xF8700 (carved from the end of auto/tu_0f7748).
//
// Deleting destructor of the object whose vtable is lbl_1_data_14960: releases
// the two objects held at +0x88 / +0x90, calls its own virtual at vtable offset
// 0x1C, then the base destructor fn_1_EE914.

typedef unsigned long u32;

extern "C" {
extern char lbl_1_data_14960[];
void fn_1_EE914(void* self, int flag);
void fn_80006E00(void* p);
}

// vtable pointer at +4 in both types
struct Ref_F8650 {
    u32 x0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void release(); // 0x24
};

struct Self_F8650 {
    u32 x0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void shutdown(); // 0x1C
};

extern "C" void* fn_1_F8650(void* self, short flag) {
    if (self != 0) {
        *(char**)((char*)self + 4) = lbl_1_data_14960;
        Ref_F8650* b = *(Ref_F8650**)((char*)self + 0x90);
        if (b != 0) {
            b->release();
        }
        Ref_F8650* a = *(Ref_F8650**)((char*)self + 0x88);
        if (a != 0) {
            a->release();
        }
        ((Self_F8650*)self)->shutdown();
        fn_1_EE914(self, 0);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
