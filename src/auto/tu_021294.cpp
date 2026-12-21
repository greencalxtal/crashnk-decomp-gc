// REL unit .text 0x21294..0x212E0 (VA 0x21390..0x213DC, inside auto/tu_021294):
// calls fn_1_20EFC on the object, then stores 1 as a byte at +0x14C, 0.0f
// (the .rodata constant at 0x14038) at +0x150 and zero at +0x154. Returns the
// object: retail copies the argument back into r3 before the last two stores.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern "C" void fn_1_20EFC(void* p);
// The shared float 0.0f in .rodata (also read by rel_21334.cpp); a local 0.0f
// literal would add its own constant to .rodata and shift the REL.
extern const f32 lbl_1_rodata_14038;

extern "C" void* fn_1_21294(void* p) {
    fn_1_20EFC(p);
    *(u8*)((char*)p + 0x14C) = 1;
    *(f32*)((char*)p + 0x150) = lbl_1_rodata_14038;
    *(u32*)((char*)p + 0x154) = 0;
    return p;
}
