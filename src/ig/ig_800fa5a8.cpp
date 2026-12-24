// ig unit .text 0x800FA5A8-0x800FA810
// fn_800FA5A8: creates a 0xAC-byte object (base igObject, then the vtable chain), sets
// its sub-object fields and reads the word the engine globals name (+0x390). The new
// object's references are then released in reverse order and the object is freed.
// fn_800FA804 maps a string field to its header (text - 8).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_802155B8[];
extern char lbl_80218990[];
extern char lbl_80219D14[];
extern char lbl_802162A8[];
extern char __vt__13igNamedObject[];
void fn_800A66FC(void* p);
}

// Drops one reference of a counted object (count at +4, low 23 bits).
static void releaseRef(void* p) {
    if (p) {
        igU32* count = (igU32*)((igU8*)p + 4);
        *count -= 1;
        if ((*count & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

#pragma dont_inline on
extern "C" void* fn_800FA804(igU32* field) {
    return (void*)(*field - 8);
}
#pragma dont_inline reset

extern "C" void* fn_800FA5A8(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0xAC, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(igU32*)(obj + 8) = 0;
        *(void**)obj = lbl_80219D14;
        *(void**)(obj + 0xC) = 0;
        *(void**)(obj + 0x10) = 0;
        *(void**)obj = lbl_80218990;
        *(void**)(obj + 0x1C) = 0;
        *(void**)obj = lbl_802155B8;
        *(void**)(obj + 0x20) = 0;
        *(void**)obj = lbl_802162A8;
        *(void**)(obj + 0x28) = 0;
        fn_800A66FC(obj + 0x2C);
        fn_800A66FC(obj + 0x6C);
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_802162A8;
        releaseRef(*(void**)(obj + 0x28));
        *(void**)obj = lbl_802155B8;
        releaseRef(*(void**)(obj + 0x20));
        *(void**)obj = lbl_80218990;
        releaseRef(*(void**)(obj + 0x1C));
        *(void**)obj = lbl_80219D14;
        releaseRef(*(void**)(obj + 0x10));
        releaseRef(*(void**)(obj + 0xC));
        *(void**)obj = __vt__13igNamedObject;
        if (*(igU32*)(obj + 8) != 0) {
            igU32* header = (igU32*)fn_800FA804((igU32*)(obj + 8));
            igU32 count = header[1] - 1;
            header[1] = count;
            if (count == 0)
                fn_8006BD54((void*)header[0], header);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
