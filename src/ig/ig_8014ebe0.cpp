// Engine unit .text 0x8014EBE0..0x8014ED24: fn_8014EBE0, a probe that builds an
// igObject (0x38 bytes), reads one default word through the engine global
// (+0x390) and destroys the object again. Equivalent C: the vtable stores and the
// destruction chain follow the retail order; a failed allocation faults as in retail
// (retail would read the low memory word at offset 0).

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" void fn_800590E4(void* p);
extern "C" char lbl_80220DE8[];
extern "C" char lbl_80220D18[];
extern "C" igU8* lbl_802329D0;

/* Release of a counted object: count at +4, destroyed when the low 23 bits reach 0. */
static inline void igRelease(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc = *rc - 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void* fn_8014EBE0() {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x38, NULL);
    void* result = NULL;

    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80220DE8;
        *(igU32*)(obj + 0x8) = 0;
        *(void**)(obj + 0x28) = NULL;
        *(void**)obj = lbl_80220D18;
        *(void**)(obj + 0x2C) = NULL;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    result = *(void**)(obj + *(igU32*)(lbl_802329D0 + 0x390));

    if (obj) {
        *(void**)obj = lbl_80220D18;
        igRelease(*(void**)(obj + 0x2C));
        *(void**)obj = lbl_80220DE8;
        igRelease(*(void**)(obj + 0x28));
        igRelease(*(void**)(obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
