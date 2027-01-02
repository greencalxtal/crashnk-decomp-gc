// REL unit .text 0xC0D8..0xC108: forward to virtual slot 0x14 of the object
// held at +0x0C (no result used). Names are placeholders; offsets verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct BootInner {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14(void* stream);  // vtable +0x14
};

struct BootOuter {
    int pad[3];
    BootInner* inner;  // +0x0C
};

// const: the load is scheduled before the LR store, as in retail.
extern "C" void fn_1_C0D8(const BootOuter* self, void* stream) {
    self->inner->v14(stream);
}
