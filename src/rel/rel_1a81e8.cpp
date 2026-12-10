// REL unit .text 0x1A81E8..0x1A823C (GUI object teardown, from tu_1a782c).
//
// Dispatches one virtual slot of the object's vtable with this as the
// receiver, then releases the object through its allocator. The slot is the
// thirteenth virtual function (vtable +0x38 of the vtable at +4); writing it
// as a virtual call is what makes mwcc use the r12 indirect-call scratch like
// retail (an explicit vtable struct loads it into r5 instead).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);   // vtable +0x2C
};

struct Owned {
    Allocator* allocator;           // 0x00
};

struct Obj : Owned {
    virtual void v0();              // vtable +0x08
    virtual void v1();              // vtable +0x0C
    virtual void v2();              // vtable +0x10
    virtual void v3();              // vtable +0x14
    virtual void v4();              // vtable +0x18
    virtual void v5();              // vtable +0x1C
    virtual void v6();              // vtable +0x20
    virtual void v7();              // vtable +0x24
    virtual void v8();              // vtable +0x28
    virtual void v9();              // vtable +0x2C
    virtual void v10();             // vtable +0x30
    virtual void v11();             // vtable +0x34
    virtual void destruct(short flags);  // vtable +0x38
};

extern "C" void fn_1_1A81E8(Obj* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
