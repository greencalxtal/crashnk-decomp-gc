// REL unit .text 0x288194..0x2881F8: deleting destructor of a derived class
// whose base destructor is inlined: installs the derived vtable
// (lbl_1_data_3655C), runs the base destructor (lbl_1_data_3CF0), and for a
// positive delete flag hands the object, the word at +4 and the object size
// (15) to fn_1_236F64. Near variant of rel/twins/dtor_derived_free_size19.tpl
// (size 19); one identical copy elsewhere in the REL.
//
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* lbl_1_data_3655C[];
void* lbl_1_data_3CF0[];
void fn_1_236F64(void* self, void* arg, int n);

static inline void fn_1_288194_base(void* self) {
    if (self != 0) {
        *(void**)self = lbl_1_data_3CF0;
    }
}

void* fn_1_288194(void* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_3655C;
        fn_1_288194_base(self);
        if (flags > 0) {
            fn_1_236F64(self, *(void**)((char*)self + 4), 15);
        }
    }
    return self;
}
}
