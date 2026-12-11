// REL unit .text 0x21A5C..0x21AC8 (auto/tu_021a5c): refresh the embedded
// helper at +0x14, and when it reports state 3, hand its value to the object's
// vtable slot 0x14 as a by-address argument.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_21648(void* helper);
int fn_1_20E40(void* helper);
int fn_1_20EB0(void* helper);
}

extern "C" void fn_1_21A5C(char* self) {
    fn_1_21648(self + 0x14);
    if (fn_1_20E40(self + 0x14) == 3) {
        int value = fn_1_20EB0(self + 0x14);
        ((void (*)(void*, int*, int, int))(*(void***)self)[0x14 / 4])(self, &value, 0, 0);
    }
}
