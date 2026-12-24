// REL unit .text 0xB61B8..0xB6200: tail-call shims into the 0xB6164 / 0xB617C helpers
// (self is the sub-object at +0x30) and a three-field object setup (B61C8).
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern "C" void fn_1_B6164(char* self, u32 x);
extern "C" void fn_1_B617C(char* self);
extern char lbl_1_data_CD70;
extern char lbl_1_data_CD54;
extern char lbl_1_data_10F40;

extern "C" void fn_1_B61B8(char* self, u32 x) {
    fn_1_B6164(self - 0x30, x);
}

extern "C" void fn_1_B61C0(char* self) {
    fn_1_B617C(self - 0x30);
}

extern "C" void fn_1_B61C8(char* self, void* a, s16 h) {
    *(void**)(self + 0) = a;
    *(void**)(self + 4) = (void*)&lbl_1_data_CD70;
    *(void**)(self + 4) = (void*)&lbl_1_data_CD54;
    *(void**)(self + 4) = (void*)&lbl_1_data_10F40;
    *(s16*)(self + 8) = h;
    *(u32*)(self + 0x1C) = 0;
}
