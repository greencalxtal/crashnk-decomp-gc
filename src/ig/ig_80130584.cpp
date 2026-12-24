// ig unit .text 0x80130584-0x8013074C: creates a 0xA0-byte igNamedObject-chain object,
// reads the word at lbl_802329D0+0x390 from it and destroys it again (same shape as
// fn_800FB788 and fn_8012D928).
#include "ig/ig_twins.h"

extern "C" {
extern char lbl_80218990[];
extern char lbl_80219D14[];
extern char lbl_8021D248[];
extern char __vt__13igNamedObject[];
void fn_800A66FC(void* m);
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

extern "C" igU32 fn_80130584() {
    igU8* p = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0xA0, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = __vt__13igNamedObject;
        *(igU32*)(p + 0x08) = 0;
        *(void**)p = lbl_80219D14;
        *(igU32*)(p + 0x0C) = 0;
        *(igU32*)(p + 0x10) = 0;
        *(void**)p = lbl_80218990;
        *(igU32*)(p + 0x1C) = 0;
        *(void**)p = lbl_8021D248;
        fn_800A66FC(p + 0x20);
        fn_800A66FC(p + 0x60);
    }
    // retail reads the word even when the allocation failed (p is 0 then)
    igU32 result = *(igU32*)(p + lbl_802329D0->_390);
    if (p) {
        releaseRef(*(void**)(p + 0x1C));
        releaseRef(*(void**)(p + 0x10));
        releaseRef(*(void**)(p + 0x0C));
        releaseStr(*(void**)(p + 0x08));
        __dl__8igObjectFPv(p);
    }
    return result;
}
