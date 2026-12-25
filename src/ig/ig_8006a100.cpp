// Engine unit .text 0x8006A100..0x8006A1CC: allocates a 0x3C-byte temporary
// object, runs its constructor fn_8006A00C, reads the default-value slot at
// lbl_802329D0->_390 from it, then sets the vtable chain, frees the name at
// +0xC and deletes the object again. Returns the slot value.
// Equivalent, not matching: when the allocation fails retail reads the slot
// from address `_390` (an unmapped low address); here it returns 0 instead.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FC530[]; // vtables of the three classes, last one wins
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
void* fn_8006A00C(void* self);
}

extern "C" igU32 fn_8006A100(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x3C, 0);
    if (obj)
        obj = fn_8006A00C(obj);
    igU32 value = *(igU32*)((igU8*)obj + lbl_802329D0->_390); // retail loads before the null test
    if (!obj)
        return value;

    *(void**)obj = lbl_801FC530;
    *(void**)obj = lbl_801FB55C;
    *(void**)obj = lbl_801F9E10;

    char* name = *(char**)((igU8*)obj + 0xC);
    if (name) {
        igS32* count = (igS32*)(name - 4);
        void** block = (void**)(name - 8);
        if (--*count == 0)
            fn_8006BD54(*block, block);
    }
    __dl__8igObjectFPv(obj);
    return value;
}
