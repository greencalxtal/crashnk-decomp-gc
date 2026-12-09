// REL unit .text 0x1A81E8..0x1A823C (GUI object teardown, from tu_1a782c).
//
// Dispatches one virtual slot of the object's explicit vtable with this as
// the receiver, then releases the object through its allocator.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(unsigned long size); // 0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);           // 0x2C
};

struct Obj;

struct VTable {
    u8 pad00[0x38];
    void (*fn38)(Obj* self, int flags);      // 0x38
};

struct Obj {
    Allocator* allocator;                   // 0x00
    VTable* vtable;                         // 0x04
};

extern "C" void fn_1_1A81E8(Obj* self) {
    self->vtable->fn38(self, -1);
    self->allocator->free(self);
}
