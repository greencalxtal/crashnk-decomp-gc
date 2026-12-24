// main_rel unit .text 0x330C4-0x33138
//
// fn_1_330C4: constructor of a 0x1C-byte record. Stores the first argument at
// +0, a vtable at +4, halfword 7 at +8 and the other four arguments at
// +0xC..+0x18, then runs the base init fn_1_3416C and returns self.
// Retail stores the vtable three times (1D70, 362C, 3840); only the last store
// survives, the first two are kept to mirror the asm.
//
// Argument types are unknown: the words are passed through as u32.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

extern "C" {
extern void* lbl_1_data_1D70[];
extern void* lbl_1_data_362C[];
extern void* lbl_1_data_3840[];
void* fn_1_3416C(void* self);
}

struct Ctor330 {
    u32 f00;        // 0x00
    void** vtbl;    // 0x04
    u16 f08;        // 0x08
    u8 pad0A[2];
    u32 f0C;        // 0x0C
    u32 f10;        // 0x10
    u32 f14;        // 0x14
    u32 f18;        // 0x18
};

extern "C" Ctor330* fn_1_330C4(Ctor330* self, u32 a, u32 b, u32 c, u32 d, u32 e) {
    self->f00 = a;
    self->vtbl = lbl_1_data_1D70;
    self->f08 = 7;
    self->vtbl = lbl_1_data_362C;
    self->f0C = b;
    self->vtbl = lbl_1_data_3840;
    self->f10 = c;
    self->f14 = d;
    self->f18 = e;
    fn_1_3416C(self);
    return self;
}
