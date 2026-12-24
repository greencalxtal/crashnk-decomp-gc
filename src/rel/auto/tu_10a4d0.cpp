// REL unit .text 0x10A4D0..0x10ACE8 (HUD: speedometer, minimap, loading):
// fn_1_10A4D0 rebuilds the HUD object at self+0xC from the table at
// lbl_1_bss_730 (slot picked by the flag), then runs the sub-setup calls.
// fn_1_10A614 swaps the four child handles at +0x10; fn_1_10A750 builds the
// text drawable, its transform and the child list.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (asm given in the task card).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.
// The dead rodata copies at the top of fn_1_10A750 (overwritten by the
// d/e stores) are not reproduced.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)
#define VT(o, slot) (*(void**)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_4604;
extern "C" u8 lbl_1_bss_4610[];
extern "C" u8 lbl_1_data_1639C[];
extern "C" u8 lbl_1_data_163A8[];
extern "C" u8 lbl_1_rodata_15EE0[];
extern "C" f32 lbl_1_rodata_15F28;
extern "C" f32 lbl_1_rodata_15F2C;
extern "C" f32 lbl_1_rodata_15F30;
extern "C" f32 lbl_1_rodata_15F34;
extern "C" f32 lbl_1_rodata_15F38;
extern "C" f32 lbl_1_rodata_15F3C;

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_1_19A580(void* mgr);
extern "C" void fn_1_10AD5C(void* arg0, s32 arg1);
extern "C" void fn_1_10B3B4(void* arg0, void* arg1);
extern "C" void fn_1_10BB5C(void* a, void* b, s32 c);
extern "C" void fn_1_10D200(void* handle, u8 flag);
extern "C" void fn_1_1E3A9C(void* a, u8 b, u8 c, u8 d, s32* e);
extern "C" void fn_1_1E4350(void* a, void* b);
extern "C" void fn_1_1E5148(void* a, char* b, f32* c, f32* d);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void* fn_1_F765C(void* a);
extern "C" void* fn_1_1E20F8(void* a);
extern "C" void* fn_1_1E2D00(void* a);
extern "C" void* fn_1_1E35D8(void* a);
extern "C" void fn_1_1E3BBC(void* a, void* b);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_8005BAB8(void* list, s32 newCount);
extern "C" void fn_800A6E80(void* m, f32* v);
extern "C" void** fn_800E02FC();
extern "C" void* fn_800F5AD0(void* a);
extern "C" void fn_80143354(void* a, void* b);
extern "C" void* fn_80143538(void* mgr);
extern "C" void* fn_80143928(void* mgr);
extern "C" void* fn_80144628(void* mgr);
extern "C" void fn_80144ADC(void* a, void* b);
extern "C" void* fn_80146144(void* a);
extern "C" void fn_80148368(void* a, void* b);
extern "C" void fn_801483D8(void* a, void* b);
extern "C" void fn_80148448(void* a, void* b);
extern "C" void fn_801484B8(void* a);
extern "C" void* fn_80148DC0(void* a);
extern "C" void* fn_80149234(void* a);
extern "C" void* fn_80149AFC(void* a);
extern "C" void fn_8014B2FC(void* a, void* b);
extern "C" void* fn_8014D4B8(void* pool);
extern "C" void fn_80166B24(void* a, void* b);

extern "C" void fn_1_10A614(void* self, void* a);
extern "C" void fn_1_10A750(void* out, void* a, void* b, s32 c, u32 d, u32 e, s32 f);

// Rebuilds the HUD object at self+0xC; flag selects table slot 0 (nonzero) or 2.
extern "C" void fn_1_10A4D0(void* self, s32 flag) {
    s32 sel = ((u8)flag != 0) ? 0 : 2;
    void* r31 = P((u8*)lbl_1_bss_730 + sel * 4, 0x58);
    void* old = P(self, 0xC);
    REL(old);
    P(self, 0xC) = fn_8014D4B8(r31);
    void* obj = P(self, 0xC);
    ((void (*)(void*, s32, s32))VT(P(obj, 0), 0x74))(obj, S(lbl_1_bss_4604, 0x34), S(lbl_1_bss_4604, 0x38));
    P(self, 0x1C) = fn_1_9F9C(lbl_1_data_1639C, lbl_1_data_163A8);
    fn_1_10A614(self, r31);
    fn_1_10B3B4(self, r31);
    fn_1_10AD5C(self, (s32)r31);
    fn_80166B24(P(P(lbl_1_bss_4604, 8), 0), P(obj, 8));
    void** sys = fn_800E02FC();
    ((void (*)(void*, s32))VT(P(sys, 0), 0x2B8))(sys, 0);
    fn_1_10BB5C(self, r31, flag);
    fn_1_10D200(self, 0);
}

// Swaps the four child handles at self+0x10 and links them into the object.
extern "C" void fn_1_10A614(void* self, void* a) {
    void* old = P(self, 0x10);
    REL(old);
    P(self, 0x10) = fn_80144628(a);
    void* t10 = fn_80143538(a);
    void* t0c = fn_80143928(a);
    void* t08 = fn_1_19A580(a);
    fn_801483D8(P(self, 0x10), t10);
    fn_80148368(P(self, 0x10), t0c);
    fn_80148448(P(self, 0x10), t08);
    fn_801484B8(P(self, 0x10));
    fn_8014B2FC(P(self, 0xC), P(self, 0x10));
    REL(t08);
    REL(t0c);
    REL(t10);
}

// Builds the HUD text drawable: out receives a reference to it, the transform
// is written into its +0x10 block, and the child list at r31+0x14 is refilled.
extern "C" void fn_1_10A750(void* out, void* a, void* b, s32 c, u32 d, u32 e, s32 f) {
    void* h = (void*)(u32)f;
    void* r31 = fn_1_F765C(b);
    void* t2c = fn_1_1E20F8(h);
    fn_1_1E4350(t2c, r31);
    void* t28 = fn_1_1E2D00(h);
    fn_80144ADC(t28, t2c);
    void* t24 = fn_1_1E35D8(h);
    s32 sel[2];
    sel[0] = (s32)d;
    sel[1] = (s32)e;
    fn_1_1E3A9C(t24, 0, 0, 0, sel);
    fn_1_1E3A9C(t24, 0, 1, 0, sel);
    fn_1_1E3A9C(t24, 1, 0, 0, sel);
    fn_1_1E3A9C(t24, 1, 1, 0, sel);
    fn_1_1E3A9C(t24, 0, 0, 1, sel);
    void* t20 = fn_80149AFC(h);
    void* t1c = fn_80149234(h);
    void* t18 = fn_80148DC0(h);
    void* t14 = fn_80146144(h);
    if (t24 != 0)
        HREF(t24) += 1;
    void* old = P(t28, 0xC);
    REL(old);
    P(t28, 0xC) = t24;
    fn_1_1E3BBC(t28, t1c);
    fn_8005B9F8(P(t14, 0x28), t28);
    fn_801483D8(t20, t1c);
    fn_80148368(t20, t18);
    fn_80148448(t20, t14);
    fn_801484B8(t20);
    fn_80143354(P(a, 0x10), t20);

    // transform: x and y come from the bss origin, the rest from rodata
    f32 f31 = (f32)S(lbl_1_bss_4604, 0x34);
    f32 f30 = (f32)S(lbl_1_bss_4604, 0x38);
    f32 l10 = 0.0f;
    f32 l0c = 0.0f;
    fn_1_1E5148(r31, (char*)(s32)c, &l10, &l0c);

    f32 q = f30 / lbl_1_rodata_15F2C;
    if (!(q > lbl_1_rodata_15F28))
        q = lbl_1_rodata_15F28;
    f32 k = (f30 - lbl_1_rodata_15F30) * lbl_1_rodata_15F34;
    f32 f4 = k * q;
    f32 f3;
    if (B(lbl_1_bss_4610, 0) != 0) {
        f3 = (lbl_1_rodata_15F38 - F(r31, 0xC)) - F(lbl_1_rodata_15EE0, 8);
    } else {
        // retail folds 0x50 & 0 into the 2^31 magic word here; constant 2^31
        f3 = ((f4 - 2147483648.0f) - F(r31, 0xC)) - F(lbl_1_rodata_15EE0, 8);
    }

    f32 v[3];
    v[0] = lbl_1_rodata_15F34 * (f31 - l10);
    v[1] = f3;
    v[2] = lbl_1_rodata_15F3C;
    fn_800A6E80((u8*)P(t28, 0x10) + 0x20, v);

    void* t08 = fn_800F5AD0(h);
    void* r25 = P(r31, 0x14);
    fn_8005BAB8(P(t08, 0x20), S(r25, 8));
    s32 n = S(r25, 8);
    for (s32 i = 0; i < n; i++) {
        void* el = ((void**)P(r25, 0x10))[i];
        if (el != 0)
            HREF(el) += 1;
        void* list = P(t08, 0x20);
        void* old2 = ((void**)P(list, 0x10))[i];
        REL(old2);
        if (S(list, 8) != 0 && i >= 0 && i < S(list, 8))
            ((void**)P(list, 0x10))[i] = el;
    }
    void* obj2 = P(t20, 0x1C);
    ((void (*)(void*, void*))VT(P(obj2, 0), 0x74))(obj2, t08);

    *(void**)out = t2c;
    void* o = *(void**)out;
    if (o != 0)
        HREF(o) += 1;
    REL(t08);
    REL(t14);
    REL(t18);
    REL(t1c);
    REL(t20);
    REL(t24);
    REL(t28);
    REL(t2c);
}
