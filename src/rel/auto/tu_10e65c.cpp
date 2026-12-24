// REL unit .text 0x10E65C..0x10ECDC: fn_1_10E65C (HUD speedometer/minimap
// element setup), fn_1_10E964 (its release helper) and fn_1_10EA00 (per-frame
// HUD lookup that re-binds a reference-counted element to arg1).
// Offsets, call targets, vtable slots and data references were read from the
// retail disassembly. Refcounts live at +4 and are released through
// fn_800590E4 when the masked count (0x7FFFFF) reaches zero.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, vtable
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define VT4(o) (*(void***)((u8*)(o) + 4))

typedef void (*Fn2)(void*, void*);
typedef void (*Fn3)(void*, const void*, const void*);
typedef void (*FnI)(void*, s32);

extern "C" void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" u32 fn_80046988(s32 size);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* fn_8005BF04(void* table, void* key, char* name);
extern "C" void fn_1_17B3E0();
extern "C" void fn_1_10F3E0(void* self, void* obj);
extern "C" void fn_1_F5C4C(void* p);
extern "C" void fn_1_10ECDC();
extern "C" void* fn_1_6EE4(void* g, const void* name);
extern "C" void* fn_1_E56D0(void* mgr, const char* name);
extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" s32 fn_1_AE5EC(s32 a);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, void* f, void* g, s32 h, s32 i);
extern "C" void fn_1_EFFB8(void* out, void* a, void* b, void* c);
extern "C" void fn_1_10EA00(void* arg0, void* arg1);

extern "C" void* lbl_1_bss_3AEC0;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_4929C;
extern "C" u32 lbl_802333A8;
extern "C" void* lbl_802336C4;
extern "C" void* lbl_802413B0;
extern "C" f32 lbl_1_rodata_15F88;
extern "C" u8 lbl_1_data_13500[];
extern "C" u8 lbl_1_data_166AC[];
extern "C" u8 lbl_1_data_16548[];
extern "C" u8 lbl_1_data_16554[];
extern "C" u8 lbl_1_data_16660[];

// Counted reference helpers (object count at +4).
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

// Calls through the vptr at +4 (HUD element layout).
static void slot2(void* o, u32 off, void* a) {
    ((Fn2)(VT4(o)[off / 4]))(o, a);
}

static void slot3(void* o, u32 off, const void* a, const void* b) {
    ((Fn3)(VT4(o)[off / 4]))(o, a, b);
}

static void slotI(void* o, u32 off, s32 v) {
    ((FnI)(VT4(o)[off / 4]))(o, v);
}

extern "C" void* fn_1_10E65C(void* self, s32 a1) {
    u8* tbl = lbl_1_data_16548;
    u8 buf[0x28];
    f32 one = lbl_1_rodata_15F88;

    W(self, 0) = a1;
    P(self, 4) = (void*)lbl_1_data_13500;
    B(self, 8) = 0;
    W(self, 0x1C) = 0;
    P(self, 4) = (void*)lbl_1_data_166AC;
    P(self, 0x2C) = 0;
    fn_80007024((u8*)self + 0x40, (void*)fn_1_F5C4C, 0, 0x10, 0x1C);

    void* hud = lbl_1_bss_3AEC0;
    S(self, 0x234) = 0;
    S(self, 0x230) = 0xFA;
    F(self, 0x238) = one;
    F(self, 0x23C) = one;
    F(self, 0x240) = one;
    F(self, 0x244) = one;
    rel(P(self, 0x2C));  // always 0 here (stored above); kept as in retail
    P(self, 0x2C) = 0;

    F(self, 0x30) = one;
    F(self, 0x34) = one;
    F(self, 0x38) = one;
    F(self, 0x3C) = one;
    for (s32 i = 0; i < 0x1C; i++) {
        u32 o = 0x40 + 0x10 * i;
        F(self, o) = one;
        F(self, o + 4) = one;
        F(self, o + 8) = one;
        F(self, o + 0xC) = one;
    }

    P(self, 0x24C) = fn_1_E56D0(hud, (const char*)(tbl + 0xC0));
    slot2(P(self, 0x24C), 0x10, hud);

    void* g28 = lbl_1_bss_28B0;
    s32 r28 = S(g28, 0x17C);
    fn_1_13A2DC(buf, 0x28, (const char*)(tbl + 0xC8), fn_1_AE5EC(r28));
    slot3(P(self, 0x24C), 0xC, tbl + 0xD8, buf);
    void* o24c = P(self, 0x24C);
    if (W(o24c, 0x84) == 0) slotI(o24c, 0x2C, 0);

    fn_1_13A2DC(buf, 0x28, (const char*)(tbl + 0xE0), fn_1_AE5EC(r28));

    void* g730 = lbl_1_bss_730;
    s32 r28b = S(g730, 0x70);
    void* t = fn_1_136A10(P(g730, 0x54), 1);
    fn_1_6DD8(lbl_1_bss_E78, buf, t, r28b, r28b, (void*)fn_1_10EA00, self, 0, 0);

    s32 cnt = 7;
    s32 off = 0x1C;
    do {
        P(self, off + 0x250) = fn_1_E56D0(hud, (const char*)(tbl + 0xF0));
        slot2(P(self, off + 0x250), 0x10, hud);
        slot3(P(self, off + 0x250), 0xC, tbl + 0xD8, tbl + 0xFC);
        slotI(P(self, off + 0x250), 0x2C, 0);
        cnt -= 1;
        off -= 4;
    } while (cnt >= 0);

    void* g730b = lbl_1_bss_730;
    void* t2 = fn_1_136A10(P(g730b, 0x54), 1);
    fn_1_6DD8(lbl_1_bss_E78, tbl + 0x104, t2, 0, 0, (void*)fn_1_10ECDC, self, 0, 0);
    return self;
}

extern "C" void* fn_1_10E964(void* self, s32 flags) {
    if (self == 0) return 0;
    P(self, 4) = (void*)lbl_1_data_166AC;
    rel(P(self, 0x2C));
    P(self, 4) = (void*)lbl_1_data_13500;
    if ((s16)flags > 0) fn_80006E00(self);
    return self;
}

extern "C" void fn_1_10EA00(void* arg0, void* arg1) {
    void* r31 = fn_1_6EE4(lbl_1_bss_E78, arg0);
    void* r29 = fn_8005BF04(r31, lbl_802336C4, (char*)lbl_1_data_16660);
    if (r29 == 0 || fn_8005A5AC(r29, lbl_802413B0) == 0) r29 = 0;

    void* sp18 = r29;
    addref(sp18);
    if (sp18 == 0) return;

    void* sp10 = P(sp18, 0x14);
    addref(sp10);

    if (lbl_802333A8 == 0) {
        u32 t = fn_80046988(0x10);
        if (t != 0) t = (u32)fn_8004679C((void*)t);
        lbl_802333A8 = t;
    }
    void* spC = fn_800468DC((void*)lbl_802333A8, (const char*)lbl_1_data_16554);

    if (lbl_1_bss_4929C == 0 || !(W(lbl_1_bss_4929C, 0x24) & 4)) fn_1_17B3E0();

    void* sp8 = 0;
    fn_1_EFFB8(&sp8, &sp10, &spC, lbl_1_bss_4929C);

    void* sp14 = sp8;
    if (sp14 == 0 || fn_8005A5AC(sp14, lbl_1_bss_4929C) == 0) sp14 = 0;
    addref(sp14);

    rel(sp8);

    if (spC != 0) {
        u32 n = W(spC, -4) - 1;
        W(spC, -4) = n;
        if (n == 0) fn_8006BD54(P(spC, -8), (u8*)spC - 8);
    }

    rel(sp10);
    rel(r31);

    if (sp14 != 0) fn_1_10F3E0(arg1, sp14);

    rel(sp14);
    rel(sp18);
}
