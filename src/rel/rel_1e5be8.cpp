// REL unit .text 0x1E5BE8..0x1E6164: builds a temporary 0xB4-byte object to
// read one of its default words (the member offset held by the global object
// at +0x390), and that class's deleting destructor.
// Class layout names are placeholders.
#include "rel/vv_particle.h"

typedef signed short s16;

extern "C" {
void fn_80007024(void* array, void (*ctor)(), void (*dtor)(), u32 size, u32 count);
void fn_80006FAC(void* array, void (*dtor)(), u32 size, u32 count);
void fn_1_41280();
void fn_1_412F4();
void fn_1_128F8();
void fn_1_1E6164();
void fn_1_1E61D8();
void fn_1_1E61E4();
void fn_1_1E61F0();
void fn_1_1E61FC();
extern char lbl_1_data_2A348[];  // base class vtable
extern char lbl_1_data_2A430[];  // vtable
}

struct Obj {
    void** vt;     // +0x00
    u32 rc;        // +0x04
    u8 pad08[0x14];
    u32 a1[4];     // +0x1C
    u32 a2[4];     // +0x2C
    u32 a3[4];     // +0x3C
    RefT r4C;      // +0x4C
    u8 pad50[4];
    RefT r54[3];   // +0x54
    u8 pad60[0xC];
    RefT r6C[14];  // +0x6C
    u32 a4[4];     // +0xA4
};

static inline void release(RefT* r) {
    if (r) {
        Rt* o = r->p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
}

extern "C" Obj* fn_1_1E5D38(Obj* self, s16 flag) {
    if (self) {
        self->vt = (void**)lbl_1_data_2A430;
        fn_80006FAC(self->a4, fn_1_1E6164, 4, 4);
        release(&self->r6C[13]);
        release(&self->r6C[12]);
        release(&self->r6C[11]);
        release(&self->r6C[10]);
        release(&self->r6C[9]);
        release(&self->r6C[8]);
        release(&self->r6C[7]);
        release(&self->r6C[6]);
        release(&self->r6C[5]);
        release(&self->r6C[4]);
        release(&self->r6C[3]);
        release(&self->r6C[2]);
        release(&self->r6C[1]);
        release(&self->r6C[0]);
        if (self) {
            self->vt = (void**)lbl_1_data_2A348;
            release(&self->r54[2]);
            release(&self->r54[1]);
            release(&self->r54[0]);
            release(&self->r4C);
            fn_80006FAC(self->a3, fn_1_128F8, 4, 4);
            fn_80006FAC(self->a2, fn_1_412F4, 4, 4);
            fn_80006FAC(self->a1, fn_1_41280, 4, 4);
        }
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" u32 fn_1_1E5BE8() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xB4, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = (void**)lbl_1_data_2A348;
        fn_80007024(obj->a1, fn_1_1E61FC, fn_1_41280, 4, 4);
        fn_80007024(obj->a2, fn_1_1E61F0, fn_1_412F4, 4, 4);
        fn_80007024(obj->a3, fn_1_1E61E4, fn_1_128F8, 4, 4);
        obj->r4C.p = 0;
        obj->r54[0].p = 0;
        obj->r54[1].p = 0;
        obj->r54[2].p = 0;
        obj->vt = (void**)lbl_1_data_2A430;
        obj->r6C[0].p = 0;
        obj->r6C[1].p = 0;
        obj->r6C[2].p = 0;
        obj->r6C[3].p = 0;
        obj->r6C[4].p = 0;
        obj->r6C[5].p = 0;
        obj->r6C[6].p = 0;
        obj->r6C[7].p = 0;
        obj->r6C[8].p = 0;
        obj->r6C[9].p = 0;
        obj->r6C[10].p = 0;
        obj->r6C[11].p = 0;
        obj->r6C[12].p = 0;
        obj->r6C[13].p = 0;
        fn_80007024(obj->a4, fn_1_1E61D8, fn_1_1E6164, 4, 4);
    }
    u32 value = *(u32*)((char*)obj + lbl_802329D0->off);
    fn_1_1E5D38(obj, 1);
    return value;
}
