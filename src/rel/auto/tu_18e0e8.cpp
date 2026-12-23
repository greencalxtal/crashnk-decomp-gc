// REL unit .text 0x18E0E8..0x18E234 (Level data and scene object classes):
// getMetaObject-style builder (fn_1_18E0E8). EQUIVALENT, not matching: same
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
extern u8 lbl_1_data_209E4[];
extern u8 lbl_1_data_209EC[];
extern void fn_80057240(...);
extern void fn_800590E4(void* p);
extern void igCompoundMetaField_getMetaObject(void);
extern void fn_1_188B94(void);
extern void fn_1_18E234(void);
extern void fn_1_18DFA4(void);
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

// fn_1_18E0E8 (0x18E0E8, 332 bytes): meta object of slot +0x378 into *self.
extern "C" void fn_1_18E0E8(void* self) {
    build_meta((void**)self, lbl_1_bss_49DC8 + 0x378, (void*)igCompoundMetaField_getMetaObject,
               (void*)fn_1_188B94, (void*)fn_1_18E234, lbl_1_data_209EC, 0x38,
               (void*)fn_1_18DFA4, (void*)0, lbl_1_data_209E4);
}
