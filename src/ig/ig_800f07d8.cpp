// Engine unit .text 0x800F07D8..0x800F0A7C (fn_800F07D8): meta field initialiser of the 0x40-byte class at lbl_8023E668 (10 fields).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E668;
extern char lbl_80213CF0[];
extern void* lbl_8023E658;
extern void* lbl_80232AF8;
extern void* lbl_8023EBB0;
extern void* lbl_80239BEC;
extern void* lbl_80239A84;
void* fn_800575B0(void* p);
void fn_800AF074();
void fn_800A978C();
void fn_80056B24(void (*callback)());
void fn_800F0A9C();
}

extern "C" void fn_800F07D8(void) {
    igMetaObject* meta = lbl_8023E668;
    char* const data = lbl_80213CF0;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x24, 10);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_8023E658 == 0)
        lbl_8023E658 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E658;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80232AF8;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_8023EBB0 == 0)
        lbl_8023EBB0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023EBB0;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 3);
    if (lbl_80239BEC == 0)
        fn_800AF074();
    *(void**)(field + 0x3C) = lbl_80239BEC;
    field[0x35] = 1;
    field[0x40] = 1;
    field[0x41] = 1;
    field = (char*)fn_80056674(meta, first + 4);
    if (lbl_80239A84 == 0)
        fn_800A978C();
    *(void**)(field + 0x3C) = lbl_80239A84;
    field[0x35] = 1;
    field[0x40] = 1;
    field[0x41] = 1;
    field = (char*)fn_80056674(meta, first + 7);
    field[0x26] = 0;
    field = (char*)fn_80056674(meta, first + 8);
    if (lbl_80239A84 == 0)
        fn_800A978C();
    *(void**)(field + 0x3C) = lbl_80239A84;
    field[0x35] = 1;
    field[0x40] = 1;
    field[0x41] = 1;
    field = (char*)fn_80056674(meta, first + 9);
    if (lbl_80239A84 == 0)
        fn_800A978C();
    *(void**)(field + 0x3C) = lbl_80239A84;
    field[0x35] = 1;
    field[0x40] = 1;
    field[0x41] = 1;
    fn_80056738(meta, data + 0x110, data + 0x138, data + 0x160, first);
    fn_80056B24(fn_800F0A9C);
}
