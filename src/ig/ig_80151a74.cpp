// Engine unit .text 0x80151A74..0x80151B00 (fn_80151A74): field registration of the meta object at lbl_802428A8,
// descriptor table at lbl_802215C0.
#include "ig/ig_types.h"

extern "C" void* lbl_802428A8;
extern "C" char lbl_802215C0[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

extern "C" void fn_80151A74() {
    void* meta = lbl_802428A8;
    char* tbl = lbl_802215C0;
    igS32 index = fn_80056B18(meta);

    fn_800566BC(meta, tbl + 0x20, 1);
    fn_80045A94(fn_80056674(meta, index), -1);
    fn_80056738(meta, tbl + 0x38, tbl + 0x3C, tbl + 0x40, index);
}
