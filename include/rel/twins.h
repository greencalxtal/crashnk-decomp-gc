#ifndef REL_TWINS_H
#define REL_TWINS_H

// Types shared by the twin templates (src/rel/twins/*.tpl). They describe only
// what the retail instructions show (offsets and vtable slots); names are
// placeholders, as in the units the templates come from.

typedef signed long s32;
typedef unsigned char u8;
typedef unsigned long u32;

struct TwinAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

// vtable at 0, allocator at 4
struct TwinAction {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void destruct(short flags);  // vtable +0x20
    TwinAllocator* allocator;   // 0x04
};

// allocator at 0
struct TwinOwned {
    TwinAllocator* allocator;   // 0x00
};

struct TwinHolder30 {
    u8 pad0[0x30];
    void* member;               // 0x30
};

// singleton object whose state word (+0x24) has bit 2 set once initialised
struct TwinSingleton {
    u8 pad0[0x24];
    u32 state;                  // 0x24
};

struct TwinList {
    void* allocator;            // 0x00
    s32 count;                  // 0x04
    void* items;                // 0x08
};

#endif
