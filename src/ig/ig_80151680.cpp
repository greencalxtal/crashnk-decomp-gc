// Engine unit .text 0x80151680..0x801517F8 (fn_80151680): field registration of the meta object at lbl_80242890,
// with the lazily created defaults lbl_80242738 (two fields) and lbl_80242758 (one field, flag set), and the
// descriptor table at lbl_80221418.
#include "ig/ig_types.h"

extern "C" void* lbl_80242890;
extern "C" void* lbl_80242738;
extern "C" void* lbl_80242758;
extern "C" igU8* lbl_802329D0;
extern "C" char lbl_80221418[];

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

extern "C" void fn_80151680() {
    void* meta = lbl_80242890;
    char* tbl = lbl_80221418;
    igS32 index = fn_80056B18(meta);
    igU8* f;

    fn_800566BC(meta, tbl + 0x28, 5);
    f = (igU8*)fn_80056674(meta, index);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242738);
    f = (igU8*)fn_80056674(meta, index + 1);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242738);
    f = (igU8*)fn_80056674(meta, index + 2);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242758);
    f[0x34] = 1;
    f = (igU8*)fn_80056674(meta, index + 4);
    fn_80045A94(f, 8);
    fn_80056738(meta, tbl + 0x7C, tbl + 0x90, tbl + 0xA4, index);
}
