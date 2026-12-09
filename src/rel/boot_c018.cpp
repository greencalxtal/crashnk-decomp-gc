// REL unit .text 0xC018..0xC084: deleting destructor of a class three levels
// deep (vtable pointer at +4, each base destructor inlined and resetting the
// vtable). 185 copies in the REL (src/rel/twins/dtor_vtable4_3.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* lbl_1_data_1D38[];
extern "C" void* lbl_1_data_1D54[];
extern "C" void* lbl_1_data_1D70[];
extern "C" void fn_80006E00(void* ptr);

static inline void fn_1_C018_base2(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D70;
    }
}

static inline void fn_1_C018_base1(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D54;
        fn_1_C018_base2(self);
    }
}

extern "C" void* fn_1_C018(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D38;
        fn_1_C018_base1(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
