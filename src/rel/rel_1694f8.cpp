// REL unit .text 0x1694F8..0x169634: fn_1_1694F8 stops the two
// sub-objects at +4/+8 (fn_1_1760E8/fn_1_16CD24 with the stored
// pointer). fn_1_169540 stamps arg1/arg2 into the singleton
// (+0x9E8/+0x9EC), pokes slot 0x1C then slot 0x20 (halved rate) on
// the singleton's +0x10 object allocator, stops any of the +4/+8/+0xC
// sub-objects (fn_1_172DF4/fn_1_16BF90/fn_1_16F22C), and adapts the
// rate at +0x14 toward min(arg1 - previous, 0x32): halved when the
// delta is below the rate, incremented by one when above.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_1760E8(void* obj);
extern void fn_1_16CD24(void* obj);
extern void fn_1_172DF4(void* obj);
extern void fn_1_16BF90(void* obj);
extern void fn_1_16F22C(void* obj);
}

struct Rel1694F8Big {
    u8 pad0[0x10];
    void* f10;
    u8 pad14[0x9D4];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel1694F8Big* lbl_1_bss_49064;

struct Rel1694F8Self {
    void* f0;
    void* f4;
    void* f8;
    void* fC;
    s32 f10;
    u32 f14;
};

typedef void* (*Rel1694F8Slot1C)(void* holder, s32 arg);
typedef void (*Rel1694F8Slot20)(void* holder, u32 rate);

extern "C" void fn_1_1694F8(Rel1694F8Self* self) {
    if (self->f4 != 0) {
        fn_1_1760E8(self->f4);
    }
    if (self->f8 != 0) {
        fn_1_16CD24(self->f8);
    }
}

extern "C" void fn_1_169540(Rel1694F8Self* self, s32 arg1, s32 arg2) {
    void* sub = lbl_1_bss_49064->f10;
    u32 delta;
    lbl_1_bss_49064->f9E8 = arg1;
    lbl_1_bss_49064->f9EC = arg2;
    if (sub != 0) {
        void* alloc = *(void**)((char*)sub + 4);
        ((Rel1694F8Slot1C)(*(void***)alloc)[0x1C / 4])(alloc, arg1);
    }
    if (self->f4 != 0) {
        fn_1_172DF4(self->f4);
    }
    if (self->f8 != 0) {
        fn_1_16BF90(self->f8);
    }
    if (self->fC != 0) {
        fn_1_16F22C(self->fC);
    }
    delta = (u32)(arg1 - self->f10);
    if (delta > 0x32) {
        delta = 0x32;
    }
    if (delta < self->f14) {
        self->f14 >>= 1;
    } else if (delta > self->f14) {
        self->f14 += 1;
    }
    if (sub != 0) {
        void* alloc = *(void**)((char*)sub + 4);
        ((Rel1694F8Slot20)(*(void***)alloc)[0x20 / 4])(alloc, self->f14 >> 1);
    }
    self->f10 = arg1;
}
