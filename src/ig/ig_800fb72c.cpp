// ig unit .text 0x800FB72C-0x800FB8E8
// fn_800FB72C: lazily builds the object lbl_8023F1F8 from the table lbl_80216388.
// fn_800FB788: creates a 0x38-byte object (two vtable stores, then the final one),
// reads the word at lbl_802329D0+0x390 from it and releases it again.

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_80216388[];
extern igU32 lbl_8023F1F8;
extern char lbl_802164A0[];
extern char lbl_80219D14[];
extern char __vt__13igNamedObject[];
void* fn_80054328(void* a, void* b, void* c, int n);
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

// Drops one reference of a string (header 8 bytes before the text: block at +0, count at +4).
static void releaseStr(void* s) {
    if (s) {
        igU8* h = (igU8*)s - 8;
        igU32* count = (igU32*)(h + 4);
        if (--*count == 0)
            fn_8006BD54(*(void**)h, h);
    }
}

extern "C" void* fn_800FB72C(void) {
    igU8* t = (igU8*)lbl_80216388;
    if (lbl_8023F1F8 == 0)
        lbl_8023F1F8 = (igU32)fn_80054328(t + 0x2C, t + 0x1C, t + 0x24, 2);
    return (void*)lbl_8023F1F8;
}

extern "C" igS32 fn_800FB788(void) {
    igU8* p = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = __vt__13igNamedObject;
        *(igU32*)(p + 0x8) = 0;
        *(void**)p = lbl_80219D14;
        *(igU32*)(p + 0xC) = 0;
        *(igU32*)(p + 0x10) = 0;
        *(void**)p = lbl_802164A0;
    }
    igS32 result = *(igS32*)(p + *(igU32*)((igU8*)lbl_802329D0 + 0x390));
    if (p) {
        *(void**)p = lbl_802164A0;
        *(void**)p = lbl_80219D14;
        releaseRef(*(void**)(p + 0x10));
        releaseRef(*(void**)(p + 0xC));
        *(void**)p = __vt__13igNamedObject;
        releaseStr(*(void**)(p + 0x8));
        __dl__8igObjectFPv(p);
    }
    return result;
}
