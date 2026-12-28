// REL unit .text 0x1663B0..0x167550: memory-card operations over the
// virtual interface whose vtable pointer sits at self+4, sharing the
// guard prologue (slot 0xB4 zero -> slot 0x78 then slot 0xD0 with code
// 4; slot 0xB8 tested against 0 -> slot 0x78, slot 0xD0 with 0x10 or
// 0x11) and the tail (byte at +8 set -> return 1, else fn_1_165CD0).
// Operations: CARDDeleteAsync (state 0xA), CARDGetAttributes-backed
// attribute set (0x11), CARDCreateAsync (0xC), the fn_1_167C50 mount
// path (0xF/0x14), direct callback kicks (0xD/0xE), the seek clamp
// fn_1_166BD4 with fn_8018B070, the file-info read fn_1_166DC8,
// fn_1_1671D8 CARDFormatAsync (0x13), and the probe state machine
// fn_1_167450. Slot 0xD4 is an error notify called with 1-3 arguments.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

typedef void (*Rel1663B0Callback)(s32 result, s32 channel);

extern "C" {
extern s32 CARDDeleteAsync(s32 channel, s32 index, Rel1663B0Callback cb);
extern s32 CARDCreateAsync(s32 channel, s32 index, s32 size, void* buf, Rel1663B0Callback cb);
extern s32 CARDFormatAsync(s32 channel, Rel1663B0Callback cb, void** arg);
extern s32 CARDProbeEx(s32 channel, void* a, void* b);
extern s32 CARDGetAttributes(s32 channel, s32 index, u8* attr);
extern s32 fn_8018A864(s32 channel, s32 index, void* buf);
extern s32 fn_8018B070(void* buf, s32 a, s32 b, s32 c, Rel1663B0Callback cb);
extern s32 CARDGetStatus(s32 channel, s32 index, void* info);
extern s32 CARDSetAttributesAsync(s32 channel, s32 index, u8 attr, Rel1663B0Callback cb);
extern s32 fn_1_165CD0(void* self);
extern s32 fn_1_167AA8(void* self, void* a, s32* index, s32 arg);
extern s32 fn_1_167C50(void* self);
extern void fn_1_167CD4(void* self, s32 flag);
extern void fn_1_167D2C(s32 result, s32 channel);
}

struct Rel1663B0Obj {
    void* f0;        // 0x00
    void* vt;        // 0x04
    u8 f8;           // 0x08
    u8 pad9[3];
    s32 fC;          // 0x0C
    s32 f10;         // 0x10
    u8 pad14[0x1C];
    s32 f30;         // 0x30
    s32 f34;         // 0x34
    s32 f38;         // 0x38
    s32 f3C;         // 0x3C
    u8 pad40[0x10];
    s32 f50;         // 0x50
    s32 f54;         // 0x54
    s32 f58;         // 0x58
    s32 f5C;         // 0x5C
    s32 f60;         // 0x60
    u32 f64;         // 0x64
    u8 pad68[0x50];
    s32 fB8;         // 0xB8
};

extern "C" Rel1663B0Obj* lbl_1_bss_48EE0;

struct Rel1663B0Info {
    u8 pad0[0x20];
    s32 f20;         // 0x20
};

struct Rel1663B0Entry {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
};

typedef u8 (*Rel1663B0SlotB4)(void*);
typedef u8 (*Rel1663B0SlotB8)(void*);
typedef s32 (*Rel1663B0Slot78)(void*);
typedef void (*Rel1663B0SlotD0)(void*, s32);
typedef void (*Rel1663B0SlotD4_1)(void*);
typedef void (*Rel1663B0SlotD4_2)(void*, s32);
typedef void (*Rel1663B0SlotD4_3)(void*, s32, void*);
typedef u32 (*Rel1663B0Slot88)(void*);
typedef u32 (*Rel1663B0Slot8C)(void*);
typedef s32 (*Rel1663B0Slot9C)(void*, u32);
typedef u32 (*Rel1663B0Slot4C)(void*);
typedef void (*Rel1663B0Slot68)(void*);
typedef void (*Rel1663B0Slot6C)(void*, s32, s32);

#define REL1663B0_VT(self) (*(void***)((char*)self + 4))
#define REL1663B0_B4(self) ((Rel1663B0SlotB4)REL1663B0_VT(self)[0xB4 / 4])(self)
#define REL1663B0_B8(self) ((Rel1663B0SlotB8)REL1663B0_VT(self)[0xB8 / 4])(self)
#define REL1663B0_78(self) ((Rel1663B0Slot78)REL1663B0_VT(self)[0x78 / 4])(self)
#define REL1663B0_D0(self, code) ((Rel1663B0SlotD0)REL1663B0_VT(self)[0xD0 / 4])(self, code)
#define REL1663B0_GUARD_B4(self) \
    if (REL1663B0_B4(self) == 0) { REL1663B0_78(self); REL1663B0_D0(self, 4); return 0; }
#define REL1663B0_GUARD_B8_NE(self) \
    if (REL1663B0_B8(self) != 0) { REL1663B0_78(self); REL1663B0_D0(self, 0x10); return 0; }
#define REL1663B0_GUARD_B8_EQ(self) \
    if (REL1663B0_B8(self) == 0) { REL1663B0_78(self); REL1663B0_D0(self, 0x11); return 0; }
#define REL1663B0_TAIL(self) \
    if (self->f8 != 0) { return 1; } \
    return fn_1_165CD0(self);

extern "C" s32 fn_1_1663B0(Rel1663B0Obj* self, s32 arg1) {
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_NE(self)
    self->f30 = 0xA;
    self->f34 = 0;
    if (CARDDeleteAsync(self->fC, arg1, fn_1_167D2C) < 0) {
        self->f30 = 0;
        ((Rel1663B0SlotD4_1)REL1663B0_VT(self)[0xD4 / 4])(self);
        return 0;
    }
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_1664EC(Rel1663B0Obj* self, s32 arg1, s32 arg2) {
    s32 r;
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_NE(self)
    if ((arg2 & 3) == 3) {
        REL1663B0_78(self);
        REL1663B0_D0(self, 2);
        return 0;
    }
    r = fn_8018A864(self->fC, arg1, (char*)self + 0xB4);
    if (r < 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    ((Rel1663B0Slot68)REL1663B0_VT(self)[0x68 / 4])(self);
    fn_1_167CD4(self, arg2 & 1);
    return 1;
}

extern "C" s32 fn_1_166670(Rel1663B0Obj* self, s32 arg1, u32 arg2) {
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_NE(self)
    if (((Rel1663B0Slot88)REL1663B0_VT(self)[0x88 / 4])(self) < arg2
        && ((Rel1663B0Slot8C)REL1663B0_VT(self)[0x8C / 4])(self) >= 1) {
        REL1663B0_78(self);
        REL1663B0_D0(self, 0xB);
        return 0;
    }
    self->f30 = 0xC;
    self->f34 = 0;
    if (CARDCreateAsync(self->fC, arg1, ((Rel1663B0Slot9C)REL1663B0_VT(self)[0x9C / 4])(self, arg2), (char*)self + 0xB4, fn_1_167D2C) < 0) {
        self->f30 = 0;
        ((Rel1663B0SlotD4_1)REL1663B0_VT(self)[0xD4 / 4])(self);
        return 0;
    }
    ((Rel1663B0Slot68)REL1663B0_VT(self)[0x68 / 4])(self);
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_166854(Rel1663B0Obj* self) {
    s32 r;
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_EQ(self)
    self->f30 = 0xF;
    self->f34 = 0;
    r = fn_1_167C50(self);
    if (r != 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_166990(Rel1663B0Obj* self, s32 arg1, s32 arg2) {
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_EQ(self)
    self->f30 = 0xD;
    self->f34 = 0;
    self->f50 = arg1;
    self->f54 = arg2;
    fn_1_167D2C(self->fC, 0);
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_166AA4(Rel1663B0Obj* self, s32 arg1, s32 arg2) {
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_EQ(self)
    self->f30 = 0xE;
    self->f34 = 0;
    self->f50 = arg1;
    self->f54 = arg2;
    ((Rel1663B0Slot6C)REL1663B0_VT(self)[0x6C / 4])(self, self->f50, self->f54);
    fn_1_167D2C(self->fC, 0);
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_166BD4(Rel1663B0Obj* self, s32 mode, u32 arg2) {
    u32 cap;
    u32 t;
    u32 m;
    u32 result;
    s32 r;
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_EQ(self)
    cap = ((Rel1663B0Slot4C)REL1663B0_VT(self)[0x4C / 4])(self);
    if (mode == 2) {
        self->f64 += arg2;
    } else if (mode == 3) {
        self->f64 = cap - arg2;
    } else {
        self->f64 = arg2;
    }
    t = self->f64;
    m = cap;
    if (t < cap) {
        m = t;
    }
    if (m != 0) {
        result = t < cap ? t : cap;
    } else {
        result = 0;
    }
    self->f64 = result;
    if ((s32)self->f64 < self->f60 || (s32)self->f64 >= self->f60 + self->f5C) {
        self->f30 = 0x10;
        self->f34 = 0;
        self->f60 = self->f5C * ((s32)self->f64 / self->f5C);
        r = fn_8018B070((char*)lbl_1_bss_48EE0 + 0xB4, lbl_1_bss_48EE0->f58, lbl_1_bss_48EE0->f5C, lbl_1_bss_48EE0->f60, fn_1_167D2C);
        if (r != 0) {
            lbl_1_bss_48EE0->f30 = -1;
            ((Rel1663B0SlotD4_3)REL1663B0_VT(lbl_1_bss_48EE0)[0xD4 / 4])(lbl_1_bss_48EE0, r, &lbl_1_bss_48EE0);
            return 0;
        }
    }
    return 1;
}

extern "C" s32 fn_1_166DC8(Rel1663B0Obj* self) {
    Rel1663B0Info info;
    s32 r;
    REL1663B0_GUARD_B4(self)
    if (REL1663B0_B8(self) == 0) {
        return 0;
    }
    r = CARDGetStatus(self->fC, self->fB8, &info);
    if (r < 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    return info.f20;
}

extern "C" s32 fn_1_166EB8(Rel1663B0Obj* self, s32 arg1, Rel1663B0Entry* arg2) {
    s32 index;
    u8 attr;
    s32 r;
    REL1663B0_GUARD_B4(self)
    r = fn_1_167AA8(self, (void*)arg1, &index, 0);
    if (r != 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    r = CARDGetAttributes(self->fC, index, &attr);
    if (r != 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    attr = attr & 0xFB;
    if (arg2->f2 != 0) {
        attr |= 0x10;
    }
    if (arg2->f3 != 0) {
        attr |= 8;
    }
    self->f30 = 0x11;
    self->f34 = 0;
    if (CARDSetAttributesAsync(self->fC, index, attr, fn_1_167D2C) < 0) {
        self->f30 = 0;
        ((Rel1663B0SlotD4_1)REL1663B0_VT(self)[0xD4 / 4])(self);
        return 0;
    }
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_167084(Rel1663B0Obj* self, s32 arg1, Rel1663B0Entry* arg2) {
    s32 index;
    u8 attr;
    s32 r;
    REL1663B0_GUARD_B4(self)
    r = fn_1_167AA8(self, (void*)arg1, &index, 0);
    if (r != 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    r = CARDGetAttributes(self->fC, index, &attr);
    if (r != 0) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        return 0;
    }
    arg2->f0 = 1;
    arg2->f1 = 1;
    arg2->f2 = (attr >> 4) & 1;
    arg2->f3 = (attr >> 3) & 1;
    arg2->f4 = 0;
    arg2->f5 = 1;
    return 1;
}

extern "C" s32 fn_1_1671D8(Rel1663B0Obj* self) {
    REL1663B0_GUARD_B4(self)
    REL1663B0_GUARD_B8_NE(self)
    self->f30 = 0x13;
    self->f34 = 0;
    if (CARDFormatAsync(lbl_1_bss_48EE0->fC, fn_1_167D2C, (void**)&lbl_1_bss_48EE0) < 0) {
        self->f30 = 0;
        ((Rel1663B0SlotD4_1)REL1663B0_VT(self)[0xD4 / 4])(self);
        return 0;
    }
    REL1663B0_TAIL(self)
}

extern "C" s32 fn_1_167310(Rel1663B0Obj* self) {
    if (REL1663B0_B4(self) == 0) {
        return 1;
    }
    if (REL1663B0_B8(self) != 0) {
        self->f30 = 0x14;
        self->f34 = 0;
        if (fn_1_167C50(self) != 0) {
            self->f30 = 0;
            ((Rel1663B0SlotD4_1)REL1663B0_VT(self)[0xD4 / 4])(self);
            return 0;
        }
        if (self->f8 != 0) {
            return 1;
        }
        return fn_1_165CD0(self);
    }
    return 1;
}

extern "C" s32 fn_1_1673DC(Rel1663B0Obj* self) {
    if (self->fC == -1 && self->f10 == -1) {
        REL1663B0_78(self);
        ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, -3);
        return 0;
    }
    return 1;
}

extern "C" s32 fn_1_167450(Rel1663B0Obj* self) {
    s32 r;
    if (self->f30 == 2 && self->f34 == 0) {
        r = CARDProbeEx(self->fC, (char*)self + 0x38, (char*)self + 0x3C);
        if (r == 0) {
            if (self->f3C == 0x2000) {
                self->f34 += 1;
                fn_1_167D2C(self->fC, 0);
            } else {
                self->f30 = -1;
                REL1663B0_D0(self, 7);
            }
        } else if (r != -1) {
            self->fC = -1;
            self->f10 = -1;
            self->f30 = -1;
            ((Rel1663B0SlotD4_2)REL1663B0_VT(self)[0xD4 / 4])(self, r);
        }
    }
    s32 state = self->f30;
    if (state == -1) {
        self->f30 = 0;
    }
    return state;
}
