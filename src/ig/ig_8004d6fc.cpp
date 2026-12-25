// ig unit .text 0x8004D6FC-0x8004D7B8: makes a 0x14-byte object of the named class at lbl_801F8A24, reads the field at
// the 0x390 offset of the engine globals, then destroys the object. Equivalent to fn_80128370 (src/ig/ig_80128340.cpp).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_801F8A24[];

extern "C" igU32 fn_8004D6FC() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
        FLD(void*, obj, 8) = 0;
        FLD(void*, obj, 0) = (void*)lbl_801F8A24;
    }
    igU32 value = FLD(igU32, obj, FLD(igU32, lbl_802329D0, 0x390)); // retail loads before the null test
    if (!obj)
        return value;
    FLD(void*, obj, 0) = (void*)lbl_801F8A24;
    FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
    igU8* name = FLD(igU8*, obj, 8);
    if (name) {
        igU32 cnt = FLD(igU32, name, -4) - 1;
        FLD(igU32, name, -4) = cnt;
        if (cnt == 0)
            fn_8006BD54(FLD(void*, name, -8), name - 8);
    }
    __dl__8igObjectFPv(obj);
    return value;
}
