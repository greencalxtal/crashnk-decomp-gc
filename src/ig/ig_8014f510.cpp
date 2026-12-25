// Engine unit .text 0x8014F510..0x8014F6D0: fn_8014F510 (the same registration as
// fn_8014EECC for a second class, bound to lbl_802428D0) and fn_8014F5DC, a probe
// that builds a 0x28-byte object, reads the default word at +0x390 and destroys it.
// Equivalent C: retail vtable store order kept; a failed allocation faults as in retail.

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80056738(void* object, const void* a, const void* b, const void* c, igS32 value);
extern "C" void* fn_800575B0(void* arg);
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" void fn_800590E4(void* p);
extern "C" igU8* lbl_802329D0;
extern "C" void* lbl_80242858;
extern "C" void* lbl_802428D0;
extern "C" char lbl_80220E90[];
extern "C" char lbl_80220E40[];
extern "C" char lbl_80220EE0[];
extern "C" char lbl_8021EAD0[];

/* Release of a counted object: count at +4, destroyed when the low 23 bits reach 0. */
static inline void igRelease(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc = *rc - 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void fn_8014F510() {
    void* meta = lbl_80242858;
    igS32 index = fn_80056B18(meta);
    igU8* obj;

    fn_800566BC(meta, lbl_80220E90 + 0x10, 1);
    obj = (igU8*)fn_80056674(meta, index);
    if (lbl_802428D0 == NULL)
        lbl_802428D0 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));

    *(void**)(obj + 0x38) = lbl_802428D0;
    obj[0x34] = 1;
    fn_80056738(meta, lbl_80220E90 + 0x1C, lbl_80220E90 + 0x20, lbl_80220E90 + 0x24, index);
}

extern "C" void* fn_8014F5DC() {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x28, NULL);
    void* result = NULL;

    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80220E40;
        *(igU32*)(obj + 0x8) = 0;
        *(void**)obj = lbl_8021EAD0;
        *(void**)obj = lbl_80220EE0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    result = *(void**)(obj + *(igU32*)(lbl_802329D0 + 0x390));

    if (obj) {
        *(void**)obj = lbl_80220EE0;
        *(void**)obj = lbl_8021EAD0;
        *(void**)obj = lbl_80220E40;
        igRelease(*(void**)(obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
