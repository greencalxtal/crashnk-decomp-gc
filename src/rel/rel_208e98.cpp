// REL unit .text 0x208E98 (fn_1_208E98): stamp update at arg1+0x48.
// Verified against the retail disassembly: slot 0x5C stamp on arg0,
// __div2i by 1000000 and __cvt_sll_flt scaled by lbl_1_rodata_17688,
// the +0x48 floor/store, slot 0x8C(dt) on arg1, then fn_801362B8 when
// the byte at +0x2C is set. Type and member names are placeholders.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores and
// arguments; GC/2.7 register allocation/scheduling differs (see the
// fuzzy rows; same stamp class as rel_1f18b0).

typedef unsigned char u8;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

struct StampVt {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct Vt8C {
    u8 pad000[0x8C];
    void (*slot8C)(void* self, f32 dt);       // +0x8C
};

struct Arg8E98 {
    u8 pad00[0x2C];
    u8 byte2C;        // +0x2C
    u8 pad2D[0x48 - 0x2D];
    f32 f48;          // +0x48
};

extern "C" {
f32 __cvt_sll_flt(s64 v);
s32 fn_801362B8(void* a, void* b);
extern f32 lbl_1_rodata_17688;
extern f32 lbl_1_rodata_1768C;
}

extern "C" s32 fn_1_208E98(void* arg0, Arg8E98* arg1) {
    s64 stamp = ((StampVt*)*(void***)arg0)->slot5C(arg0);
    f32 t = lbl_1_rodata_17688 * __cvt_sll_flt(stamp / 1000000);
    if (arg1->f48 < lbl_1_rodata_1768C)
        arg1->f48 = t;
    f32 dt = lbl_1_rodata_1768C;
    f32 diff = t - arg1->f48;
    if (!(diff < lbl_1_rodata_1768C))
        dt = diff;
    ((Vt8C*)*(void***)arg1)->slot8C(arg1, dt);
    arg1->f48 = t;
    if (arg1->byte2C != 0)
        return fn_801362B8(arg0, arg1);
    return 0;
}
