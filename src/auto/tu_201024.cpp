// REL unit .text 0x201024..0x2011B0 (auto/tu_201024): three small virtual
// forwarders on the VV rendering/effects object graph.
//
// fn_1_201024 forwards its first argument to vtable slot 0x80 of its second
// argument and returns that call's result.
//
// fn_1_20105C reads a 64-bit tick count from vtable slot 0x5C of its second
// argument, divides it by 1000000, scales by 0.001f and folds it into an
// accumulator at +0x28 of its first argument: the stored value is the new
// sample when the old accumulator is below 0.0f, and the call to slot 0x8C
// receives max(0.0f, sample - accumulator). The accumulator then takes the
// new sample. Returns 0.
//
// fn_1_201120 stores its flag byte at +0x35, notifies the object at +0x1C
// through slot 0x84 when present, and calls slot 0xB0 (flag set) or slot 0xB4
// (flag clear) on the object at +0x20 when present. Returns 1.
//
// Retail constants: 0.0f at lbl_1_rodata_175BC, 0.001f at lbl_1_rodata_175C8.
// Names are local placeholders: only offsets, slots and constants are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef long long s64;

// Interface of the objects these forwarders call. Slot k sits at byte
// 8 + 4k (no RTTI: two words precede the first virtual), so the retail
// offsets 0x5C, 0x80, 0x84, 0x8C, 0xB0 and 0xB4 are slots 21, 30, 31, 33,
// 42 and 43. Only the used slots have real signatures; the others are
// placeholders that keep the offsets.
struct VObj {
    virtual void s00(void);
    virtual void s01(void);
    virtual void s02(void);
    virtual void s03(void);
    virtual void s04(void);
    virtual void s05(void);
    virtual void s06(void);
    virtual void s07(void);
    virtual void s08(void);
    virtual void s09(void);
    virtual void s10(void);
    virtual void s11(void);
    virtual void s12(void);
    virtual void s13(void);
    virtual void s14(void);
    virtual void s15(void);
    virtual void s16(void);
    virtual void s17(void);
    virtual void s18(void);
    virtual void s19(void);
    virtual void s20(void);
    virtual s64 s21(void);
    virtual void s22(void);
    virtual void s23(void);
    virtual void s24(void);
    virtual void s25(void);
    virtual void s26(void);
    virtual void s27(void);
    virtual void s28(void);
    virtual void s29(void);
    virtual u32 s30(void* a);
    virtual void s31(void);
    virtual void s32(void);
    virtual void s33(f32 arg);
    virtual void s34(void);
    virtual void s35(void);
    virtual void s36(void);
    virtual void s37(void);
    virtual void s38(void);
    virtual void s39(void);
    virtual void s40(void);
    virtual void s41(void);
    virtual void s42(void);
    virtual void s43(void);
};


extern "C" u32 fn_1_201024(void* a, void* b) {
    return ((VObj*)b)->s30(a);
}

extern "C" int fn_1_20105C(void* self, void* obj) {
    s64 ticks = ((VObj*)obj)->s21();
    f32 sample = 0.001f * (f32)(ticks / 1000000LL);
    f32* accum = (f32*)((char*)self + 0x28);
    if (*accum < 0.0f) {
        *accum = sample;
    }
    f32 delta = sample - *accum;
    f32 arg = (delta >= 0.0f) ? delta : 0.0f;
    ((VObj*)self)->s33(arg);
    *accum = sample;
    return 0;
}

extern "C" int fn_1_201120(void* self, u8 flag) {
    *((u8*)self + 0x35) = flag;
    void* a = *(void**)((char*)self + 0x1C);
    if (a != 0) {
        ((VObj*)a)->s31();
    }
    void* b = *(void**)((char*)self + 0x20);
    if (b != 0) {
        if (flag != 0) {
            ((VObj*)b)->s42();
        } else {
            ((VObj*)b)->s43();
        }
    }
    return 1;
}
