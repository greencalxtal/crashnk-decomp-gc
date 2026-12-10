// Engine unit .text 0x8008B468..0x8008B5A4: creates an instance with three
// vtable stores, reads its default-value slot, then destroys it (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag, void* pool);
void __ct__8igObjectFv(void*);
void __dl__8igObjectFPv(void*);
extern char lbl_801FEB08[];
extern char lbl_801FE974[];
extern char lbl_801FFD50[];
}

static inline void release(void* object) {
    if (object) {
        igObject* o = (igObject*)object;
        o->_refCount--;
        if ((o->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" void* fn_8008B468(void* a, void* b, void* pool) {
    char* object = (char*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0, pool);
    if (object) {
        __ct__8igObjectFv(object);
        *(void**)object = lbl_801FEB08;
        *(void**)object = lbl_801FE974;
        *(void**)object = lbl_801FFD50;
        *(void**)(object + 0x10) = 0;
        *(void**)(object + 0x14) = 0;
        *(void**)(object + 0x18) = 0;
    }
    void* value = *(void**)(object + lbl_802329D0->_390);
    if (object) {
        *(void**)object = lbl_801FFD50;
        if (object + 0x18)
            release(*(void**)(object + 0x18));
        if (object + 0x14)
            release(*(void**)(object + 0x14));
        if (object + 0x10)
            release(*(void**)(object + 0x10));
        __dl__8igObjectFPv(object);
    }
    return value;
}
