// REL unit .text 0x9EA8..0x9F40 and .ctors word 0xC: fn_1_9EA8, the TU's
// static initializer (the retail .ctors word names it directly).
//
// It stores the three float limits loaded from __float_epsilon, __float_max
// and __float_min at lbl_1_bss_2720+0x94, +0x98 and +0x9C, then fills the
// 0x4C-byte object at lbl_1_bss_2720+0xA4 (lbl_1_bss_27C4): +0x00 = 3,
// +0x08 = 2, +0x0C = 9, +0x18..+0x20 = 10, +0x30 = 1 (byte), +0x34 = -1, the
// other words and bytes it names are zero. Names are retail symbols; the
// offsets come from build/GCNE7D/main_rel/asm/auto/tu_009ea8.s.
//
// Not byte-matching: the retail function is the .ctors target, so this unit
// reaches it through a file-scope object whose constructor calls it. The
// .ctors word then names this unit's __sinit, which runs fn_1_9EA8 once at
// REL load, as retail does.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" char lbl_1_bss_2720[];
extern "C" int __float_epsilon[];
extern "C" int __float_max[];
extern "C" int __float_min[];

static inline void st32(char* base, unsigned off, u32 v) {
    *(u32*)(base + off) = v;
}

static inline void st8(char* base, unsigned off, u32 v) {
    *(u8*)(base + off) = (u8)v;
}

extern "C" void fn_1_9EA8() {
    char* base = lbl_1_bss_2720;
    *(f32*)(base + 0x94) = *(f32*)__float_epsilon;
    *(f32*)(base + 0x98) = *(f32*)__float_max;
    *(f32*)(base + 0x9C) = *(f32*)__float_min;

    // lbl_1_bss_27C4: the first word through base, the rest through obj.
    st32(base, 0xA4, 3);
    char* obj = base + 0xA4;
    st32(obj, 0x04, 0);
    st32(obj, 0x08, 2);
    st32(obj, 0x0C, 9);
    st32(obj, 0x10, 0);
    st32(obj, 0x14, 0);
    st32(obj, 0x18, 10);
    st32(obj, 0x1C, 10);
    st32(obj, 0x20, 10);
    st32(obj, 0x24, 0);
    st32(obj, 0x28, 0);
    st32(obj, 0x2C, 0);
    st8(obj, 0x30, 1);
    st32(obj, 0x34, (u32)-1);
    st8(obj, 0x38, 0);
    st8(obj, 0x39, 0);
    st32(obj, 0x3C, 0);
    st8(obj, 0x40, 0);
}

// Runs fn_1_9EA8 once at REL load (the .ctors word of this unit).
struct Sinit9EA8 {
    Sinit9EA8() {
        fn_1_9EA8();
    }
};
static Sinit9EA8 sSinit9EA8;
