// ig unit .text 0x800D5024-0x800D52CC (fn_800D5024, 1 function): registers the
// 0x13 fields of the meta class in lbl_8023AC10. Fields that hold an engine
// resource take it from a lazily filled global (ensureSlot), fields with a
// flag byte at +0x26 clear it.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_8023AC10;
extern "C" char lbl_802106D0[];
extern "C" void* lbl_8023ABE0;
extern "C" void* lbl_8023ADA8;
extern "C" void* lbl_8023B010;
extern "C" void* lbl_8023AC60;
extern "C" void* lbl_8023ACC8;
extern "C" void* lbl_80232FE4;
extern "C" igF32 lbl_801E73F0;
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_8003A1D4(void* field, igF32 value);
extern "C" void fn_8003A334();

/* Fills a global resource slot on first use from the engine globals. */
static inline void* ensureSlot(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    return *slot;
}

extern "C" void fn_800D5024() {
    igMetaObject* m = lbl_8023AC10;
    igS32 n = fn_80056B18(m);
    char* d = lbl_802106D0;
    fn_800566BC(m, d + 0x28, 0x13);

    void* f = fn_80056674(m, n);
    *(void**)((char*)f + 0x38) = ensureSlot(&lbl_8023ABE0);

    fn_8003A1D4(fn_80056674(m, n + 4), lbl_801E73F0);
    *(char*)((char*)fn_80056674(m, n + 5) + 0x26) = 0;

    void* h = fn_80056674(m, n + 7);
    if (lbl_80232FE4 == 0)
        fn_8003A334();
    *(void**)((char*)h + 0x3C) = lbl_80232FE4;

    void* i = fn_80056674(m, n + 8);
    *(void**)((char*)i + 0x38) = ensureSlot(&lbl_8023ADA8);
    *(char*)((char*)i + 0x26) = 0;

    void* j = fn_80056674(m, n + 9);
    *(void**)((char*)j + 0x38) = ensureSlot(&lbl_8023B010);
    *(char*)((char*)j + 0x26) = 0;

    void* k = fn_80056674(m, n + 0xA);
    *(void**)((char*)k + 0x38) = ensureSlot(&lbl_8023AC60);
    *(char*)((char*)k + 0x26) = 0;

    void* l = fn_80056674(m, n + 0xF);
    *(void**)((char*)l + 0x38) = ensureSlot(&lbl_8023ACC8);

    *(char*)((char*)fn_80056674(m, n + 0x10) + 0x26) = 0;
    *(char*)((char*)fn_80056674(m, n + 0x11) + 0x26) = 0;
    *(char*)((char*)fn_80056674(m, n + 0x12) + 0x26) = 0;

    fn_80056738(m, d + 0x1BC, d + 0x208, d + 0x254, n);
}
