// REL unit .text 0x144A54..0x144AA8: delete a heap object whose allocator is
// at +0 and whose second virtual function (slot 0x0C of the vtable at +4) is
// the destructor. It is the slot-1 variant of
// src/rel/twins/destruct_free_vtable4.tpl (9 copies in the REL).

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
    virtual void destruct(short flags);  // vtable +0x0C
};

extern "C" void fn_1_144A54(Action* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
