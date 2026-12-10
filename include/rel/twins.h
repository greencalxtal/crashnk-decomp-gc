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

// TwinOwned plus a vtable at +4 (the base without virtuals comes first)
struct TwinOwnedAction : TwinOwned {
    virtual void destruct(short flags);     // vtable +0x08
};

// the same with one more slot before the destructor (vtable +0x0C)
struct TwinOwnedAction1 : TwinOwned {
    virtual void v0();                      // vtable +0x08
    virtual void destruct(short flags);     // vtable +0x0C
};

// the same with two more slots before the destructor (vtable +0x10)
struct TwinOwnedAction2 : TwinOwned {
    virtual void v0();                      // vtable +0x08
    virtual void v1();                      // vtable +0x0C
    virtual void destruct(short flags);     // vtable +0x10
};

// the same with four more slots before the destructor (vtable +0x18)
struct TwinOwnedAction4 : TwinOwned {
    virtual void v0();                      // vtable +0x08
    virtual void v1();                      // vtable +0x0C
    virtual void v2();                      // vtable +0x10
    virtual void v3();                      // vtable +0x14
    virtual void destruct(short flags);     // vtable +0x18
};

// the same with twelve more slots before the destructor (vtable +0x38)
struct TwinOwnedAction12 : TwinOwned {
    virtual void v0();                      // vtable +0x08
    virtual void v1();                      // vtable +0x0C
    virtual void v2();                      // vtable +0x10
    virtual void v3();                      // vtable +0x14
    virtual void v4();                      // vtable +0x18
    virtual void v5();                      // vtable +0x1C
    virtual void v6();                      // vtable +0x20
    virtual void v7();                      // vtable +0x24
    virtual void v8();                      // vtable +0x28
    virtual void v9();                      // vtable +0x2C
    virtual void v10();                     // vtable +0x30
    virtual void v11();                     // vtable +0x34
    virtual void destruct(short flags);     // vtable +0x38
};

// the same with thirteen more slots before the destructor (vtable +0x3C)
struct TwinOwnedAction13 : TwinOwned {
    virtual void v0();                      // vtable +0x08
    virtual void v1();                      // vtable +0x0C
    virtual void v2();                      // vtable +0x10
    virtual void v3();                      // vtable +0x14
    virtual void v4();                      // vtable +0x18
    virtual void v5();                      // vtable +0x1C
    virtual void v6();                      // vtable +0x20
    virtual void v7();                      // vtable +0x24
    virtual void v8();                      // vtable +0x28
    virtual void v9();                      // vtable +0x2C
    virtual void v10();                     // vtable +0x30
    virtual void v11();                     // vtable +0x34
    virtual void v12();                     // vtable +0x38
    virtual void destruct(short flags);     // vtable +0x3C
};

// script-event object of the evt_* units: doEvent is vtable slot 7
// (offset +0x1C) because CodeWarrior prepends two destructor slots
struct TwinEvtObject {
    virtual s32 v0();
    virtual s32 v1();
    virtual s32 v2();
    virtual s32 v3();
    virtual s32 v4();
    virtual s32 doEvent(s32 state);   // vtable +0x1C
};

// generic virtual interface with fifteen slots: v14 is at vtable +0x40
// (CodeWarrior prepends two destructor slots)
struct TwinVirt16 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
};

struct TwinHolder30 {
    u8 pad0[0x30];
    void* member;               // 0x30
};

// State dispatch (fn_1_153608 group): the allocator object has its vptr at 0
// and alloc at vtable +0x1C (sixth virtual).
struct TwinStateAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

// handle payload: vptr at +4, release at vtable +0x0C, get at +0x10
struct TwinStateInnerBase {
    u32 pad0;                       // 0x00
};
struct TwinStateInner : TwinStateInnerBase {
    virtual void v0();              // vtable +0x08
    virtual void release();         // vtable +0x0C
    virtual int get();              // vtable +0x10
};

struct TwinStateHandle {
    u8 pad0[0xC];
    TwinStateInner* fC;             // 0x0C
    TwinStateInner* f10;            // 0x10
};

struct TwinStateSink {
    u8 pad0[0x10];
    void* f10;                      // 0x10
};

struct TwinStateCtx {
    TwinStateAllocator* f0;         // 0x00
    u32 f4;                         // 0x04
    TwinStateSink* f8;              // 0x08
    u32 fC;                         // 0x0C
    TwinStateHandle* f10;           // 0x10
};

// Reference-counted object released by release_ref_counted.tpl: the count
// lives in the low 23 bits at +4.
struct TwinRefCounted {
    u32 f0;         // 0x00
    u32 refs;       // 0x04
};

// singleton object whose state word (+0x24) has bit 2 set once initialised
struct TwinSingleton {
    u8 pad0[0x24];
    u32 state;                  // 0x24
};

// owner object released by release_owner.tpl: child at 0, item array at 8
struct Owner {
    u32 pad0;       // 0x00
    u32 count;      // 0x04
    void* items;    // 0x08
};

struct TwinList {
    void* allocator;            // 0x00
    s32 count;                  // 0x04
    void* items;                // 0x08
};

// Reference-counted object (count in the low 23 bits at +4) and an array of
// such pointers with a vtable at +0x10 (the 45 copies in tu_1b1a94).
struct TwinRefObj {
    u32 vtable;     // 0x00
    u32 refs;       // 0x04
};

struct TwinRefArray {
    s32 count;          // 0x00
    s32 f4;             // 0x04
    s32 f8;             // 0x08
    TwinRefObj** items; // 0x0C
    void* vtable;       // 0x10
};

// --- shapes of the near-twin units (distance-1 band) ------------------------

// word move: copy +0x18 to +0x14
struct TwinMove14_18 {
    u8 pad0[0x14];
    s32 f14;            // 0x14
    s32 f18;            // 0x18
};

// array of words at +0x10
struct TwinArray16 {
    u8 pad0[0x10];
    s32* items;         // 0x10
};

// one pointer at +0
struct TwinObj0Ptr {
    void* p;            // 0x00
};

// a word and a pointer
struct TwinObj4Ptr {
    s32 f0;             // 0x00
    void* p;            // 0x04
};

// one pointer at +0x10
struct TwinObj10Ptr {
    u8 pad0[0x10];
    void* p;            // 0x10
};

// one pointer at +0x30
struct TwinObj30Ptr {
    u8 pad0[0x30];
    void* p;            // 0x30
};

// TwinOwnedAction12 with an int argument in the last slot (vtable +0x34)
struct TwinOwnedAction12i : TwinOwned {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int);
};

// a string pointer at +0x8 of the wrapped object, and a bare char pointer
struct TwinStr8 {
    u8 pad0[8];
    char* str;          // 0x08
};

struct TwinWrapStr8 {
    TwinStr8* f0;       // 0x00
};

struct TwinChars {
    char* f0;           // 0x00
};

// fixed pool used by register_pool_value.tpl: item array at +0x90, count at
// +0x94
struct TwinRegisterPool {
    char pad[0x90];
    void** items;  // 0x90
    s32 count;     // 0x94
};

// item searched by find_first_vcall_c.tpl: the virtual method called sits at
// vtable +0xC
struct TwinFindEntry {
    virtual void v0();
    virtual void* find(void* a, void* b);  // vtable +0xC
};

// container searched by find_first_vcall_c.tpl: item array at +0x10, count
// at +0xC
struct TwinFindContainer {
    char pad[0xC];
    s32 count;               // 0x0C
    TwinFindEntry** items;   // 0x10
};

// object handled by field14_register_name.tpl: a 32-bit field at +0x14
struct TwinField14 {
    char pad[0x14];
    s32 f14;  // 0x14
};

// three floats, and an object with one such vector at +0x28
// (store_vec3_28.tpl)
struct TwinVec3 {
    float x, y, z;
};

struct TwinVec3At28 {
    char pad[0x28];
    TwinVec3 v;  // 0x28
};

// sub-object with a vptr and one more word, and an object holding one at +4,
// a second vptr at +0xC and a flag byte at +0x10 (init_sub_vtable.tpl)
struct TwinSub8 {
    void* vptr;  // 0x00
    void* f4;    // 0x04
};

struct TwinInitSubVtable {
    void* p0;       // 0x00
    TwinSub8 sub;   // 0x04
    void* pC;       // 0x0C
    u8 f10;         // 0x10
};

// object whose +8 member receives the result of a call on its +0 member
// (store_call_result_*.tpl)
struct TwinStoreTarget {
    char pad0[0x10];
    void* f10;      // 0x10
};

struct TwinStoreObj {
    void* f0;               // 0x00
    char pad4[4];
    TwinStoreTarget* f8;    // 0x08
};

#endif
