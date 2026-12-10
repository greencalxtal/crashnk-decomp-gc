// REL unit .text 0x240978..0x2409DC (from tu_240978).
//
// Deleting destructor of a derived class whose base destructor is inlined:
// installs the derived vtable, runs the base destructor, and when the delete
// flag is positive passes the object, the word at +4 and 26 to fn_1_236F64.
// The same shape as the dtor_derived template, with the deallocation call
// taking arguments.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* lbl_1_data_34948[];
void* lbl_1_data_3CF0[];
void fn_1_236F64(void* self, void* arg, int n);

static inline void base_dtor(void* self) {
    if (self != 0) {
        *(void**)self = lbl_1_data_3CF0;
    }
}

void* fn_1_240978(void* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_34948;
        base_dtor(self);
        if (flags > 0) {
            fn_1_236F64(self, *(void**)((char*)self + 4), 26);
        }
    }
    return self;
}
}
