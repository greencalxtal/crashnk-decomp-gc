// ig unit .text 0x8004DCB4-0x8004DD14 (+ teardown to 0x8004DDF8): makes a 0x3C-byte named object, reads the 0x390
// offset from the engine globals and destroys the object (its three string fields released). Equivalent to fn_1_17A4CC.
#include "ig/ig_object.h"


#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_801F5C54[];
extern "C" char lbl_801F8940[];

// Releases the string whose data pointer is stored at obj+off (the retail igStringRef release).
static void release_str(void* obj, igU32 off) {
    igU8* s = FLD(igU8*, obj, off);
    if (!s)
        return;
    igU32 cnt = FLD(igU32, s, -4) - 1;
    FLD(igU32, s, -4) = cnt;
    if (cnt == 0)
        fn_8006BD54(FLD(void*, s, -8), s - 8);
}

extern "C" igU32 fn_8004DCB4() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x3C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
        FLD(void*, obj, 8) = 0;
        FLD(void*, obj, 0) = (void*)lbl_801F5C54;
        FLD(void*, obj, 0xC) = 0;
        FLD(void*, obj, 0x28) = 0;
        FLD(void*, obj, 0) = (void*)lbl_801F8940;
    }
    igU32 value = FLD(igU32, obj, FLD(igU32, lbl_802329D0, 0x390)); // retail loads before the null test
    if (!obj)
        return value;
    FLD(void*, obj, 0) = (void*)lbl_801F8940;
    FLD(void*, obj, 0) = (void*)lbl_801F5C54;
    release_str(obj, 0x28);
    release_str(obj, 0xC);
    FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
    release_str(obj, 0x8);
    __dl__8igObjectFPv(obj);
    return value;
}
