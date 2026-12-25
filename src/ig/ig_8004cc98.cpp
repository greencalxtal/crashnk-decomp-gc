// ig unit .text 0x8004CC98-0x8004CD8C: creates a named object (0x34 bytes), reads the 0x390 offset of the engine
// globals from it, then destroys it with its name released. Equivalent to fn_8003D440 (src/ig/ig_8003d3d8.cpp).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_801F2F50[];
extern "C" char lbl_801F8788[];

extern "C" void* fn_8004CC98() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
        FLD(void*, obj, 8) = 0;
        FLD(void*, obj, 0) = (void*)lbl_801F2F50;
        FLD(void*, obj, 0) = (void*)lbl_801F8788;
    }
    igU32 off = FLD(igU32, lbl_802329D0, 0x390);
    void* result = FLD(void*, obj, off); // retail loads before the null test
    if (!obj)
        return result;
    FLD(void*, obj, 0) = (void*)lbl_801F8788;
    FLD(void*, obj, 0) = (void*)lbl_801F2F50;
    FLD(void*, obj, 0) = (void*)__vt__13igNamedObject;
    igU8* name = FLD(igU8*, obj, 8);
    if (name) {
        igU32 cnt = FLD(igU32, name, -4) - 1;
        FLD(igU32, name, -4) = cnt;
        if (cnt == 0)
            fn_8006BD54(FLD(void*, name, -8), name - 8);
    }
    __dl__8igObjectFPv(obj);
    return result;
}
