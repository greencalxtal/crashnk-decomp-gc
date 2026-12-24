// REL unit .text 0x86A40..0x86C14 (fn_1_86A40), plus the small helpers
// fn_1_86B08 (compare a counter against a global), fn_1_86B3C (init),
// fn_1_86BA4 (release).
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef signed short s16;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void (*FnSet)(void*, void*);
typedef void* (*FnAlloc)(void*, s32, s32);
typedef void* (*FnGet)(void*, s32);

extern "C" char lbl_1_data_F224[];
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_84C0;
extern "C" f32 lbl_1_rodata_14A98;

extern "C" u32 fn_1_86C14();
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" u32 __cvt_fp2unsigned(double);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" void fn_80006E00(void* p);

// fn_1_86A40: fills the 27-entry u32 table at obj+0xc from the reader's floats.
extern "C" void fn_1_86A40(void* self) {
    u32 nm = fn_1_86C14();
    void* r30 = fn_1_6EE4(lbl_1_bss_E78, (char*)nm);
    f32 f31 = lbl_1_rodata_14A98;
    for (s32 k = 0; k < 0x1b; k++) {
        f32 v = f31 * fn_1_1798B0(r30, k + 0xb, 2);
        u32* arr = *(u32**)((char*)self + 0xc);
        arr[k] = __cvt_fp2unsigned(v);
    }
    fn_1_179630(r30, -1);
    void* inner = *(void**)r30;
    VCALL(FnSet, inner, 0x2c)(inner, r30);
    *((u8*)self + 9) = 1;
}

extern "C" s32 fn_1_86B08(void* self, s32 idx) {
    u32* arr = *(u32**)((char*)self + 0xc);
    u32 v = arr[idx - 2];
    void* g = lbl_1_bss_84C0;
    void* h = *(void**)((char*)g + 0x10);
    u32 lim = *(u32*)((char*)h + 0xc);
    return v >= lim;
}

extern "C" void* fn_1_86B3C(void* obj, void* owner) {
    char* o = (char*)obj;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F224;
    o[8] = 0;
    o[9] = 0;
    *(void**)(o + 0xc) = VCALL(FnAlloc, owner, 0x20)(owner, 0x6c, 4);
    return obj;
}

extern "C" void* fn_1_86BA4(void* obj, s32 flags) {
    char* o = (char*)obj;
    if (o == 0) return 0;
    *(char**)(o + 4) = lbl_1_data_F224;
    void* owner = *(void**)o;
    VCALL(FnSet, owner, 0x2c)(owner, *(void**)(o + 0xc));
    if ((s16)flags > 0) fn_80006E00(o);
    return obj;
}
