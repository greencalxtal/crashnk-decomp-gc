// REL unit .text 0xF774..0xF7C8: delete a heap object whose allocator is at
// +0 and whose fourteenth virtual function (slot 0x3C of the vtable at +4) is
// the destructor, then let the allocator free it. It is the slot-13 variant of
// src/rel/twins/destruct_free_vtable4.tpl (4 copies in the REL).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned short u16;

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

struct Action : Owned {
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
    virtual void v12();             // vtable +0x38
    virtual void destruct(short flags);  // vtable +0x3C
};

extern "C" void fn_1_F774(Action* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
