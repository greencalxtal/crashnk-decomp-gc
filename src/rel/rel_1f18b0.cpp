// REL unit .text 0x1F18B0..0x1F19F4: clear the +0x24/+0x28 words and
// call fn_80112FA0; then the stamp update (slot 0x5C seconds via
// __div2i/__cvt_sll_flt, the +0x2C floor and the +0x244 modulo gate,
// fn_1_1F143C, and the +0x44 flag-word toggle around fn_801362B8).
// Verified against the retail disassembly. Type and member names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

struct GlobFB {
    u8 pad000[0x244];
    u32 f244;         // +0x244
};

struct FlagObj {
    u8 pad00[0xC];
    u32 fC;           // +0x0C
};

struct StampVt {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct Arg18 {
    u8 pad00[0x24];
    s32 f24;          // +0x24
    s32 f28;          // +0x28
    u8 pad2C[0x44 - 0x2C];
    FlagObj* f44;     // +0x44 (only f30/f2C offsets used via cast below)
};

struct Inner18 {
    u8 pad000[0x2C];
    f32 f2C;          // +0x2C
    u32 f30;          // +0x30
};

extern "C" {
void fn_80112FA0(void* a);
void fn_1_1F143C(void* a, void* b, u32 phase, f32 c);
void fn_801362B8(void* a, void* b, void* c);
extern GlobFB* lbl_1_bss_58FB8;
}

extern "C" void fn_1_1F18B0(Arg18* arg0) {
    arg0->f24 = 0;
    arg0->f28 = 0;
    fn_80112FA0(arg0);
}

extern "C" void fn_1_1F18F0(void* arg0, Inner18* arg1) {
    s64 stamp = ((StampVt*)*(void***)arg0)->slot5C(arg0);
    f32 t = 0.001f * (f32)(stamp / 1000000);
    if (arg1->f2C < 0.0f)
        arg1->f2C = t;
    f32 var1 = 0.0f;
    f32 diff = t - arg1->f2C;
    if (!(diff < 0.0f))
        var1 = diff;
    u32 phase = lbl_1_bss_58FB8->f244 % arg1->f30;
    if (phase == (u32)(arg1->f30 - 1))
        arg1->f2C = t;
    fn_1_1F143C(arg1, arg0, phase, var1);
    FlagObj* flagObj = *(FlagObj**)((char*)arg0 + 0x44);
    flagObj->fC = flagObj->fC | 4;
    fn_801362B8(arg0, arg1, flagObj);
    flagObj = *(FlagObj**)((char*)arg0 + 0x44);
    flagObj->fC = flagObj->fC & ~4u;
}
