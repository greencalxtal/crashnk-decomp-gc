// REL unit .text 0x18D9BC..0x18DB10 (Level data and scene object classes): one
// getMetaObject-style builder (fn_1_18D9BC). EQUIVALENT, not matching: same
// once-guard, fn_80057240 argument values and refcount tail as retail; the
// frame layout and register allocation differ.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern u8 lbl_1_data_20978[];
extern u8 lbl_1_data_2096C[];
extern void fn_80057240(...);
extern void fn_800590E4(void* p);
extern void fn_80058D54(void);
extern void fn_1_17D784(void);
extern void fn_1_18DB10(void);
extern void fn_1_18D8A4(void);
extern void fn_1_18DB64(void);
}

static void ref_inc(void* p) {
    if (p) ++*(u32*)((u8*)p + 4);
}

static void ref_dec(void* p) {
    if (p) {
        u32* rc = (u32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

static void build_meta(void** self, void* slot, void* parent, void* hook, void* getmeta,
                       void* name, s32 size, void* a8, void* a10, void* a12) {
    void* v[2];
    u8* g = lbl_1_bss_49DC8;
    if (!(s8)g[0x1EA]) { g[0x1E9] = 0; g[0x1EA] = 1; }
    if (!g[0x1E9]) g[0x1E9] = 1;
    fn_80057240(&v[0], 0, slot, parent, hook, getmeta, name, size, a8, (void*)0, a10, (void*)0, a12);
    v[1] = v[0];
    ref_inc(v[1]);
    ref_dec(v[0]);
    *self = v[1];
    ref_inc(*self);
    ref_dec(v[1]);
}

// fn_1_18D9BC (0x18D9BC, 340 bytes): build the meta object of slot +0x364 and
// store a counted reference to it in *self.
extern "C" void fn_1_18D9BC(void* self) {
    build_meta((void**)self, lbl_1_bss_49DC8 + 0x364, (void*)fn_80058D54, (void*)fn_1_17D784,
               (void*)fn_1_18DB10, lbl_1_data_20978, 0x10, (void*)fn_1_18D8A4,
               (void*)fn_1_18DB64, lbl_1_data_2096C);
}
