// REL unit .text 0x4030..0x40A8 (engine boot: memory pool init).
//
// Clears 11 words of the context at 0x58, registers the pool table in
// lbl_1_data_CF0 ("initIGMemPools") and starts the two DOL allocator hooks on
// the pointer at 0x7C. The rest of the original TU stays in auto units.
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern char lbl_1_data_CF0[];

extern "C" {
void fn_1_40A8(void* o);
void fn_1_44EC(void* o, int a, int b, const char* name);
void fn_800DF1E0(u32 v);
void fn_800DF1EC(u32 v);

void fn_1_4030(void* arg0) {
    fn_1_40A8(arg0);
    for (s32 i = 0; i < 0xB; i++) {
        ((u32*)arg0)[i + 0x16] = 0;
    }
    fn_1_44EC(arg0, 1, 0, lbl_1_data_CF0);
    u32 v = *(u32*)((u8*)arg0 + 0x7C);
    fn_800DF1E0(v);
    fn_800DF1EC(v);
}
}
