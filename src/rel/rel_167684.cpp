// REL unit .text 0x167684..0x167A78: constructor/seek helpers of the
// memory-card object. fn_1_167684 runs fn_1_165C18, installs the
// lbl_1_data_1E028 vtable, calls CARDInit on it and zeroes the state
// words (block size 0x2000 at +0x3C, index -1 at +0xAC).
// fn_1_167700 is a guarded teardown (slots 0x70/0x3C/0x10,
// fn_1_165C88, fn_80006E00 for a positive argument). fn_1_1677E0 sets
// the seek window when the offset is 32-aligned and the size is not
// huge. fn_1_16781C/fn_1_16782C store the error word at +0x1C and map
// it to a code at +0x18. fn_1_167960/fn_1_1679EC copy the seek word
// at +0x64 to +0xC8/+0xCC when slot 0xB8 or the byte at +0x68 is set.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef short s16;

extern "C" {
extern char lbl_1_data_1E028;
extern void CARDInit(void* arg);
extern void* fn_1_165C18(void* self, s32 arg1);
extern s32 fn_1_165CD0(void* self);
extern void fn_1_165C88(void* self, s32 arg);
extern void fn_80006E00(void* self);
}

struct Rel167684Obj {
    s32 f0;          // 0x00
    void* vt;        // 0x04
    u8 f8;           // 0x08
    u8 pad9[15];
    s32 f18;         // 0x18
    s32 f1C;         // 0x1C
    u8 pad20[12];
    s32 f2C;         // 0x2C
    s32 f30;         // 0x30
    s32 f34;         // 0x34
    s32 f38;         // 0x38
    s32 f3C;         // 0x3C
    s32 f40;         // 0x40
    s32 f44;         // 0x44
    u8 pad48[0x10];
    s32 f58;         // 0x58
    s32 f5C;         // 0x5C
    s32 f60;         // 0x60
    s32 f64;         // 0x64
    u8 f68;          // 0x68
    u8 pad69[0x43];
    s32 fAC;         // 0xAC
    u8 fB0;          // 0xB0
    u8 padB1[0x17];
    s32 fC8;         // 0xC8
    s32 fCC;         // 0xCC
};

typedef void (*Rel167684Slot70)(void*, s32);
typedef u8 (*Rel167684SlotB8)(void*);
typedef void (*Rel167684Slot3C)(void*);
typedef u8 (*Rel167684SlotB4)(void*);
typedef void (*Rel167684Slot10)(void*);
typedef s32 (*Rel167684Slot78)(void*);
typedef void (*Rel167684SlotD0)(void*, s32);

#define REL167684_VT(self) (*(void***)((char*)self + 4))

extern "C" void* fn_1_167684(Rel167684Obj* self, s32 arg1) {
    fn_1_165C18(self, arg1);
    self->vt = &lbl_1_data_1E028;
    self->f2C = 0;
    self->f58 = 0;
    CARDInit(&lbl_1_data_1E028);
    self->f30 = 0;
    self->f34 = 0;
    self->f3C = 0x2000;
    self->f40 = 0;
    self->f44 = 0;
    self->fB0 = 0;
    self->fAC = -1;
    self->f64 = 0;
    self->f68 = 0;
    return self;
}

extern "C" void* fn_1_167700(Rel167684Obj* self, s16 arg1) {
    if (self != 0) {
        self->vt = &lbl_1_data_1E028;
        fn_1_165CD0(self);
        ((Rel167684Slot70)REL167684_VT(self)[0x70 / 4])(self, 0);
        if (((Rel167684SlotB8)REL167684_VT(self)[0xB8 / 4])(self) != 0) {
            ((Rel167684Slot3C)REL167684_VT(self)[0x3C / 4])(self);
        }
        if (((Rel167684SlotB4)REL167684_VT(self)[0xB4 / 4])(self) != 0) {
            ((Rel167684Slot10)REL167684_VT(self)[0x10 / 4])(self);
        }
        fn_1_165C88(self, 0);
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_1677E0(Rel167684Obj* self, s32 arg1, u32 arg2) {
    if ((arg1 & 0x1F) == 0) {
        if (arg2 < (u32)-0x4000) {
            return;
        }
        self->f2C = arg1;
        self->f5C = 0x2000;
        self->f58 = arg1 + 0xA000;
        self->f60 = -self->f5C;
    }
}

extern "C" void fn_1_16781C(Rel167684Obj* self, s32 arg1) {
    self->f1C = 0;
    self->f18 = arg1;
}

extern "C" void fn_1_16782C(Rel167684Obj* self, s32 arg1) {
    self->f1C = arg1;
    switch (arg1) {
    case 0:
        self->f18 = 0;
        return;
    case -1:
        self->f18 = 1;
        return;
    case -2:
        self->f18 = 8;
        return;
    case -3:
        self->f18 = 6;
        return;
    case -4:
        self->f18 = 5;
        return;
    case -5:
        self->f18 = 7;
        return;
    case -6:
        self->f18 = 7;
        return;
    case -7:
        self->f18 = 0xC;
        return;
    case -8:
        self->f18 = 5;
        return;
    case -9:
        self->f18 = 0xB;
        return;
    case -10:
        self->f18 = 0xC;
        return;
    case -12:
        self->f18 = 0x13;
        return;
    case -13:
        self->f18 = 0xA;
        return;
    case -128:
        self->f18 = 7;
        return;
    default:
        self->f18 = 2;
        return;
    }
}

extern "C" s32 fn_1_167960(Rel167684Obj* self) {
    if (((Rel167684SlotB8)REL167684_VT(self)[0xB8 / 4])(self) == 0 && self->f68 == 0) {
        ((Rel167684Slot78)REL167684_VT(self)[0x78 / 4])(self);
        ((Rel167684SlotD0)REL167684_VT(self)[0xD0 / 4])(self, 0x13);
        return 0;
    }
    self->fC8 = self->f64;
    return 1;
}

extern "C" s32 fn_1_1679EC(Rel167684Obj* self) {
    if (((Rel167684SlotB8)REL167684_VT(self)[0xB8 / 4])(self) == 0 && self->f68 == 0) {
        ((Rel167684Slot78)REL167684_VT(self)[0x78 / 4])(self);
        ((Rel167684SlotD0)REL167684_VT(self)[0xD0 / 4])(self, 0x13);
        return 0;
    }
    self->fCC = self->f64;
    return 1;
}
