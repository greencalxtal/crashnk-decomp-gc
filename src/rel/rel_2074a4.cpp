// REL unit .text 0x2074A4 (fn_1_2074A4): stamp update at arg1+0xA4.
// Verified against the retail disassembly: slot 0x5C stamp on arg0,
// __div2i by 1000000 and __cvt_sll_flt scaled by lbl_1_rodata_17668,
// the +0xA4 floor/store, slot 0x8C(dt) on arg1, slot 0x80(arg1, arg0).
// Type and member names are placeholders.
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

struct Vt8C80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, void* a);      // +0x80
    u8 pad84[0x8C - 0x84];
    void (*slot8C)(void* self, f32 dt);       // +0x8C
};

struct Arg74A4 {
    u8 pad00[0xA4];
    f32 fA4;          // +0xA4
};

extern "C" {
f32 __cvt_sll_flt(s64 v);
extern f32 lbl_1_rodata_17668;
extern f32 lbl_1_rodata_1766C;
}

extern "C" s32 fn_1_2074A4(void* arg0, Arg74A4* arg1) {
    s64 stamp = ((StampVt*)*(void***)arg0)->slot5C(arg0);
    f32 t = lbl_1_rodata_17668 * __cvt_sll_flt(stamp / 1000000);
    if (arg1->fA4 < lbl_1_rodata_1766C)
        arg1->fA4 = t;
    f32 dt = lbl_1_rodata_1766C;
    f32 diff = t - arg1->fA4;
    if (!(diff < lbl_1_rodata_1766C))
        dt = diff;
    ((Vt8C80*)*(void***)arg1)->slot8C(arg1, dt);
    arg1->fA4 = t;
    ((Vt8C80*)*(void***)arg1)->slot80(arg1, arg0);
    return 0;
}
