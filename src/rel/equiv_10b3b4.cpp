// REL unit .text 0x10B3B4..0x10BB5C (HUD: speedometer, minimap, loading):
// fn_1_10B3B4 sets up the minimap/radar draw: it fetches the render objects
// for the widget, configures the 0x18..0x24 float block, the quad and the
// five fn_80144990 quaternion corners, binds the texture objects through
// fn_8005B9F8/fn_80148xxx and walks the draw list.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_10b3b4.s); engine
// callees use the signatures of their decompiled units (igA_800A66FC.cpp).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)
#define VT(o, slot) (*(void**)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_4604;
extern "C" u8 lbl_1_bss_4610[];
extern "C" u8 lbl_1_rodata_15EE0[];
extern "C" f32 lbl_1_rodata_15F28;
extern "C" f32 lbl_1_rodata_15F2C;
extern "C" f32 lbl_1_rodata_15F30;
extern "C" f32 lbl_1_rodata_15F34;
extern "C" f32 lbl_1_rodata_15F3C;
extern "C" f32 lbl_1_rodata_15F40;
extern "C" f32 lbl_1_rodata_15F48;

extern "C" void fn_800590E4(void* p);
extern "C" void** fn_800E02FC();
extern "C" void fn_800A6E80(void* m, f32* v);
extern "C" void fn_8005B9F8(void* a, void* b);
extern "C" void* fn_8008C8E0(void* a);
extern "C" void* fn_8009ACD8(void* a);
extern "C" void* fn_800F5AD0(void* a);
extern "C" void fn_80143354(void* a, void* b);
extern "C" void fn_80144990(void* a, s32 b, s32 c, s32 d, f32* v, f32 e, f32 f, f32 g);
extern "C" void fn_80144ADC(void* a, void* b);
extern "C" void* fn_80145498(void* a);
extern "C" void* fn_80145A0C(void* a);
extern "C" void* fn_80146144(void* a);
extern "C" void fn_80148368(void* a, void* b);
extern "C" void fn_801483D8(void* a, void* b);
extern "C" void fn_80148448(void* a, void* b);
extern "C" void fn_801484B8(void* a);
extern "C" void* fn_80148DC0(void* a);
extern "C" void* fn_80149234(void* a);
extern "C" void* fn_80149AFC(void* a);
extern "C" void* fn_8014FBC8(void* a);

static void setupQuad(void* obj, s32 a, s32 b, s32 c) {
    f32 q[4];
    q[0] = F(lbl_1_rodata_15EE0, 0x14);
    q[1] = F(lbl_1_rodata_15EE0, 0x18);
    q[2] = F(lbl_1_rodata_15EE0, 0x1C);
    q[3] = F(lbl_1_rodata_15EE0, 0x20);
    fn_80144990(obj, a, b, c, q, q[2], q[1], q[0]);
}

extern "C" void fn_1_10B3B4(void* arg0, void* arg1) {
    void* sp30 = fn_8014FBC8(arg1);
    void* sp2C = fn_80145A0C(arg1);
    void* sp28 = fn_80145498(arg1);
    void* sp24 = fn_80146144(arg1);
    void* sp20 = fn_80149AFC(arg1);
    void* sp1C = fn_80149234(arg1);
    void* sp18 = fn_80148DC0(arg1);
    f32 fw = (f32)S(lbl_1_bss_4604, 0x34);
    f32 fh = (f32)S(lbl_1_bss_4604, 0x38);
    void* sp14;
    void* sp10;
    void* spC;
    f32 v[4];

    F(sp30, 0x18) = F(lbl_1_rodata_15EE0, 0x14);
    F(sp30, 0x1C) = F(lbl_1_rodata_15EE0, 0x18);
    F(sp30, 0x20) = F(lbl_1_rodata_15EE0, 0x1C);
    F(sp30, 0x24) = F(lbl_1_rodata_15EE0, 0x20);
    ((void (*)(void*))VT(P(sp30, 0), 0x54))(sp30);
    if (B(lbl_1_bss_4610, 0) != 0) {
        f32 x = (B(lbl_1_bss_4610, 0) != 0) ? 80.0f : 0.0f;
        v[0] = fw;
        v[1] = x;
        v[2] = lbl_1_rodata_15F3C;
        ((void (*)(void*, f32*, f32))VT(P(sp30, 0), 0x50))(sp30, v, x);
    } else {
        v[0] = fw;
        v[1] = lbl_1_rodata_15F48;
        v[2] = lbl_1_rodata_15F3C;
        ((void (*)(void*, f32*, f32))VT(P(sp30, 0), 0x50))(sp30, v, lbl_1_rodata_15F48);
    }
    ((void (*)(void*))VT(P(sp30, 0), 0x54))(sp30);
    setupQuad(sp28, 0, 0, 0);
    setupQuad(sp28, 0, 1, 0);
    setupQuad(sp28, 1, 0, 0);
    setupQuad(sp28, 1, 1, 0);
    setupQuad(sp28, 0, 0, 1);
    fn_80144ADC(sp2C, sp30);
    if (sp28 != 0)
        HREF(sp28) += 1;
    REL(P(sp2C, 0xC));
    P(sp2C, 0xC) = sp28;
    fn_8005B9F8(P(sp24, 0x28), sp2C);
    fn_801483D8(sp20, sp1C);
    fn_80148368(sp20, sp18);
    fn_80148448(sp20, sp24);
    fn_801484B8(sp20);
    fn_80143354(P(arg0, 0x10), sp20);
    if (B(lbl_1_bss_4610, 0) != 0) {
        f32 x = (B(lbl_1_bss_4610, 0) != 0) ? 80.0f : 0.0f;
        v[0] = lbl_1_rodata_15F3C;
        v[1] = fh - x;
        v[2] = lbl_1_rodata_15F3C;
        fn_800A6E80((u8*)P(sp2C, 0x10) + 0x20, v);
    } else {
        f32 scale = fh / lbl_1_rodata_15F2C;
        f32 x;
        f32 y;
        if (scale <= lbl_1_rodata_15F28)
            scale = lbl_1_rodata_15F28;
        x = (B(lbl_1_bss_4610, 0) != 0) ? 80.0f : 0.0f;
        y = fh - (fh - lbl_1_rodata_15F30) * lbl_1_rodata_15F34 * scale;
        v[0] = lbl_1_rodata_15F3C;
        v[1] = y + x;
        v[2] = lbl_1_rodata_15F3C;
        fn_800A6E80((u8*)P(sp2C, 0x10) + 0x20, v);
    }
    sp14 = fn_800F5AD0(arg1);
    sp10 = fn_8009ACD8(arg1);
    ((void (*)(void*, s32))VT(P(sp10, 0), 0x74))(sp10, 0);
    fn_8005B9F8(P(sp14, 0x20), sp10);
    spC = fn_8008C8E0(arg1);
    ((void (*)(void*, s32))VT(P(spC, 0), 0x74))(spC, 0);
    fn_8005B9F8(P(sp14, 0x20), spC);
    {
        void* t = P(sp20, 0x1C);
        ((void (*)(void*, void*))VT(P(t, 0), 0x74))(t, sp14);
    }
    {
        void* list = P(P(sp30, 8), 0x20);
        s32 i = 0;
        s32 off = 0;
        while (i < S(list, 8)) {
            void* elem = *(void**)((u8*)P(list, 0x10) + off);
            void* o = P(elem, 0xC);
            s32 flags = W(((void* (*)(void*))VT(P(o, 0), 0x58))(o), 0);
            s32 n = S(o, 0xC);
            s32 j;
            flags |= 4;
            ((void (*)(void*, s32*, s32, s32, void*))VT(P(o, 0), 0xDC))(o, &flags, n, 2, fn_800E02FC());
            for (j = 0; j < (s32)W(o, 0xC); j++) {
                f32 q[4];
                q[0] = lbl_1_rodata_15F3C;
                q[1] = lbl_1_rodata_15F3C;
                q[2] = lbl_1_rodata_15F3C;
                q[3] = lbl_1_rodata_15F28;
                ((void (*)(void*, s32, f32*))VT(P(o, 0), 0x9C))(o, j, q);
            }
            i++;
            off += 4;
        }
    }
    REL(spC);
    REL(sp10);
    REL(sp14);
    REL(sp18);
    REL(sp1C);
    REL(sp20);
    REL(sp24);
    REL(sp28);
    REL(sp2C);
    REL(sp30);
}
