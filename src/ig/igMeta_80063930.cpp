// Engine unit .text 0x80063930..0x80063A20: creates an instance, reads its
// default value, then destroys it.
#include "ig/ig_types.h"

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag, void* pool);
extern "C" void __ct__8igObjectFv(void*);
extern "C" void __dl__8igObjectFPv(void*);
extern "C" void fn_800590E4(void*);
extern "C" char lbl_801FB8B0[]; // the vtable
extern "C" char* lbl_802329D0;

static inline void release(void* object) {
    if (object) {
        igU32 count = *(igU32*)((char*)object + 4) - 1;
        *(igU32*)((char*)object + 4) = count;
        if ((count & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

extern "C" igS32 fn_80063930(void* pool) {
    char* object = (char*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0, pool);
    if (object) {
        __ct__8igObjectFv(object);
        *(void**)object = lbl_801FB8B0;
        *(void**)(object + 0xC) = 0;
        *(void**)(object + 0x10) = 0;
    }
    igS32 value = *(igS32*)(object + *(igS32*)(lbl_802329D0 + 0x390));
    if (object) {
        *(void**)object = lbl_801FB8B0;
        if (object + 0x10)
            release(*(void**)(object + 0x10));
        if (object + 0xC)
            release(*(void**)(object + 0xC));
        __dl__8igObjectFPv(object);
    }
    return value;
}
