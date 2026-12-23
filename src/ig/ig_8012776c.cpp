// Engine unit .text 0x8012776C..0x80127974 (2 functions): fn_8012776C (fills
// four default-value objects of the meta object in lbl_80241BE8 with the
// shared values cached in lbl_80241B98/BD8/ECA0/2520), fn_80127934 (forwards
// the list and value to fn_8005B9F8 and returns success through the hidden
// result pointer). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void* lbl_80241BE8;
extern "C" void* lbl_80241B98;
extern "C" void* lbl_80241BD8;
extern "C" void* lbl_8023ECA0;
extern "C" void* lbl_80242520;
extern "C" char lbl_8021B6B0[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* object, void* a, void* b, void* c, void* value);
extern "C" void fn_8005B9F8(void* list, void* value);

/* Fills the cache slot from the engine globals on first use, then returns it. */
static void* cached(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

extern "C" void fn_8012776C() {
    void* meta = lbl_80241BE8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021B6B0 + 0x24, 4);

    char* o = (char*)fn_80056674(meta, n);
    *(void**)(o + 0x38) = cached(&lbl_80241B98);
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(meta, n + 1);
    *(void**)(o + 0x38) = cached(&lbl_80241BD8);
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(meta, n + 2);
    *(void**)(o + 0x38) = cached(&lbl_8023ECA0);
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(meta, n + 3);
    *(void**)(o + 0x38) = cached(&lbl_80242520);
    *(igU8*)(o + 0x26) = 0;

    fn_80056738(meta, lbl_8021B6B0 + 0x6C, lbl_8021B6B0 + 0x7C,
                lbl_8021B6B0 + 0x8C, (void*)(igU32)n);
}

extern "C" void fn_80127934(igResult* out, char* a, void* b) {
    fn_8005B9F8(*(void**)(a + 0x20), b);
    *out = lbl_802339D8;
}
