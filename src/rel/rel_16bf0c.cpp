// REL unit .text 0x16BF0C..0x16C1C8: fn_1_16BF0C removes a key from
// the word array at self+0x30 (count at +0x34) by shifting the tail
// left with memmove. fn_1_16BF90 is the per-frame ship decision:
// advance the list iterator at self->0x10, then by state at +4 and
// the singleton clock at +0x9E8 either stop (fn_1_16BA30), ship via
// fn_1_16C764/fn_1_170B24, or defer through fn_1_171908 (with the
// fn_1_16C6B0 touch at state 4 inside the 0x3E8 window).
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_169A60(void** out, void* list);
extern void fn_1_169A54(void** out, void* list);
extern void fn_1_16B2A4(void* mgr);
extern void fn_1_16B4CC(void* stream);
extern void fn_1_16BA30(void* mgr, s32 arg);
extern u8 fn_1_16C1C8(void* mgr);
extern void fn_1_16C6B0(void* mgr);
extern void fn_1_16C764(void* mgr, void* node, void* entry, u32 flag);
extern void fn_1_16E650(void* obj);
extern void fn_1_170B24(void* node, void* stream, u8 arg, s32 flag);
extern void* fn_1_171094(void* node, void* stream);
extern u8 fn_1_171680(void* node);
extern void fn_1_171868(void* node, u8 arg);
extern void fn_1_171908(void* node);
extern void* memmove(void* dst, const void* src, u32 n);
}

struct Rel16BF0CBig {
    u8 pad0[4];
    void* f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[4];
    void* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel16BF0CBig* lbl_1_bss_49064;

struct Rel16BF0CWrap {
    void* f0;
    void* f4;
    void* f8;
};

struct Rel16BF0CNode {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[3];
    s32 f14;
    u8 pad18[0x6A];
    u16 f82;
};

struct Rel16BF0CStream {
    void* f0;
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 pad14[0x30];
    void* f40slot;
};

struct Rel16BF0CObj {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[4];
    Rel16BF0CWrap* f10;
    u8 pad14[8];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28;
    u8 pad29[7];
    s32* f30;
    u32 f34;
};

extern "C" void fn_1_16BF0C(Rel16BF0CObj* self, u32 arg1) {
    u32 count = self->f34;
    u32 i;
    for (i = 0; i < count; i++) {
        if ((u32)self->f30[i] == arg1) {
            memmove(&self->f30[i], &self->f30[i + 1], (count - i - 1) * 4);
            self->f34 -= 1;
            return;
        }
    }
}

extern "C" s32 fn_1_16BF90(Rel16BF0CObj* self) {
    Rel16BF0CWrap* wrap = self->f10;
    Rel16BF0CBig* big = lbl_1_bss_49064;
    void* first;
    void* probe;
    void* var;
    s32 now;
    fn_1_169A60(&first, wrap->f4);
    wrap->f8 = first;
    fn_1_169A54(&probe, wrap->f4);
    if (wrap->f8 == probe) {
        var = 0;
    } else {
        var = *(void**)((char*)wrap->f8 + 8);
    }
    now = big->f9E8;
    if (self->f4 == 0) {
        return 0;
    }
    if (fn_1_16C1C8(self) == 0) {
        fn_1_16BA30(self, self->f8);
        return 0;
    }
    if (var == 0) {
        if (big->f10 != 0) {
            fn_1_16E650((void*)big->f10);
        }
        return 0;
    }
    if (self->f4 == 2 && (u32)(now - self->f20) > 0x3E8) {
        fn_1_16B2A4(self);
        self->f20 = now;
    }
    fn_1_171868(var, self->f28);
    if (self->f4 >= 2 && (u32)(now - ((Rel16BF0CNode*)var)->f14) > (u32)-0x15A0) {
        fn_1_16BA30(self, 1);
        return 0;
    }
    if (self->f4 != 4) {
        fn_1_171908(var);
        return 1;
    }
    if ((u32)(now - ((Rel16BF0CNode*)var)->f14) < 0x3E8) {
        fn_1_16C6B0(self);
    }
    if (((Rel16BF0CNode*)var)->f10 != 0
        || (u32)(now - self->f20) < (u32)(0x3E8 / (u32)self->f1C)) {
        fn_1_171908(var);
        return 1;
    }
    self->f20 = now;
    fn_1_16B4CC(big->f18);
    {
        Rel16BF0CNode* node = (Rel16BF0CNode*)var;
        u32 t6 = node->f82;
        u32 t6_2 = t6 >> 31;
        u32 t5 = (t6 << 28) - t6_2;
        u32 idx = ((t5 << 4) | (t5 >> 28)) + t6_2;
        void* entry = *(void**)((char*)node + idx * 4 + 0x40);
        *(s32*)((char*)entry + 0x10) = 0;
        *(s32*)((char*)entry + 0xC) = 0;
        fn_1_16C764(self, node, entry, t6_2);
    }
    if (fn_1_171680(var) == 0) {
        fn_1_16BA30(self, 2);
        return 0;
    }
    fn_1_171094(var, big->f18);
    fn_1_170B24(var, big->f18, self->f28, 1);
    return 1;
}
