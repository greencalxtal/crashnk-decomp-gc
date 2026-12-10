// REL unit .text 0x96F4..0x9760 (from tu_0094b0).
//
// Deleting destructor of a class three levels deep with the vtable pointer at
// +0: each base destructor is inlined and resets the vtable, then the object
// is freed when the delete flag is positive. The same shape as boot_c018.cpp
// (dtor_vtable4_3.tpl) with the vtable at 0 instead of +4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* lbl_1_data_1B5C[];
void* lbl_1_data_1B78[];
void* lbl_1_data_1C04[];
void fn_80006E00(void* ptr);

static inline void fn_1_96F4_base2(void* self) {
    if (self != 0) {
        ((void**)self)[0] = lbl_1_data_1C04;
    }
}

static inline void fn_1_96F4_base1(void* self) {
    if (self != 0) {
        ((void**)self)[0] = lbl_1_data_1B78;
        fn_1_96F4_base2(self);
    }
}

void* fn_1_96F4(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[0] = lbl_1_data_1B5C;
        fn_1_96F4_base1(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}
