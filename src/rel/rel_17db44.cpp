// REL unit .text 0x17DB44..0x17DC00: fn_1_17DB44.
// Allocates a 0x180-byte object, runs the base constructor, stores the vtables
// and clears the words the constructor leaves, initialises the members at
// +0x64 and +0x118 through fn_800A66FC, then reads the pointer at
// (*lbl_802329D0)->0x390 of the object, destroys the object through
// fn_1_17DC00 (flag 1) and returns that pointer.

#include "rel/twins.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_800A66FC(void* p);
void* fn_1_17DC00(void* obj, s32 flag);
extern char lbl_1_data_1E2F8;
extern char lbl_80219D14;
extern char lbl_1_data_1F95C;
extern void* lbl_802329D0;
}

static inline void put(void* o, u32 off, u32 v) {
    *(u32*)((char*)o + off) = v;
}

extern "C" void* fn_1_17DB44() {
    void* o = __nw__8igObjectFUlP12igMemoryPool(0x180, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        put(o, 0x00, (u32)&lbl_1_data_1E2F8);
        put(o, 0x08, 0);
        put(o, 0x00, (u32)&lbl_80219D14);
        put(o, 0x0C, 0);
        put(o, 0x10, 0);
        put(o, 0x00, (u32)&lbl_1_data_1F95C);
        put(o, 0x1C, 0);
        fn_800A66FC((char*)o + 0x64);
        put(o, 0xCC, 0);
        put(o, 0xD0, 0);
        put(o, 0x10C, 0);
        put(o, 0x110, 0);
        fn_800A66FC((char*)o + 0x118);
    }
    void* g = lbl_802329D0;
    u32 off = *(u32*)((char*)g + 0x390);
    void* result = *(void**)((char*)o + off);
    fn_1_17DC00(o, 1);
    return result;
}
