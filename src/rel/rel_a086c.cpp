// REL unit .text 0xA086C..0xA08B0: constructor that runs fn_1_A01A8, installs
// the vtable lbl_1_data_10018 at +4, clears the word at +0x14 and returns the
// object (the fn_1_258E0 shape with other offsets).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_10018[];
void* fn_1_A01A8(void* self, void* owner);

void* fn_1_A086C(void* self, void* a) {
    fn_1_A01A8(self, a);
    *(void**)((char*)self + 4) = lbl_1_data_10018;
    *(u32*)((char*)self + 0x14) = 0;
    return self;
}
}
