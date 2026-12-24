// main_rel unit .text 0x36B70-0x36DD4
#include "dolphin/types.h"

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);  // 0x2C
};

struct Owned {
    Allocator* allocator;  // 0x00
};

struct Obj {
    char unk0[0xC];
    void* unkC;       // 0x0C
    Owned* items[11];  // 0x10..0x38
};

extern "C" {
extern Owned* lbl_1_bss_1FE10;
void fn_1_9DEC0(void* p);
void fn_1_13AE44(void* p, int flags);
void fn_1_8AEB8(void* p, int flags);
void fn_1_36B00(void);
void fn_80006E00(void* p);
}

static inline void release(Owned* p) {
    fn_1_13AE44(p, -1);
    p->allocator->free(p);
}

extern "C" Obj* fn_1_36B70(Obj* self, s16 flags) {
    if (self != 0) {
        if (self->unkC != 0) {
            fn_1_9DEC0(self->unkC);
        }
        release(self->items[0]);
        release(self->items[1]);
        release(self->items[2]);
        release(self->items[3]);
        release(self->items[4]);
        release(self->items[5]);
        release(self->items[6]);
        release(self->items[7]);
        release(self->items[8]);
        release(self->items[9]);
        release(self->items[10]);
        if (lbl_1_bss_1FE10 != 0) {
            Allocator* allocator = lbl_1_bss_1FE10->allocator;
            fn_1_8AEB8(lbl_1_bss_1FE10, -1);
            allocator->free(lbl_1_bss_1FE10);
            lbl_1_bss_1FE10 = 0;
        }
        fn_1_36B00();
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
