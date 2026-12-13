// REL unit .text 0x1F5768 (fn_1_1F5768): gated stamp update.
// Verified against the retail disassembly: byte gate at
// lbl_1_bss_59A58, vtable slot 0x5C stamp, __div2i by 1000000 and
// __cvt_sll_flt scaled by 0.001f, the +0x20 floor/store,
// per-item fn_1_1F5004 calls at arg0+0xA4, tail fn_801362B8.
// Type and member names are placeholders.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

struct StampVt {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct Arg5768 {
    u8 pad00[0x20];
    f32 f20;          // +0x20
    s32 f24;          // +0x24
    void* pad28;
    void** items2C;   // +0x2C
};

extern "C" {
s32 fn_1_1F5004(void* a, void* b, f32 c);
s32 fn_801362B8(void* a, void* b);
extern u8 lbl_1_bss_59A58;
}

extern "C" s32 fn_1_1F5768(void* arg0, Arg5768* arg1) {
    if (lbl_1_bss_59A58 != 0)
        return 0;
    s64 stamp = ((StampVt*)*(void***)arg0)->slot5C(arg0);
    f32 t = 0.001f * (f32)(stamp / 1000000);
    if (arg1->f20 < 0.0f)
        arg1->f20 = t;
    f32 dt = 0.0f;
    f32 diff = t - arg1->f20;
    if (!(diff < 0.0f))
        dt = diff;
    for (s32 i = 0; i < arg1->f24; i++)
        fn_1_1F5004(arg1->items2C[i], (char*)arg0 + 0xA4, dt);
    arg1->f20 = t;
    return fn_801362B8(arg0, arg1);
}
