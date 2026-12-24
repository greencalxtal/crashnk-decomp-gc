// ig unit .text 0x800EAEDC..0x800EB0E8: fn_800EAEDC, which fills five consecutive
// entries of the global meta table with their lazily created sub-objects and
// registers the name group. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void* fn_80056674(void* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, igS32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_802329D0;
extern void* lbl_8023E1A8;
extern void* lbl_8023E1C8;
extern void* lbl_8023E200;
extern void* lbl_8023E6B0;
extern void* lbl_8023E698;
extern void* lbl_8023EBE0;
extern char lbl_80213080[];
}

// Return *slot, creating it from the global's +0x34 member on first use.
static void* lazy(void** slot) {
    if (*slot == 0) {
        *slot = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    }
    return *slot;
}

extern "C" void fn_800EAEDC(void) {
    void* meta = lbl_8023E1A8;
    char* t = lbl_80213080;
    // Retail passes the high half of lbl_80213080 (lis only) as the name here.
    igS32 idx = fn_80056B18(meta, (const char*)((igU32)t & 0xFFFF0000u));
    fn_800566BC(meta, t + 0x24, 5);

    void* o = fn_80056674(meta, idx);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E1C8);

    o = fn_80056674(meta, idx + 1);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E200);
    *(igU8*)((igU8*)o + 0x34) = 1;

    o = fn_80056674(meta, idx + 2);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E6B0);

    o = fn_80056674(meta, idx + 3);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E698);
    *(igU8*)((igU8*)o + 0x34) = 1;

    o = fn_80056674(meta, idx + 4);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023EBE0);
    *(igU8*)((igU8*)o + 0x34) = 1;

    fn_80056738(meta, t + 0x80, t + 0x94, t + 0xA8, idx);
}
