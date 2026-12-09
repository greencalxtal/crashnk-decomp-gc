// REL unit .text 0x1DB178..0x1DB228 (VV rendering: 64-bit time/position
// helpers).
//
// Type, member and helper names are local placeholders: only offsets, vtable
// slots and call targets are verified from retail. fn_1_1DB178 takes an
// unused second word, a 64-bit value in the next register pair, and combines
// it with the 64-bit result of a virtual call. The 64-bit field at 0x38 has
// its high word first (big-endian), which fn_1_1DB208 returns in r3:r4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

// Object whose vtable has entries at +0x8C (returns f32) and +0x94 (returns
// u64). The leading slots are placeholders so the two land at those offsets.
struct VObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual f32 getF();     // +0x8C
    virtual void v34();
    virtual u64 getU();     // +0x94
};

extern "C" {
f32 __cvt_sll_flt(s64 v);
void __cvt_dbl_usll(f32 v);

void fn_1_1DB178(VObj* self, s32 unused, s64 delta) {
    (void)unused;
    f32 f = self->getF();
    u64 v = self->getU();
    __cvt_dbl_usll(f * __cvt_sll_flt(delta + (s64)v));
}

void fn_1_1DB1FC(void* self, s32 unused, s64 v) {
    (void)unused;
    *(u64*)((u8*)self + 0x38) = v;
}

u64 fn_1_1DB208(void* self) {
    return *(u64*)((u8*)self + 0x38);
}

void fn_1_1DB218(void* self, f32 f) {
    *(f32*)((u8*)self + 0x30) = f;
}

f32 fn_1_1DB220(void* self) {
    return *(f32*)((u8*)self + 0x30);
}
}
