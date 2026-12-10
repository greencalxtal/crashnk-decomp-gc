// REL unit .text 0x2B3DA0..0x2B3E04: deleting destructor of a derived class
// whose base destructor is inlined. Installs the derived vtable, runs the
// base destructor (its own label here, not the shared one), and for a
// positive delete flag hands the object, the word at +4 and size 0x16 to
// fn_1_236F64. Variant of fn_1_37FE4 (size 16).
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
extern char lbl_1_data_38A98;
extern char lbl_1_data_38AB4;
void fn_1_236F64(void* object, void* field, s32 flags);

static inline void fn_1_2B3DA0_base(void* self) {
    if (self != 0) {
        *(void**)self = &lbl_1_data_38AB4;
    }
}

void* fn_1_2B3DA0(void* self, short flags) {
    if (self != 0) {
        *(void**)self = &lbl_1_data_38A98;
        fn_1_2B3DA0_base(self);
        if (flags > 0) {
            fn_1_236F64(self, *(void**)((char*)self + 4), 0x16);
        }
    }
    return self;
}
}
