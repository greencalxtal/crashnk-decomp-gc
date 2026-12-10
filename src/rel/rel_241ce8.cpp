// REL unit .text 0x241CE8..0x241D50 (from tu_241ce8).
//
// Registers the member at +0x14 with fn_1_23FA88 under a class-name string,
// re-registers the object, and returns 1 when fn_1_23FA04 reports the arg as
// empty (0 otherwise).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef unsigned char u8;

struct Obj {
    char pad[0x14];
    s32 f14;  // 0x14
};

extern "C" {
int fn_1_23FA88(void* arg, const char* str, s32 n);
void fn_1_2418B4(void* self, void* arg);
u8 fn_1_23FA04(void* arg);
extern char lbl_1_rodata_17E58[];

s32 fn_1_241CE8(Obj* self, void* arg) {
    fn_1_23FA88(arg, lbl_1_rodata_17E58, self->f14);
    fn_1_2418B4(self, arg);
    return fn_1_23FA04(arg) ? 0 : 1;
}
}
