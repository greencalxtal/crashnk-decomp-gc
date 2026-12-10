// REL unit .text 0x151450..0x1514F0: deleting destructor of an object whose
// vtable word sits at +4. Resets the vtable to the derived one, then to the
// base one while destroying the members at +0xC and +0x10 through their
// virtual destructors (slot +0xC), and frees the object when the flag is
// positive. 6 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef short s16;

struct Member {
    void* pad0;              // 0x00
    virtual void v0();       // vtable +0x08
    virtual void destroy();  // vtable +0x0C
};

extern void* lbl_1_data_1D304[];
extern void* lbl_1_data_1C834[];
extern "C" void fn_80006E00(void* ptr);

extern "C" void* fn_1_151450(void* self, s16 flags) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D304;
        if (self != 0) {
            ((void**)self)[1] = lbl_1_data_1C834;
            Member* m = *(Member**)((char*)self + 0xC);
            if (m != 0) {
                m->destroy();
            }
            Member* m2 = *(Member**)((char*)self + 0x10);
            if (m2 != 0) {
                m2->destroy();
            }
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
