// REL unit .text 0x153368..0x1533E8: deleting destructor of a class whose
// vtable word sits at +4: resets it, destroys the member at +0x10 through its
// virtual destructor, resets the base vtable and frees when the flag is
// positive. 25 more copies elsewhere in the REL.
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef int s32;
typedef short s16;

struct Member {
    void* pad0;              // 0
    virtual void destroy();  // vtable at +4
};

extern void* lbl_1_data_1D314[];
extern void* lbl_1_data_1C858[];
extern "C" void fn_80006E00(void* ptr);

extern "C" void* fn_1_153368(void* self, s16 flags) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D314;
        Member* m = *(Member**)((char*)self + 0x10);
        m->destroy();
        if (self != 0) {
            ((void**)self)[1] = lbl_1_data_1C858;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
