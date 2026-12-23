// REL unit .text 0x1EF064-0x1EF3B0: fn_1_1EF064 and fn_1_1EF210 dispatch an arg object
// to the child at self+0x14, by meta 0x58F28 (first branch) or 0x2413B0 (second branch).
// fn_1_1EF210 returns the 'result != -1' test of fn_8011318C, fn_1_1EF064 returns 1/0.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define FLDU(p, off) (*(u32*)((u8*)(p) + (off)))
#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

extern "C" {
extern void* lbl_1_bss_58F28;
extern void* lbl_802413B0;
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
void fn_80112E94(void* a, void* b);
s32 fn_8011318C(void* a, void* b);
}

static void addRef(void* p) {
    if (p) FLDU(p, 4) += 1;
}

static void release(void* p) {
    if (p && ((FLDU(p, 4) -= 1) & 0x7FFFFF) == 0) fn_800590E4(p);
}

extern "C" s32 fn_1_1EF064(void* self, void* arg) {
    if (fn_8005A5AC(arg, lbl_1_bss_58F28)) {
        void* o = (arg && fn_8005A5AC(arg, lbl_1_bss_58F28)) ? arg : 0;
        addRef(o);
        if (*(u8*)((u8*)o + 0x18) == 1) {
            ((void (*)(void*, void*, void*))VFN(FLD(self, 0x14), 0x80))(FLD(self, 0x14), 0, FLD(o, 0x1c));
        } else {
            fn_80112E94(FLD(self, 0x14), FLD(o, 0x1c));
        }
        release(o);
        return 1;
    }
    if (!fn_8005A5AC(arg, lbl_802413B0)) return 0;
    void* o2 = (arg && fn_8005A5AC(arg, lbl_802413B0)) ? arg : 0;
    addRef(o2);
    fn_80112E94(FLD(self, 0x14), FLD(o2, 0x14));
    release(o2);
    return 0;
}

extern "C" s32 fn_1_1EF210(void* self, void* arg) {
    if (fn_8005A5AC(arg, lbl_1_bss_58F28)) {
        void* o = (arg && fn_8005A5AC(arg, lbl_1_bss_58F28)) ? arg : 0;
        addRef(o);
        s32 r = fn_8011318C(FLD(self, 0x14), FLD(o, 0x1c));
        release(o);
        return r != -1;
    }
    if (!fn_8005A5AC(arg, lbl_802413B0)) return 0;
    void* o2 = (arg && fn_8005A5AC(arg, lbl_802413B0)) ? arg : 0;
    addRef(o2);
    s32 r = fn_8011318C(FLD(self, 0x14), FLD(o2, 0x14));
    release(o2);
    return r != -1;
}
