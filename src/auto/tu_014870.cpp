// REL unit .text 0x14870..0x148EC (inside auto/tu_014870): constructor of the
// resource-attribute object. Stores the owner at +0, installs the base vtable
// at +4 (lbl_1_data_2270) and then the derived one (lbl_1_data_2260), clears
// the ready byte at +0x18, initialises the float defaults through fn_1_14AC0
// and loads two named CSV rows through fn_1_14934.
//
// EQUIVALENT, not matching: only the register allocation around the two
// vtable stores differs (docs/EQUIVALENT.md).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Self {
    void* f0;      // 0x00
    void** vptr;   // 0x04
    u8 pad8[0x10];
    u8 b18;  // 0x18
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2260[];
extern "C" void fn_1_14AC0(Self* self);
extern "C" void fn_1_14934(Self* self, void* name);

extern "C" Self* fn_1_14870(Self* self, void* owner, void* name1,
                           void* name2) {
    self->f0 = owner;
    self->vptr = lbl_1_data_2270;
    self->vptr = lbl_1_data_2260;
    self->b18 = 0;
    fn_1_14AC0(self);
    fn_1_14934(self, name1);
    fn_1_14934(self, name2);
    return self;
}
