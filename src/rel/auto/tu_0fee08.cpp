// main_rel unit .text 0xFEE08-0xFF378: HUD element reset (FEE08) and the
// per-frame HUD timer step (FEEB4). The widget keeps its timer at +0x64, its
// state at +0x68 (the race state read at 28B0+0x24C), its child text handles at
// +0x6C and its shown flag at +0x5C.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;

extern "C" void* lbl_1_bss_28B0;  // race state
extern "C" void* lbl_1_bss_84C0;  // timing context
extern "C" void* lbl_1_bss_43CDC; // widget manager
extern "C" void* lbl_1_bss_53BAC; // check meta
extern "C" void* lbl_802408D8;    // check meta
extern "C" char lbl_1_data_15348[];
extern "C" f32 lbl_1_rodata_15D70;
extern "C" f32 lbl_1_rodata_15D74;
extern "C" f32 lbl_1_rodata_15D78;
extern "C" f32 lbl_1_rodata_15D7C;
extern "C" f32 lbl_1_rodata_15D80;
extern "C" f32 lbl_1_rodata_15D84;
extern "C" f32 lbl_1_rodata_15D88;
extern "C" f32 lbl_1_rodata_15D8C;
extern "C" f32 lbl_1_rodata_15D90;

extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8011318C(void* a, void* b);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" s32 fn_1_1031B8(void* mgr, void* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
extern "C" void fn_1_FF540(void* self);

static void setVisible(void* self, s32 visible) {
    void** vt = *(void***)((char*)self + 4);
    ((void (*)(void*, s32))vt[0x2C / 4])(self, visible);
}

extern "C" void fn_1_FEE08(void* self) {
    char* s = (char*)self;
    s[0x5C] = 0;
    *(f32*)(s + 0x64) = lbl_1_rodata_15D70;
    *(s32*)(s + 0x68) = -1;
    void* obj = *(void**)(s + 0x58);
    void* arg = *(void**)(s + 0x60);
    if (obj == 0 || (fn_8005A5AC(obj, lbl_802408D8) & 0xFF) == 0) {
        obj = 0;
    }
    fn_8011318C(obj, arg);
    setVisible(self, 0);
    fn_1_FF540(self);
}

extern "C" void fn_1_FEEB4(void* self) {
    char* s = (char*)self;
    void* obj = *(void**)(s + 0x58);
    char* tab = lbl_1_data_15348;
    if (obj == 0 || (fn_8005A5AC(obj, lbl_1_bss_53BAC) & 0xFF) == 0) {
        obj = 0;
    }

    // Time since the race timer started, in seconds, from the timing block.
    char* ctx = (char*)lbl_1_bss_84C0;
    char* blk = *(char**)(ctx + 4);
    f32 elapsed = lbl_1_rodata_15D74 * (f32)*(u32*)(blk + 0xC);
    char* st = (char*)lbl_1_bss_28B0;

    if (s[0x5C] != 0) {
        f32 limit = lbl_1_rodata_15D78 + (*(f32*)(s + 0x64) - lbl_1_rodata_15D7C);
        if (elapsed > limit) {
            setVisible(self, 0);
            s[0x5C] = 0;
        }
    } else {
        if (*(s32*)(st + 0x24C) == 3 && lbl_1_rodata_15D70 == *(f32*)(s + 0x64)) {
            *(f32*)(s + 0x64) = lbl_1_rodata_15D80 + elapsed;
            setVisible(self, 1);
        }
        f32 t = *(f32*)(s + 0x64);
        if (t > lbl_1_rodata_15D70 && elapsed > t - lbl_1_rodata_15D7C
            && elapsed < lbl_1_rodata_15D78 + (t - lbl_1_rodata_15D7C)) {
            // 64-bit field at +0x58/+0x5C of the object, negated, to vslot 0x90.
            u32 hi = *(u32*)((char*)obj + 0x58);
            u32 lo = *(u32*)((char*)obj + 0x5C);
            s64 neg = -(s64)(((u64)hi << 32) | (u64)lo);
            void** vt = *(void***)obj;
            ((void (*)(void*, s64))vt[0x90 / 4])(obj, neg);
            vt = *(void***)obj;
            ((void (*)(void*, f32))vt[0x88 / 4])(obj, lbl_1_rodata_15D84);

            void* obj2 = *(void**)(s + 0x58);
            void* arg = *(void**)(s + 0x60);
            if (obj2 == 0 || (fn_8005A5AC(obj2, lbl_802408D8) & 0xFF) == 0) {
                obj2 = 0;
            }
            fn_80112E94(obj2, arg);
            s[0x5C] = 1;
            fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xBC, 0, 0, 0, lbl_1_rodata_15D70, lbl_1_rodata_15D84);
            *(s32*)(s + 0x6C) = fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xD0, 0, 0, 0, lbl_1_rodata_15D88,
                                            lbl_1_rodata_15D84);
        }
    }

    // State machine on the race state (+0x24C); the state is kept at +0x68.
    s32 old = *(s32*)(s + 0x68);
    s32 nw = *(s32*)(st + 0x24C);
    if (nw == old) {
        return;
    }
    if (nw == 3) {
        f32 d = elapsed - *(f32*)(s + 0x64);
        if (!(d >= lbl_1_rodata_15D8C)) {
            return;
        }
        fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xE0, 0, 0, 0, lbl_1_rodata_15D70, lbl_1_rodata_15D84);
        *(s32*)(s + 0x68) = nw;
        if (*(s32*)(s + 0x6C) == -1) {
            return;
        }
        fn_1_FF540(self);
        *(s32*)(s + 0x6C) = fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xD0, 0, 0, 0, lbl_1_rodata_15D80,
                                        lbl_1_rodata_15D84);
    } else if (nw == 4) {
        fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xE0, 0, 0, 0, lbl_1_rodata_15D70, lbl_1_rodata_15D84);
        *(s32*)(s + 0x68) = nw;
        if (*(s32*)(s + 0x6C) == -1) {
            return;
        }
        fn_1_FF540(self);
        *(s32*)(s + 0x6C) = fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xD0, 0, 0, 0, lbl_1_rodata_15D90,
                                        lbl_1_rodata_15D84);
    } else if (nw == 5) {
        fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xE0, 0, 0, 0, lbl_1_rodata_15D70, lbl_1_rodata_15D84);
        *(s32*)(s + 0x68) = nw;
        if (*(s32*)(s + 0x6C) == -1) {
            return;
        }
        fn_1_FF540(self);
        *(s32*)(s + 0x6C) = fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xD0, 0, 0, 0, lbl_1_rodata_15D84,
                                        lbl_1_rodata_15D84);
    } else if (nw == 6) {
        fn_1_1031B8(lbl_1_bss_43CDC, tab + 0xEC, 0, 0, 0, lbl_1_rodata_15D70, lbl_1_rodata_15D84);
        *(s32*)(s + 0x68) = nw;
        fn_1_FF540(self);
    }
}
