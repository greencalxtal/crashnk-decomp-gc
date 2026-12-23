// REL unit .text 0x14497C..0x1449A0 (from tu_14497c).
//
// A four-argument constructor: stores the first argument at +0, installs the
// table at lbl_1_data_1C7E8 at +4, clears +8, then stores the fourth argument
// at +0xC and the third at +0x10 (the register order of the source arguments
// is r4, r5, r6).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1C7E8[]; // the table

void fn_1_14497C(void* self, int a, int b, int c) {
    *(int*)((char*)self + 0x00) = a;
    *(void**)((char*)self + 0x04) = lbl_1_data_1C7E8;
    *(int*)((char*)self + 0x08) = 0;
    *(int*)((char*)self + 0x0C) = c;
    *(int*)((char*)self + 0x10) = b;
}
} // extern "C"
