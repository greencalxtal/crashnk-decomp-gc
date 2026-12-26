// REL unit .text 0xA0E40..0xA0E7C (from tu_0a0e40).
//
// Runs fn_1_A01A8 on the object, sets its word at +4 to a data label and
// returns the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
extern char lbl_1_data_10038;
void fn_1_A01A8(void* object, void* owner);

void* fn_1_A0E40(void* arg0, void* owner) {
    fn_1_A01A8(arg0, owner);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_10038;
    return arg0;
}
}
