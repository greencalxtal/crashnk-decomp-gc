// REL unit .text 0x201024..0x2011B0: slot 0x80 forward
// (fn_1_201024), stamp update at arg0+0x28 (fn_1_20105C) and the
// byte+0x35/slot 0x84/0xB0/0xB4 setter (fn_1_201120). Verified
// against the retail disassembly.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs (same
// stamp class as rel_1f18b0).

typedef unsigned char u8;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

struct StampVt {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, s32 a);        // +0x80
};

struct Vt8C {
    u8 pad000[0x8C];
    void (*slot8C)(void* self, f32 dt);       // +0x8C
};

struct Vt84 {
    u8 pad000[0x84];
    void (*slot84)(void* self);               // +0x84
};

struct VtB0 {
    u8 pad000[0xB0];
    void (*slotB0)(void* self);               // +0xB0
    void (*slotB4)(void* self);               // +0xB4
};

struct Arg105C {
    u8 pad00[0x28];
    f32 f28;          // +0x28
};

struct Arg1120 {
    u8 pad00[0x1C];
    void* f1C;        // +0x1C
    void* f20;        // +0x20
    u8 pad24[0x35 - 0x24];
    u8 byte35;        // +0x35
};

extern "C" {
f32 __cvt_sll_flt(s64 v);
extern f32 lbl_1_rodata_175C8;
extern f32 lbl_1_rodata_175BC;
}

extern "C" void fn_1_201024(s32 arg0, void* arg1) {
    ((Vt80*)*(void***)arg1)->slot80(arg1, arg0);
}

extern "C" s32 fn_1_20105C(Arg105C* arg0, void* arg1) {
    s64 stamp = ((StampVt*)*(void***)arg1)->slot5C(arg1);
    f32 t = lbl_1_rodata_175C8 * __cvt_sll_flt(stamp / 1000000);
    if (arg0->f28 < lbl_1_rodata_175BC)
        arg0->f28 = t;
    f32 dt = lbl_1_rodata_175BC;
    f32 diff = t - arg0->f28;
    if (!(diff < lbl_1_rodata_175BC))
        dt = diff;
    ((Vt8C*)*(void***)arg0)->slot8C(arg0, dt);
    arg0->f28 = t;
    return 0;
}

extern "C" s32 fn_1_201120(Arg1120* arg0, u8 arg1) {
    arg0->byte35 = arg1;
    void* o1 = arg0->f1C;
    if (o1 != 0)
        ((Vt84*)*(void***)o1)->slot84(o1);
    void* o2 = arg0->f20;
    if (o2 != 0) {
        if (arg1 != 0)
            ((VtB0*)*(void***)o2)->slotB0(o2);
        else
            ((VtB0*)*(void***)o2)->slotB4(o2);
    }
    return 1;
}
