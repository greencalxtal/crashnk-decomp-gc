// REL unit .text 0x213FE0..0x214004 (inside auto/tu_213e90): step the index
// at +0x44 through a 0x18-byte descriptor table.
//
// `*(int*)(self+0x44) = *(int*)((char*)lbl_1_rodata_17700
//                               + *(int*)(self+0x44) * 0x18 + arg * 4);`
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_rodata_17700[];

void fn_1_213FE0(char* self, int arg);
}

void fn_1_213FE0(char* self, int arg) {
    int index = *(int*)(self + 0x44);
    *(int*)(self + 0x44) =
        *(int*)(lbl_1_rodata_17700 + index * 0x18 + arg * 4);
}
