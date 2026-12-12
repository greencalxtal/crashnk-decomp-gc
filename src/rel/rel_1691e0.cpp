// REL unit .text 0x1691E0..0x169420: builds up to three sub-objects
// from the parameter block arg1 depending on its mode word at +0:
// mode != 3 builds the fn_1_1724E0 object (0x50 alloc, stack args
// f3C / &local / f40 byte, local from fn_1_1789D0 overridden by
// lbl_1_bss_490A8 for mode 1 or arg1+4/+8 otherwise); mode != 0
// builds the fn_1_16A300 object (0x40 alloc, one stack arg, local
// from arg1 for mode 3 or lbl_1_bss_490A0 otherwise); a nonzero byte
// at arg1+0x4C builds the fn_1_16ED98 object (0x18 alloc). Allocs go
// through slot 0x1C of the holder at self+0. Also stamps arg2/arg3
// into the singleton at +0x9E8/+0x9EC and calls fn_1_169420,
// fn_1_178A14 (arg1+8 halfword) and fn_1_176764 first.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_169420(void* self);
extern void fn_1_178A14(u16 value);
extern void fn_1_1789D0(void* out);
extern void fn_1_176764(void* obj, s32 a, s32 b);
extern void* fn_1_1724E0(void* a, void* b, s32 c, s32 d, s32 e, s32 f, void* g, s32 h,
                         s32 stack8, void* stackC, s32 stack10);
extern void* fn_1_16A300(void* a, void* b, s32 c, s32 d, s32 e, s32 f, void* g, s32 h,
                         void* stack8);
extern void* fn_1_16ED98(void* a, void* b, s32 c, s32 d);
}

struct Rel1691E0Pair {
    s32 f0;
    u16 f4;
};

extern "C" Rel1691E0Pair lbl_1_bss_490A0;
extern "C" Rel1691E0Pair lbl_1_bss_490A8;

struct Rel1691E0Big {
    u8 pad0[0x10];
    void* f10;
    u8 pad14[0x9D4];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel1691E0Big* lbl_1_bss_49064;

struct Rel1691E0Params {
    s32 f0;          // 0x00 mode
    s32 f4;          // 0x04
    u16 f8;          // 0x08
    u16 padA;
    s32 fC;          // 0x0C
    s32 f10;         // 0x10
    s32 f14;         // 0x14
    u8 pad18[0x18];
    s32 f30;         // 0x30
    s32 f34;         // 0x34
    s32 f38;         // 0x38
    s32 f3C;         // 0x3C
    u8 f40;          // 0x40
    u8 pad41[3];
    s32 f44;         // 0x44
    s32 f48;         // 0x48
    u8 f4C;          // 0x4C
    u8 pad4D[3];
    s32 f50;         // 0x50
    s32 f54;         // 0x54
};

struct Rel1691E0Self {
    void* f0;        // 0x00 allocator holder
    void* f4;        // 0x04
    void* f8;        // 0x08
    void* fC;        // 0x0C
    s32 f10;         // 0x10
    s32 f14;         // 0x14
};

typedef void* (*Rel1691E0Slot1C)(void* holder, u32 size);
#define REL1691E0_ALLOC(holder, size) \
    ((Rel1691E0Slot1C)(*(void***)holder)[0x1C / 4])(holder, size)

extern "C" s32 fn_1_1691E0(Rel1691E0Self* self, Rel1691E0Params* arg1, s32 arg2, s32 arg3) {
    Rel1691E0Pair local;
    void* r;
    void* alloc;
    fn_1_169420(self);
    fn_1_178A14(arg1->f8);
    lbl_1_bss_49064->f9E8 = arg2;
    lbl_1_bss_49064->f9EC = arg3;
    fn_1_176764(lbl_1_bss_49064, arg1->fC, arg1->f10);
    if (arg1->f0 != 3) {
        fn_1_1789D0(&local);
        if (arg1->f0 == 1) {
            local = lbl_1_bss_490A8;
        } else {
            local.f0 = arg1->f4;
            local.f4 = arg1->f8;
        }
        alloc = self->f0;
        r = REL1691E0_ALLOC(alloc, 0x50);
        if (r != 0) {
            r = fn_1_1724E0(alloc, alloc, arg1->f34, arg1->f38, arg1->f14, arg1->f44,
                            (char*)arg1 + 0x18, arg1->f30, arg1->f3C, &local, arg1->f40);
        }
        self->f4 = r;
    }
    if (arg1->f0 != 0) {
        fn_1_1789D0(&local);
        if (arg1->f0 == 3) {
            local.f0 = arg1->f4;
            local.f4 = arg1->f8;
        } else {
            local = lbl_1_bss_490A0;
        }
        alloc = self->f0;
        r = REL1691E0_ALLOC(alloc, 0x40);
        if (r != 0) {
            r = fn_1_16A300(alloc, alloc, arg1->f34, arg1->f38, arg1->f14, arg1->f48,
                            (char*)arg1 + 0x18, arg1->f30, &local);
        }
        self->f8 = r;
    }
    if (arg1->f4C != 0) {
        alloc = self->f0;
        r = REL1691E0_ALLOC(alloc, 0x18);
        if (r != 0) {
            r = fn_1_16ED98(alloc, alloc, arg1->f54, arg1->f50);
        }
        self->fC = r;
    }
    self->f10 = arg2;
    self->f14 = 0;
    return 1;
}
