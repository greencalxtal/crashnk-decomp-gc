// Engine unit .text 0x8015207C..0x80152148 (fn_8015207C): field registration of the meta object at lbl_802428C0,
// with the lazily created default lbl_80242858 (unflagged), descriptor table at lbl_802216C8.
#include "ig/ig_types.h"

extern "C" void* lbl_802428C0;
extern "C" void* lbl_80242858;
extern "C" igU8* lbl_802329D0;
extern "C" char lbl_802216C8[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

static void* ensureGlobal(void*& slot) {
    if (!slot)
        slot = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    return slot;
}

extern "C" void fn_8015207C() {
    void* meta = lbl_802428C0;
    char* tbl = lbl_802216C8;
    igS32 index = fn_80056B18(meta);
    igU8* f;

    fn_800566BC(meta, tbl + 0x10, 1);
    f = (igU8*)fn_80056674(meta, index);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242858);
    f[0x3C] = 0;
    fn_80056738(meta, tbl + 0x1C, tbl + 0x20, tbl + 0x24, index);
}
