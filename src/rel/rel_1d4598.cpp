// REL unit .text 0x1D4598..0x1D4600 (from tu_1d4598).
//
// fn_1_1D4598(arg0, arg1): global at lbl_1_bss_52990: +0x1C = arg1;
//   +0x20 = arg0-1; obj = fn_1_136A10(*(void**)(*lbl_1_bss_730+0x54), 1)
//   (lbl_80233CF8-style pointer global: retail loads the pointer value
//   then +0x54); +0x14 = slot1C(obj, global+0x1C value).
//   fn_1_136A10 takes exactly two arguments (other decompiled units);
//   r5/r6 at the call are leftover lis registers.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct Global52990 {
    char pad0[0x14];
    void* f14;       // 0x14
    char pad18[4];
    s32 f1C;         // 0x1C
    s32 f20;         // 0x20
};

extern "C" {
extern Global52990 lbl_1_bss_52990;
extern void* lbl_1_bss_730;
void* fn_1_136A10(void* a, s32 b);
}

extern "C" void fn_1_1D4598(s32 arg0, s32 arg1) {
    Global52990* g = &lbl_1_bss_52990;
    void* obj;
    void* result;
    void** vt;

    g->f1C = arg1;
    g->f20 = arg0 - 1;
    obj = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    vt = *(void***)obj;
    result = ((void* (*)(void*, s32))vt[0x1C / 4])(obj, g->f1C);
    g->f14 = result;
}
