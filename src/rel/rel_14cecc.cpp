// REL unit .text 0x14CECC..0x14D034: field setters on the object whose
// word arrays live at +0xDC, +0xFC and +0x11C:
//   fn_1_14CECC stores its two arguments at +0xCC/+0xD0 and returns 1;
//   fn_1_14CEDC stores at +0xD4/+0xD8/+0x13C and fills eight entries of
//     the three arrays (0, 1, 0), returning 1;
//   fn_1_14CF20 stores three arguments into entry `index` of the arrays
//     and returns 1.
// fn_1_14CF3C calls fn_1_145614, installs the lbl_1_data_1D258 vtable at
// +4, stores fn_1_165D30(arg) at +0x1C, sets the byte at +0x18, copies
// lbl_1_data_1D228 (0x20 bytes) to +0xAC through fn_1_13A368 and returns
// self. fn_1_14CFAC (null-safe) installs the same vtable, releases the
// +0x1C object through its vtable +8 slot and clears it, calls
// fn_1_145778(self, 0), calls fn_80006E00(self) when its short argument
// is positive, and returns self.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1D258;
extern char lbl_1_data_1D228;
void* fn_1_145614(void* self, void* a);
void* fn_1_165D30(void* arg);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_145778(void* self, int arg);
void fn_80006E00(void* self);
}

struct Rel14CECCSelf {
    u8 pad0[0xCC];
    void* fCC;              // 0xCC
    void* fD0;              // 0xD0
    void* fD4;              // 0xD4
    void* fD8;              // 0xD8
    u32 arrDC[8];           // 0xDC
    u32 arrFC[8];           // 0xFC
    u32 arr11C[8];          // 0x11C
    void* f13C;             // 0x13C
};

struct Rel14CF3CSelf {
    u8 pad0[4];
    void* vptr;             // 0x04
    u8 pad8[0x18 - 8];
    u8 f18;                 // 0x18
    u8 pad19[3];
    void* f1C;              // 0x1C
    u8 pad20[0xAC - 0x20];
    char bufAC[0x20];       // 0xAC
};

extern "C" int fn_1_14CECC(Rel14CECCSelf* self, void* a, void* b) {
    self->fCC = a;
    self->fD0 = b;
    return 1;
}

extern "C" int fn_1_14CEDC(Rel14CECCSelf* self, void* a, void* b, void* c) {
    self->fD4 = a;
    self->fD8 = b;
    self->f13C = c;
    for (int i = 0; i < 8; i++) {
        self->arrDC[i] = 0;
        self->arrFC[i] = 1;
        self->arr11C[i] = 0;
    }
    return 1;
}

extern "C" int fn_1_14CF20(Rel14CECCSelf* self, int index, void* a, void* b, void* c) {
    self->arrDC[index] = (u32)a;
    self->arrFC[index] = (u32)b;
    self->arr11C[index] = (u32)c;
    return 1;
}

extern "C" void* fn_1_14CF3C(Rel14CF3CSelf* self, void* arg) {
    fn_1_145614(self, arg);
    self->vptr = &lbl_1_data_1D258;
    self->f1C = fn_1_165D30(arg);
    self->f18 = 1;
    fn_1_13A368(self->bufAC, &lbl_1_data_1D228, 0x20);
    return self;
}

struct Rel14CFACObjBase {
    void* f0;               // 0x00
};

struct Rel14CFACObj : Rel14CFACObjBase {
    virtual void destroy(); // vtable +0x08, vptr at +0x04
};

extern "C" void* fn_1_14CFAC(Rel14CF3CSelf* self, short flags) {
    if (self != 0) {
        self->vptr = &lbl_1_data_1D258;
        if (self->f1C != 0) {
            ((Rel14CFACObj*)self->f1C)->destroy();
            self->f1C = 0;
        }
        fn_1_145778(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
