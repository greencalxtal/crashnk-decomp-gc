// REL unit .text 0x1E0C0..0x1E0F0: constructor storing an argument, a base
// vtable, a cleared word, the derived vtable and a byte flag. 1 more copy.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    u32 f0;             // 0x00
    void* f4;           // 0x04
    u32 f8;             // 0x08
    u8 pad[4];          // 0x0C
    u8 b10;             // 0x10
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_25D8[];

extern "C" void* fn_1_1E0C0(Obj* self, u32 arg) {
    self->f0 = arg;
    self->f4 = lbl_1_data_23E8;
    self->f8 = 0;
    self->f4 = lbl_1_data_25D8;
    self->b10 = 1;
    return self;
}
