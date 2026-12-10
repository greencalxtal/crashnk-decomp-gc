// REL unit .text 0xB76BC..0xB7714: destructor of a derived object. When the
// object is non-null it installs its vtable at +4 and runs the base
// destructor with flags 0; then the object owned at +0 is released through
// virtual slot 0x2C with the object as argument. 8 identical copies.
//
// Names are local placeholders: only offsets, vtable slots and call targets
// are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct Base;

struct Owned {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void release(Base* self);  // 0x2C
};

struct Base {
    Owned* f0;      // 0x00
    void** vt;      // 0x04
};

extern "C" char lbl_1_data_10FD8;
extern "C" void fn_1_B64C8(Base* self, s32 flags);

extern "C" void fn_1_B76BC(Base* self) {
    if (self != 0) {
        self->vt = (void**)&lbl_1_data_10FD8;
        fn_1_B64C8(self, 0);
    }
    self->f0->release(self);
}
