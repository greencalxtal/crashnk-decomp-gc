// Engine unit .text 0x80151D58..0x80151E38 (fn_80151D58): field registration of the meta object at lbl_802428B0,
// with the lazily created default lbl_80242890 (unflagged), descriptor table at lbl_80221608.
#include "ig/ig_types.h"

extern "C" void* lbl_802428B0;
extern "C" void* lbl_80242890;
extern "C" igU8* lbl_802329D0;
extern "C" char lbl_80221608[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

static void* ensureGlobal(void*& slot) {
    if (!slot)
        slot = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    return slot;
}

extern "C" void fn_80151D58() {
    void* meta = lbl_802428B0;
    char* tbl = lbl_80221608;
    igS32 index = fn_80056B18(meta);
    igU8* f;

    fn_800566BC(meta, tbl + 0x24, 2);
    f = (igU8*)fn_80056674(meta, index);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242890);
    f[0x3C] = 0;
    fn_80045A94(fn_80056674(meta, index + 1), 1);
    fn_80056738(meta, tbl + 0x4C, tbl + 0x54, tbl + 0x5C, index);
}
