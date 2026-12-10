// REL unit .text 0x2C164..0x2C1E0: deleting destructor of a class four levels
// deep (vtable pointer at +4, each base destructor inlined and resetting the
// vtable). 5 more copies, each with its own outermost vtable label
// (src/rel/twins/dtor_vtable4_4.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* lbl_1_data_376C[];
extern "C" void* lbl_1_data_12588[];
extern "C" void* lbl_1_data_1E1B0[];
extern "C" void* lbl_1_data_1D70[];
extern "C" void fn_80006E00(void* ptr);

static inline void fn_1_2C164_base3(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D70;
    }
}

static inline void fn_1_2C164_base2(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1E1B0;
        fn_1_2C164_base3(self);
    }
}

static inline void fn_1_2C164_base1(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_12588;
        fn_1_2C164_base2(self);
    }
}

extern "C" void* fn_1_2C164(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_376C;
        fn_1_2C164_base1(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
