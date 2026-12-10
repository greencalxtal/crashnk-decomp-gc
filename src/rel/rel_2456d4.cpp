// REL unit .text 0x2456D4..0x245644: constructor of a large object.
// Runs the first base constructor, installs the class vtable at +0, runs the
// second base constructor, stores the argument at +0xF0, clears +0xF4 and
// bumps the global instance counter. 2 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef unsigned char u8;

extern void* lbl_1_data_34C24[];
extern u32 lbl_1_data_34C20;

struct Obj {
    void* vt;           // 0x00
    u8 pad[0xEC];       // 0x04
    u32 fF0;            // 0xF0
    u32 fF4;            // 0xF4
};

extern "C" void fn_1_241B54(Obj*);
extern "C" void fn_1_2419F0(Obj*);

extern "C" Obj* fn_1_2456D4(Obj* self, u32 arg) {
    fn_1_241B54(self);
    *(void**)self = lbl_1_data_34C24;
    fn_1_2419F0(self);
    self->fF0 = arg;
    self->fF4 = 0;
    lbl_1_data_34C20++;
    return self;
}
