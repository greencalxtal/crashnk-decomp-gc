// REL unit .text 0x219F4..0x21A5C (inside auto/tu_02197c): reset the embedded
// helper at +0x14, cache its extent and re-run the object's virtual reset.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" {
void fn_1_20CBC(void* helper, void*);
int fn_1_20EB0(void* helper);
}

// Dummy virtuals put call() at retail slot 0x14 (8 + 4 * 3).
struct SelfVt {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void call(int a, int b, int c);
};

extern "C" void fn_1_219F4(char* self, void* a2) {
    fn_1_20CBC(self + 0x14, a2);
    *(int*)(self + 0x8) = fn_1_20EB0(self + 0x14);
    *(int*)(self + 0xC) = 0;
    *(int*)(self + 0x10) = 0;
    ((SelfVt*)self)->call(0, 0, 0);
}
