// REL unit .text 0x3E16C..0x3EBB0 (hot census functions, front end): the
// option-screen helpers shared by the menu code at 0x3BAEC. fn_1_3E16C draws
// the three stat rows (eight segments each) of the selected option from the
// table at lbl_1_data_4248+0x518/+0x57C; fn_1_3E500/fn_1_3E644/fn_1_3E75C/
// fn_1_3E870 format the per-row labels into the message buffers; fn_1_3E710
// copies a label into the screen object; fn_1_3EAF0/fn_1_3EB50 step the
// option cursor with wrap-around and redraw.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, formats, table
// offsets and branch structure as retail; mwcc schedules the long format
// chains differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_03baec.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" u8 lbl_1_data_4248[];
extern "C" u8 lbl_1_data_4E3C[];
extern "C" f32 lbl_1_rodata_14340[];
extern "C" void* lbl_1_bss_C50C;
extern "C" void* lbl_1_bss_2049C;
extern "C" void* lbl_1_bss_53058;
extern "C" void* lbl_1_bss_C5B0;
extern "C" void* lbl_1_bss_C5B8;
extern "C" void* lbl_1_bss_C5C0;
extern "C" u8 lbl_1_bss_C5B4;
extern "C" u8 lbl_1_bss_C5BC;
extern "C" u8 lbl_1_bss_C5C4;

extern "C" void* fn_1_4B4AC(void* table, s32 a, ...);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" void* fn_1_99E88(void* a, void* b);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_13A2DC(void* dst, s32 size, void* fmt, ...);
extern "C" void* fn_1_E37F4(s32 a);
extern "C" void* fn_1_1A2B38(void* msg);
extern "C" void fn_1_1D49A8(void* a, void* b);
extern "C" void fn_1_3D2A0(void* obj);
extern "C" s32 strcmp(const char*, const char*);
extern "C" char* strncpy(char*, const char*, u32);

// 0x3E16C: draw the stat rows of the selected option.
extern "C" void fn_1_3E16C(s32 unused, u8 arg1) {
    u8* base = lbl_1_data_4248;
    void* r25;
    void* r26;
    s32 diff;
    s32 idx;
    f32* p;
    u8 m1[4];
    u8 m2[4];
    u8 m3[4];
    s32 i;
    s32 lim;
    (void)unused;

    r25 = fn_1_4B4AC(base + 0xB54, 0);
    r26 = fn_1_4B4AC(base + 0xB60, 0);
    diff = strcmp((const char*)r26, (const char*)fn_1_4C084(base + 0x698)) != 0;
    for (idx = 0; idx < 3; idx++) {
        if (strcmp((const char*)fn_1_4C084(PTR(base, 0x518 + diff * 0x18 + idx * 4)),
                   (const char*)r25) == 0)
            break;
    }
    if (arg1)
        idx--;
    else
        idx++;
    if (idx < 0)
        idx = 2;
    if (idx >= 3)
        idx = 0;
    p = (f32*)fn_1_99E88(lbl_1_bss_2049C,
                        PTR(base, 0x57C + diff * 0xC + idx * 4));
#define DRAW_ROW(k, mb)                                                        \
    lim = (s32)(lbl_1_rodata_14340[0] * (p[k] / p[3]));                         \
    if (lim < 0)                                                               \
        lim = 0;                                                               \
    for (i = 0; i < lim; i++) {                                                 \
        fn_1_13A2DC(mb, 4, base + 0xB4C, (k) + 1, i + 1);                       \
        fn_1_4B730(mb, fn_1_9F9C(base + 0x9D0, base + 0x9DC));                  \
    }                                                                          \
    for (i = lim; i < 8; i++) {                                                 \
        fn_1_13A2DC(mb, 4, base + 0xB4C, (k) + 1, i + 1);                       \
        fn_1_4B730(mb, fn_1_9F9C(base + 0x9D0, base + 0x9E0));                  \
    }
    DRAW_ROW(0, m1)
    DRAW_ROW(1, m2)
    DRAW_ROW(2, m3)
#undef DRAW_ROW
    fn_1_4B730(base + 0xB54,
               fn_1_1A2B38(PTR(base, 0x518 + diff * 0x18 + idx * 4)));
    fn_1_4B730(base + 0xB6C,
               fn_1_9F9C(base + 0x9D0,
                         PTR(base, 0x518 + diff * 0x18 + 0xC + idx * 4)));
    fn_1_4B730(base + 0xB80, fn_1_9F9C(base + 0x9D0, PTR(base, 0x570 + idx * 4)));
}

// 0x3E500: one option row (index a, sub index b, enable flag c, value d).
extern "C" void fn_1_3E500(u8* a, s32 b, s32 c, s32 d) {
    u8* base = lbl_1_data_4248;
    u8 m[0x10];
    u8* dst;

    if (c >= 0) {
        fn_1_13A2DC(m, 0x10, base + 0xB90, b + 1, c + 1);
        S32(a, b * 0x20 + c * 4 + 0x40C) = d;
        dst = (u8*)a + b * 0x80 + c * 0x10 + 9;
    } else {
        fn_1_13A2DC(m, 0x10, base + 0xBA0, b + 1);
        S32(a, b * 4 + 0x60C) = d;
        dst = (u8*)a + b * 0x10 + 0x58C;
    }
    if (d == 0) {
        fn_1_13A2DC(dst, 0x10, base + 0xBB4);
    } else {
        s32 t1000 = d / 1000;
        s32 t10 = d / 10;
        s32 t60 = t1000 / 60;
        s32 t100 = t10 / 100;
        s32 sec = t1000 - t60 * 60;
        s32 hun = t10 - t100 * 100;
        s32 min = d / 0xEA60;
        fn_1_13A2DC(dst, 0x10, base + 0xBC0, min, sec, hun, 0x3C, t1000);
    }
    fn_1_4B730(m, fn_1_1A2B38(dst));
}

// 0x3E644: one option row with a second formatted field.
extern "C" void fn_1_3E644(s32 unused, s32 b, s32 c, s32 d) {
    u8* base = lbl_1_data_4248;
    u8 m[0x20];
    void* s;
    (void)unused;

    fn_1_13A2DC(m, 0x20, base + 0xBD0, b + 1);
    fn_1_4B8D4(m, d + 1);
    fn_1_13A2DC(m, 0x20, base + 0xBE0, d + 1);
    if (lbl_1_bss_C5B4 == 0) {
        lbl_1_bss_C5B4 = 1;
        lbl_1_bss_C5B0 = base + 0x6B4;
    }
    s = lbl_1_bss_C5B0;
    if (c >= 0)
        s = fn_1_E37F4(c - 1);
    fn_1_4B730(m, fn_1_1A2B38(s));
}

// 0x3E710: copy a label into the screen object and update its message.
extern "C" void fn_1_3E710(u8* self, void* msg) {
    strncpy((char*)self + 0x630, (const char*)msg, 0x40);
    fn_1_4B730(lbl_1_data_4E3C, fn_1_1A2B38(msg));
}

// 0x3E75C: two formatted rows plus the per-slot label table.
extern "C" void fn_1_3E75C(u8* a, s32 b, s32 c, s32 d) {
    u8* base = lbl_1_data_4248;
    u8 m[0x20];
    void* s;
    u8* dst;

    if (lbl_1_bss_C5BC == 0) {
        lbl_1_bss_C5BC = 1;
        lbl_1_bss_C5B8 = base + 0x6B4;
    }
    fn_1_13A2DC(m, 0x20, base + 0xC00, c + 1);
    s = (b >= 0) ? fn_1_E37F4(b) : lbl_1_bss_C5B8;
    fn_1_4B730(m, fn_1_1A2B38(s));
    fn_1_13A2DC(m, 0x20, base + 0xC18, c + 1);
    dst = (u8*)a + c * 8 + 0x54C;
    fn_1_13A2DC(dst, 8, base + 0xC2C, d);
    if (b < 0)
        dst = (u8*)lbl_1_bss_C5B8;
    fn_1_4B730(m, fn_1_1A2B38(dst));
}

// 0x3E870: rebuild the entry table and draw up to eight rows.
extern "C" void fn_1_3E870(u8* a, u8* b) {
    u8* base = lbl_1_data_4248;
    u8 m[0x20];
    s32 arr[0x80];
    u8* sp = (u8*)arr;
    s32 n;
    s32 i;
    s32 j;
    s32 cnt;

    if (lbl_1_bss_C5C4 == 0) {
        lbl_1_bss_C5C4 = 1;
        lbl_1_bss_C5C0 = base + 0x6B4;
    }
    n = S32(b, 0);
    for (i = 0; i < n; i++) {
        u8* src = (u8*)b + i * 0x20;
        u8* dst = sp + i * 0x20;
        for (j = 0; j < n; j++) {
            S32(dst, j * 4) = S32(src, 0x64 + j * 4);
            S32(dst, 0x100 + j * 4) = S32(src, 0x164 + j * 4);
        }
    }
    fn_1_1D49A8(lbl_1_bss_53058, sp);
    cnt = S32(b, 0);
    for (i = 0; i < cnt; i++) {
        u8* e = (u8*)b + i * 4;
        u8* e44 = e + 0x44;
        void* s;
        s32 v = S32(e, 4);
        fn_1_13A2DC(m, 0x20, base + 0xBE0, S32(e44, 0) + 1);
        if (v >= 0)
            s = fn_1_E37F4(v);
        else
            s = lbl_1_bss_C5C0;
        fn_1_4B730(m, fn_1_1A2B38(s));
        fn_1_13A2DC(m, 0x20, base + 0xC18, i + 1);
        {
            s32 t = S32(e, 0x24);
            if (t == 2)
                U8(a, i * 8 + 0x50C) = 0x57;
            else if (t == 1)
                U8(a, i * 8 + 0x50C) = 0x44;
            else
                U8(a, i * 8 + 0x50C) = 0x4C;
        }
        U8(a, i * 8 + 0x50D) = 0;
        fn_1_4B730(m, fn_1_1A2B38((u8*)a + i * 8 + 0x50C));
        fn_1_13A2DC(m, 0x20, base + 0xBD0, i + 1);
        fn_1_4B8D4(m, S32(e44, 0) + 1);
    }
    for (; cnt < 8; cnt++) {
        fn_1_13A2DC(m, 0x20, base + 0xBE0, cnt + 1);
        fn_1_4B730(m, fn_1_1A2B38(lbl_1_bss_C5C0));
        fn_1_13A2DC(m, 0x20, base + 0xC18, cnt + 1);
        fn_1_4B730(m, fn_1_1A2B38(lbl_1_bss_C5C0));
        fn_1_13A2DC(m, 0x20, base + 0xBD0, cnt + 1);
        fn_1_4B8D4(m, 8);
    }
}

// 0x3EAF0: previous option with wrap-around.
extern "C" s32 fn_1_3EAF0(void) {
    void* c = lbl_1_bss_C50C;
    S32(c, 0x62C) = S32(c, 0x62C) - 1;
    if (S32(c, 0x62C) < 0)
        S32(c, 0x62C) = 6;
    fn_1_3D2A0(c);
    return 1;
}

// 0x3EB50: next option with wrap-around.
extern "C" s32 fn_1_3EB50(void) {
    void* c = lbl_1_bss_C50C;
    S32(c, 0x62C) = S32(c, 0x62C) + 1;
    if (S32(c, 0x62C) >= 7)
        S32(c, 0x62C) = 0;
    fn_1_3D2A0(c);
    return 1;
}
