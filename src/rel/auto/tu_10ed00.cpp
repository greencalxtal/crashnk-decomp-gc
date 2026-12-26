// REL unit .text 0x10ED00..0x10F450: fn_1_10ED00 (HUD text-reader pass that
// fills the 0x140..0x1DC float block of the element), fn_1_10F2A4 (name
// dispatch for HUD property writes) and fn_1_10F3E0 (counted-reference setter
// for the element at +0x2C). Offsets, call targets and vtable slots come from
// the retail disassembly.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, vtable
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define VT4(o) (*(void***)((u8*)(o) + 4))

typedef void (*Fn2)(void*, void*);
typedef void (*Fn3)(void*, const void*, const void*);

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_1_6EE4(void* g, const void* name);
extern "C" s32 fn_1_1796E8(void* a);
extern "C" u32 fn_1_179734(void* a);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" void fn_1_179B38(void* src, s32 line, s32 column, u8* out, s32 size);
extern "C" void fn_1_10F8A8(void* self, const void* in, void* out);
extern "C" void fn_1_EA2F4(void* self, const char* key, const char* value);
extern "C" void fn_1_EA394(const char* value, s32* out);
extern "C" u8 fn_1_EA444(const char* value, f32* out2);
extern "C" void fn_1_EA4AC(const char* value, void* out);
extern "C" int strcmp(const char* a, const char* b);

extern "C" void* lbl_1_bss_E78;
extern "C" u8 lbl_1_data_16548[];
extern "C" u8 lbl_1_data_1664C[];
extern "C" f32 lbl_1_rodata_15F88;

static void addref(void* o) {
    if (o) W(o, 4) = W(o, 4) + 1;
}

static void rel(void* o) {
    if (o) {
        u32 c = W(o, 4) - 1;
        W(o, 4) = c;
        if ((c & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

// Vtable of the object at o+0 (reader objects), slot at byte offset off.
static void vcall0(void* o, u32 off, void* a) {
    ((Fn2)((*(void***)o)[off / 4]))(o, a);
}

// Vptr at +4 (HUD element layout).
static void slot3(void* o, u32 off, const void* a, const void* b) {
    ((Fn3)(VT4(o)[off / 4]))(o, a, b);
}

// One line of the text-reader pass: fetch line l of src into txt, convert it
// into dst through fn_1_10F8A8.
static void line(void* self, void* src, s32 l, void* dst, u8* txt) {
    fn_1_179B38(src, l, 0, txt, 0x28);
    fn_1_10F8A8(self, txt, dst);
}

extern "C" void fn_1_10ED00(void* self) {
    void* r31 = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_1664C);
    if (r31 == 0) return;

    if (fn_1_1796E8(r31) == 0x16 && fn_1_179734(r31) == 1 && fn_1_179780(r31, 0, 0) == 2) {
        f32 ab[8];   // ab[0..3] = stack +0x8, ab[4..7] = stack +0x18
        u8 txt[0x28];
        f32 one = lbl_1_rodata_15F88;
        for (s32 i = 0; i < 8; i++) ab[i] = one;

        line(self, r31, 1, (u8*)self + 0x30, txt);
        line(self, r31, 2, &ab[4], txt);
        line(self, r31, 3, &ab[0], txt);
        line(self, r31, 4, (u8*)self + 0x40, txt);
        line(self, r31, 5, (u8*)self + 0x70, txt);
        line(self, r31, 6, (u8*)self + 0x60, txt);
        line(self, r31, 7, (u8*)self + 0x50, txt);
        line(self, r31, 8, (u8*)self + 0x80, txt);
        line(self, r31, 9, (u8*)self + 0xA0, txt);
        line(self, r31, 0xA, (u8*)self + 0x90, txt);
        line(self, r31, 0xB, (u8*)self + 0xB0, txt);
        line(self, r31, 0xC, (u8*)self + 0x100, txt);
        line(self, r31, 0xD, (u8*)self + 0x110, txt);
        line(self, r31, 0xE, (u8*)self + 0x120, txt);
        line(self, r31, 0xF, (u8*)self + 0x130, txt);
        line(self, r31, 0x10, (u8*)self + 0xC0, txt);
        line(self, r31, 0x11, (u8*)self + 0xD0, txt);
        line(self, r31, 0x12, (u8*)self + 0xE0, txt);
        line(self, r31, 0x13, (u8*)self + 0xF0, txt);
        line(self, r31, 0x14, (u8*)self + 0x200, txt);
        line(self, r31, 0x15, (u8*)self + 0x210, txt);

        // Five copies of the +0x18 block at 0x140 and of the +0x8 block at 0x190.
        F(self, 0x140) = ab[4];
        F(self, 0x144) = ab[5];
        F(self, 0x148) = ab[6];
        F(self, 0x14C) = ab[7];
        F(self, 0x150) = ab[4];
        F(self, 0x154) = ab[5];
        F(self, 0x158) = ab[6];
        F(self, 0x15C) = ab[7];
        F(self, 0x160) = ab[4];
        F(self, 0x164) = ab[5];
        F(self, 0x168) = ab[6];
        F(self, 0x16C) = ab[7];
        F(self, 0x170) = ab[4];
        F(self, 0x174) = ab[5];
        F(self, 0x178) = ab[6];
        F(self, 0x17C) = ab[7];
        F(self, 0x180) = ab[4];
        F(self, 0x184) = ab[5];
        F(self, 0x188) = ab[6];
        F(self, 0x18C) = ab[7];
        F(self, 0x190) = ab[0];
        F(self, 0x194) = ab[1];
        F(self, 0x198) = ab[2];
        F(self, 0x19C) = ab[3];
        F(self, 0x1A0) = ab[0];
        F(self, 0x1A4) = ab[1];
        F(self, 0x1A8) = ab[2];
        F(self, 0x1AC) = ab[3];
        F(self, 0x1B0) = ab[0];
        F(self, 0x1B4) = ab[1];
        F(self, 0x1B8) = ab[2];
        F(self, 0x1BC) = ab[3];
        F(self, 0x1C0) = ab[0];
        F(self, 0x1C4) = ab[1];
        F(self, 0x1C8) = ab[2];
        F(self, 0x1CC) = ab[3];
        F(self, 0x1D0) = ab[0];
        F(self, 0x1D4) = ab[1];
        F(self, 0x1D8) = ab[2];
        F(self, 0x1DC) = ab[3];
    }

    fn_1_179630(r31, -1);
    vcall0(P(r31, 0), 0x2C, r31);
}

extern "C" void fn_1_10F2A4(void* self, const char* name, const char* val) {
    u8* tbl = lbl_1_data_16548;
    fn_1_EA2F4(self, name, val);
    if (strcmp(name, (const char*)(tbl + 0x124)) == 0) {
        fn_1_EA4AC(val, (u8*)self + 0x20);
    } else if (strcmp(name, (const char*)(tbl + 0x128)) == 0) {
        slot3(P(self, 0x24C), 0xC, name, val);
    } else if (strcmp(name, (const char*)(tbl + 0x130)) == 0) {
        for (s32 i = 0; i < 8; i++) {
            slot3(P(self, 0x250 + 4 * i), 0xC, tbl + 0x128, val);
        }
        fn_1_EA444(val, (f32*)((u8*)self + 0x220));
    } else if (strcmp(name, (const char*)(tbl + 0x138)) == 0) {
        fn_1_EA444(val, (f32*)((u8*)self + 0x228));
    } else if (strcmp(name, (const char*)(tbl + 0x148)) == 0) {
        fn_1_EA394(val, (s32*)((u8*)self + 0x230));
    }
}

extern "C" void fn_1_10F3E0(void* self, void* obj) {
    addref(obj);
    rel(P(self, 0x2C));
    P(self, 0x2C) = obj;
}
