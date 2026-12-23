// REL unit .text 0xE34C..0xE384 (auto unit tu_00e34c).
//
//   fn_1_E34C: release the stream at self+8 (F3C4) and flush self+4 (EF18).
//
// Retail forwards the r4 left by the caller into EF18 (E1F8 leaves it
// undefined here); 0 is used as the placeholder value.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
void fn_1_F3C4(void* self);
void fn_1_EF18(void* self, int value);
}

extern "C" void fn_1_E34C(void* self) {
    fn_1_F3C4(RDP(self, 8));
    fn_1_EF18(RDP(self, 4), 0);
}
