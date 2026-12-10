// Engine unit .text 0x80092D58..0x80092DD8: creates a 0x54-byte engine
// object, stores its vtable chain, reads the default-value slot and destroys
// the object, returning the slot (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80201A48[];
void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
}

extern "C" igS32 fn_80092D58() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x54, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_801FEB08;
        *(void**)obj = lbl_801FE974;
        *(void**)obj = lbl_80201A48;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return value;
}
