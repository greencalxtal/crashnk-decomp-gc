// REL unit .text 0x86EC..0x8BB8: boot action dispatcher of the engine
// manager (fn_1_86EC, 0x4CC bytes). It takes a reference to the current boot
// object, asks it through vtable 0xA0 whether the step is enabled, then:
//   1 - enter the "loading" state: set the timing object's mode field, hand
//       the clock to the boot object and notify the renderer;
//   2 - pump one frame: look up a named object, feed the eight elements to the
//       renderer, run the boot singletons and wait for the lookup to settle;
//   3 - leave the "loading" state and restore the timing object.
//
// Carved from auto/tu_007cd8.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_007cd8.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_4604; /* boot object */
extern void* lbl_1_bss_E78;  /* large engine object (byte fields at 0x5DD8) */
extern void* lbl_1_bss_28B0; /* manager with the mode word at +0x60 */
extern void* lbl_1_bss_84C0; /* timing object */
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_65944; /* object with a vtable (slot 0x28) */
extern char lbl_1_data_1930[];
extern float lbl_1_rodata_168;
extern float lbl_1_rodata_16C;
extern float lbl_1_rodata_170;

void fn_1_10598(void* out, void* mgr);
void* fn_1_13B5B4(void* obj, void* name);
void* fn_1_8C04(void* obj, s32 index);
void fn_1_AD1B8(void* obj, s32 index, void* element);
void fn_1_AD22C(void* obj);
void fn_1_25868(void* p);
void fn_1_209B8(void* p);
void fn_1_67F8(void* p);
void fn_1_10267C(void* p);
void fn_1_10274C(void* p);
void fn_1_1039C8(void* p);
void fn_1_103AC4(void* p);
void fn_1_1213C(void* p);
void fn_1_121E4(void* p, s32 v);
void fn_1_12870(void* p);
void fn_1_3618(void* p);
void fn_800590E4(void* p);
}

static inline void** vtOf(void* o) { return *(void***)o; }

// Release one reference-counted engine object (the retail sequence inlined
// after every smart-pointer temporary).
static inline void releaseRef(void* o) {
    if (o) {
        s32 rc = *(s32*)((char*)o + 4) - 1;
        *(s32*)((char*)o + 4) = rc;
        if ((rc & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

// True when the manager's mode selects one of the four racing/loading modes
// (3, 7, 0xB, 0xE).
static inline s32 racingMode(s32 mode) {
    return mode == 3 || mode == 7 || mode == 0xB || mode == 0xE;
}

extern "C" void fn_1_86EC(void* unused, s32 action) {
    (void)unused;
    if (!lbl_1_bss_4604)
        return;
    void* ref = 0;
    fn_1_10598(&ref, lbl_1_bss_4604);
    u8 enabled = ((u8(*)(void*))vtOf(ref)[0xA0 / 4])(ref);
    releaseRef(ref);
    if (!enabled)
        return;

    s32 mode;
    void* p;
    switch (action) {
    case 1:
        fn_1_3618(lbl_1_bss_730);
        mode = 0;
        if (lbl_1_bss_28B0)
            mode = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
        p = *(void**)((char*)lbl_1_bss_4604 + 8);
        *(float*)((char*)p + 0x1C) =
            (mode == 6 || mode == 8) ? lbl_1_rodata_168 : lbl_1_rodata_16C;
        *(u8*)((char*)lbl_1_bss_E78 + 0x5DD9) = 0;
        if (lbl_1_bss_84C0) {
            void* q = *(void**)((char*)lbl_1_bss_84C0 + 4);
            *(u8*)((char*)lbl_1_bss_E78 + 0x5DD9) = *(u8*)((char*)q + 0x3C);
            *(u8*)((char*)q + 0x3C) = 1;
        }
        if (lbl_1_bss_43CDC && racingMode(mode))
            fn_1_1039C8(lbl_1_bss_43CDC);
        if (lbl_1_bss_65944)
            ((void(*)(void*, s32))vtOf(lbl_1_bss_65944)[0x28 / 4])(
                lbl_1_bss_65944, 1);
        *(u8*)((char*)lbl_1_bss_E78 + 0x5DD8) = 1;
        break;
    case 2: {
        s32 last = 0;
        for (;;) {
            s32 value = 0xD;
            s32 settled = 0;
            void* found =
                fn_1_13B5B4(*(void**)((char*)lbl_1_bss_E78 + 4),
                            lbl_1_data_1930);
            if (found) {
                value = ((s32(*)(void*))(*(void***)((char*)found + 4))[0x90 / 4])(found);
                settled = (value == 0xD);
            }
            for (s32 i = 0; i < 8; i++) {
                void* obj = *(void**)((char*)lbl_1_bss_4604 + 8);
                void* element = fn_1_8C04(lbl_1_bss_E78, i);
                fn_1_AD1B8(obj, i, element);
            }
            s32 flag = 0;
            if (lbl_1_bss_28B0) {
                s32 m = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
                if (lbl_1_bss_43CDC && racingMode(m))
                    flag = 1;
            }
            if (!settled)
                fn_1_3618(lbl_1_bss_730);
            if (lbl_1_bss_84C0)
                fn_1_25868(lbl_1_bss_84C0);
            if (lbl_1_bss_7178)
                fn_1_209B8(lbl_1_bss_7178);
            if (lbl_1_bss_950)
                fn_1_67F8(lbl_1_bss_950);
            if (flag)
                fn_1_10267C(lbl_1_bss_43CDC);
            fn_1_1213C(lbl_1_bss_4604);
            if (last != value) {
                for (s32 i = 0; i < 3; i++) {
                    fn_1_3618(lbl_1_bss_730);
                    fn_1_121E4(lbl_1_bss_4604, 0);
                }
                last = value;
            }
            if (flag)
                fn_1_10274C(lbl_1_bss_43CDC);
            if (!settled)
                break;
        }
        fn_1_3618(lbl_1_bss_730);
        break;
    }
    case 3:
        fn_1_3618(lbl_1_bss_730);
        fn_1_AD22C(*(void**)((char*)lbl_1_bss_4604 + 8));
        *(float*)((char*)(*(void**)((char*)lbl_1_bss_4604 + 8)) + 0x1C) =
            lbl_1_rodata_170;
        fn_1_12870(lbl_1_bss_4604);
        if (*(u8*)((char*)lbl_1_bss_E78 + 0x5DD9) == 0) {
            if (lbl_1_bss_84C0)
                *(u8*)((char*)(*(void**)((char*)lbl_1_bss_84C0 + 4)) + 0x3C) =
                    0;
        }
        if (lbl_1_bss_43CDC && lbl_1_bss_28B0) {
            s32 m = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
            if (racingMode(m))
                fn_1_103AC4(lbl_1_bss_43CDC);
        }
        if (lbl_1_bss_65944)
            ((void(*)(void*, s32))vtOf(lbl_1_bss_65944)[0x28 / 4])(
                lbl_1_bss_65944, 0);
        *(u8*)((char*)lbl_1_bss_E78 + 0x5DD8) = 0;
        break;
    }
}
