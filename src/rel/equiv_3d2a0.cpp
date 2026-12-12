// REL unit .text 0x3D2A0..0x3E16C (hot census function, front end): redraws
// the description pane of the option screen. The option index is
// lbl_1_bss_C50C+0x62C (0..6) and the per-option table is
// lbl_1_data_4248+0x2E0, stride 0x68; the menu object is lbl_1_bss_1ED2C
// (fn_1_7FF2C/fn_1_7FF50 read its per-option fields, fn_1_9F9C resolves the
// check/cross glyphs at +0x9D0). Option 4 is the "extras" row, 5 and 6 the
// save/ghost rows with their sprintf-formatted counters into
// lbl_1_bss_C590.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, table offsets and
// branch structure as retail; mwcc schedules the long unrolled sequence
// differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_03baec.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" u8 lbl_1_data_4248[];
extern "C" char lbl_1_bss_C590[];
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_1ED2C;

extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void* fn_1_4BF1C(s32 a);
extern "C" s32 fn_1_7FF50(void* menu, s32 index);
extern "C" u8 fn_1_7FF2C(void* menu, s32 field, s32 index);
extern "C" u8 fn_1_81EBC(void* menu);
extern "C" s32 sprintf(char*, const char*, ...);

#define A (lbl_1_data_4248)
#define MENU (lbl_1_bss_1ED2C)
#define IDX S32(self, 0x62C)
#define ENTRY(off) S32(A, 0x2E0 + IDX * 0x68 + (off))
#define ENTRY_BASE(off) ((u8*)A + 0x2E0 + IDX * 0x68 + (off))
#define SHOW(msg, flag)                                                        \
    fn_1_4B730((void*)(msg), fn_1_9F9C(A + 0x9D0, (flag) ? A + 0x9DC : A + 0x9E0))
#define RESOLVE(msg, off)                                                      \
    {                                                                          \
        void* m_ = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(off));                            \
        if (m_)                                                                \
            fn_1_4B730((msg), m_);                                              \
        else                                                                   \
            fn_1_4B730((msg), A + 0x9CC);                                       \
    }
#define FLAG3(field)                                                           \
    (fn_1_7FF2C(MENU, (field), 3) | fn_1_7FF2C(MENU, (field), 4) |              \
     fn_1_7FF2C(MENU, (field), 5))
#define FLAG4(field)                                                           \
    (fn_1_7FF2C(MENU, (field), 8) | fn_1_7FF2C(MENU, (field), 6) |              \
     fn_1_7FF2C(MENU, (field), 7) | fn_1_7FF2C(MENU, (field), 9))
// One entry's three flag-driven messages: the +4 field selects the value at
// +8/+0xC/+0x10 of the same entry.
#define ENTRY_MSGS(base)                                                       \
    {                                                                          \
        u8* e_ = (base);                                                       \
        if (fn_1_7FF2C(MENU, S32(e_, 4), 1))                                    \
            SHOW(S32(e_, 8), 1);                                                \
        else                                                                   \
            SHOW(S32(e_, 8), 0);                                                \
        SHOW(S32(e_, 0xC), FLAG3(S32(e_, 4)));                                  \
        SHOW(S32(e_, 0x10), FLAG4(S32(e_, 4)));                                 \
    }

// 0x3D2A0: description pane of the selected option.
extern "C" void fn_1_3D2A0(void* self) {
    fn_1_4B730(A + 0xA10, fn_1_4BF1C(S32(lbl_1_bss_28B0, 0x17C)));
    if (S32(self, 0x62C) < 4)
        goto L_D78C;
    if (S32(self, 0x62C) == 5) {
        fn_1_4B8D4(A + 0xA1C, 1);
        sprintf(lbl_1_bss_C590, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 3));
        fn_1_4B730(A + 0xA2C, lbl_1_bss_C590);
        sprintf(lbl_1_bss_C590 + 8, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 4));
        fn_1_4B730(A + 0xA40, lbl_1_bss_C590 + 8);
        sprintf(lbl_1_bss_C590 + 0x10, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 5));
        fn_1_4B730(A + 0xA54, lbl_1_bss_C590 + 0x10);
        {
            s32 v5 = fn_1_7FF50(MENU, 4);
            s32 v3 = fn_1_7FF50(MENU, 3);
            s32 v6 = fn_1_7FF50(MENU, 5);
            fn_1_4B8D4(A + 0xA68, v3 + (v5 + v6));
        }
        {
            void* m = fn_1_9F9C(A + 0x9D0, A + 0xA80);
            if (m)
                fn_1_4B730(A + 0xA88, m);
            else
                fn_1_4B730(A + 0xA88, A + 0x9CC);
        }
        goto L_E154;
    }
    if (S32(self, 0x62C) == 6) {
        fn_1_4B8D4(A + 0xA1C, 2);
        sprintf(lbl_1_bss_C590, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 8));
        fn_1_4B730(A + 0xA2C, lbl_1_bss_C590);
        sprintf(lbl_1_bss_C590 + 8, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 7));
        fn_1_4B730(A + 0xA40, lbl_1_bss_C590 + 8);
        sprintf(lbl_1_bss_C590 + 0x10, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 6));
        fn_1_4B730(A + 0xA54, lbl_1_bss_C590 + 0x10);
        sprintf(lbl_1_bss_C590 + 0x18, (const char*)(A + 0xA28),
                fn_1_7FF50(MENU, 9));
        fn_1_4B730(A + 0xA94, lbl_1_bss_C590 + 0x18);
        {
            void* m = fn_1_9F9C(A + 0x9D0, A + 0xAA8);
            if (m)
                fn_1_4B730(A + 0xA88, m);
            else
                fn_1_4B730(A + 0xA88, A + 0x9CC);
        }
        goto L_E154;
    }
    // Option 4 (and any other index >= 4): the plain value rows.
    fn_1_4B8D4(A + 0xA1C, 3);
    fn_1_4B8D4(A + 0xA2C, fn_1_7FF50(MENU, 0xD));
    fn_1_4B8D4(A + 0xA40, fn_1_7FF50(MENU, 0xC));
    fn_1_4B8D4(A + 0xA54, fn_1_7FF50(MENU, 0xB));
    fn_1_4B8D4(A + 0xA94, fn_1_7FF50(MENU, 0xE));
    {
        void* m = fn_1_9F9C(A + 0x9D0, A + 0xAB4);
        if (m)
            fn_1_4B730(A + 0xA88, m);
        else
            fn_1_4B730(A + 0xA88, A + 0x9CC);
    }
    if (fn_1_7FF2C(MENU, 0x14, 5)) {
        fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA0C));
    } else if (fn_1_7FF2C(MENU, 0x14, 4)) {
        fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA08));
    } else {
        fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA04));
    }
    {
        u8 f = fn_1_7FF2C(MENU, 0x14, 3);
        f |= fn_1_7FF2C(MENU, 0x14, 4);
        f |= fn_1_7FF2C(MENU, 0x14, 5);
        if (f)
            fn_1_4B730(A + 0xEC, fn_1_9F9C(A + 0x9D0, A + 0x9DC));
        else
            fn_1_4B730(A + 0xEC, fn_1_9F9C(A + 0x9D0, A + 0x9E0));
    }
    if (fn_1_81EBC(MENU))
        fn_1_4B730(A + 0x130, fn_1_9F9C(A + 0x9D0, A + 0x9DC));
    else
        fn_1_4B730(A + 0x130, fn_1_9F9C(A + 0x9D0, A + 0x9E0));
    goto L_E154;

L_D78C:
    fn_1_4B8D4(A + 0xA2C, 0);
    fn_1_4B8D4(A + 0xA40, 0);
    fn_1_4B8D4(A + 0xA54, 0);
    fn_1_4B8D4(A + 0xA94, 0);
    fn_1_4B8D4(A + 0xA1C, 0);
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(0));
        if (m)
            fn_1_4B730(A + 0xA88, m);
        else
            fn_1_4B730(A + 0xA88, A + 0x9CC);
    }
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(4));
        if (m)
            fn_1_4B730(A + 0xADC, m);
        else
            fn_1_4B730(A + 0xADC, A + 0x9CC);
    }
    ENTRY_MSGS(ENTRY_BASE(4))
    {
        u8* e = ENTRY_BASE(8);
        if (fn_1_7FF2C(MENU, S32(e, 0), 5))
            fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA0C));
        else if (fn_1_7FF2C(MENU, S32(e, 0), 4))
            fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA08));
        else
            fn_1_4B730(A + 0xAC8, (void*)S32(A, 0xA04));
    }
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(0x18));
        if (m)
            fn_1_4B730(A + 0xAEC, m);
        else
            fn_1_4B730(A + 0xAEC, A + 0x9CC);
    }
    ENTRY_MSGS(ENTRY_BASE(0x18))
    {
        u8* e = ENTRY_BASE(0x1C);
        if (fn_1_7FF2C(MENU, S32(e, 0), 5))
            fn_1_4B730(A + 0xAFC, (void*)S32(A, 0xA0C));
        else if (fn_1_7FF2C(MENU, S32(e, 0), 4))
            fn_1_4B730(A + 0xAFC, (void*)S32(A, 0xA08));
        else
            fn_1_4B730(A + 0xAFC, (void*)S32(A, 0xA04));
    }
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(0x2C));
        if (m)
            fn_1_4B730(A + 0xB10, m);
        else
            fn_1_4B730(A + 0xB10, A + 0x9CC);
    }
    ENTRY_MSGS(ENTRY_BASE(0x2C))
    {
        u8* e = ENTRY_BASE(0x30);
        if (fn_1_7FF2C(MENU, S32(e, 0), 5))
            fn_1_4B730(A + 0xB20, (void*)S32(A, 0xA0C));
        else if (fn_1_7FF2C(MENU, S32(e, 0), 4))
            fn_1_4B730(A + 0xB20, (void*)S32(A, 0xA08));
        else
            fn_1_4B730(A + 0xB20, (void*)S32(A, 0xA04));
    }
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(0x40));
        if (m)
            fn_1_4B730(A + 0xB34, m);
        else
            fn_1_4B730(A + 0xB34, A + 0x9CC);
    }
    {
        u8* e = ENTRY_BASE(0x40);
        if (fn_1_7FF2C(MENU, S32(e, 4), 2))
            SHOW(S32(e, 0x10), 1);
        else
            SHOW(S32(e, 0x10), 0);
    }
    {
        void* m = fn_1_9F9C(A + 0x9D0, (void*)ENTRY(0x54));
        if (m)
            fn_1_4B730(A + 0xB40, m);
        else
            fn_1_4B730(A + 0xB40, A + 0x9CC);
    }
    {
        u8* e = ENTRY_BASE(0x54);
        u8 f = FLAG4(S32(e, 4));
        SHOW(S32(e, 0x10), f);
    }
L_E154:
    ;
}
