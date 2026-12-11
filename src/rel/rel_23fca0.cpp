// REL unit .text 0x23FCA0..0x23FCEC: constructor that runs fn_1_241B54,
// installs the vtable lbl_1_data_348B8 at +0, stores the second argument at
// +0xF0 and returns the object. 3 identical copies
// (src/rel/twins/ctor_vtable0_store_f0.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct TwinCtorF0 {
    void* vt;       // 0x00
    char pad4[0xEC];
    void* f0F0;     // 0xF0
};

extern "C" void fn_1_241B54(void* self);
extern "C" char lbl_1_data_348B8[];

extern "C" void* fn_1_23FCA0(TwinCtorF0* self, void* arg) {
    fn_1_241B54(self);
    self->vt = lbl_1_data_348B8;
    self->f0F0 = arg;
    return self;
}
