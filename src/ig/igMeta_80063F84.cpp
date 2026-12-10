// Engine unit .text 0x80063F84..0x800640A8: creates an instance with three
// reference members, reads a context slot, then destroys it (fn_80063F84).
#include "ig/ig_types.h"

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void*);
extern "C" void __dl__8igObjectFPv(void*);
extern "C" void fn_800590E4(void*);
extern "C" char lbl_801FB7F8[];
extern "C" char* lbl_802329D0;

static inline void release(void* object) {
    if (object) {
        *(igU32*)((char*)object + 4) = *(igU32*)((char*)object + 4) - 1;
        if ((*(igU32*)((char*)object + 4) & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

extern "C" igS32 fn_80063F84(void) {
    char* object = (char*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (object) {
        __ct__8igObjectFv(object);
        *(void**)object = lbl_801FB7F8;
        *(void**)(object + 8) = 0;
        *(void**)(object + 0xC) = 0;
        *(void**)(object + 0x10) = 0;
    }
    igS32 value = *(igS32*)(object + *(igS32*)(lbl_802329D0 + 0x390));
    if (object) {
        *(void**)object = lbl_801FB7F8;
        if (object + 0x10)
            release(*(void**)(object + 0x10));
        if (object + 0xC)
            release(*(void**)(object + 0xC));
        if (object + 8)
            release(*(void**)(object + 8));
        __dl__8igObjectFPv(object);
    }
    return value;
}
