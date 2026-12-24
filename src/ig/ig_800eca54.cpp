// Engine unit .text 0x800ECA54..0x800ECBF0 (fn_800ECA54): meta field initialiser of igAnimationBinding (5 fields).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E208;
extern char lbl_80213628[];
extern void* lbl_8023E6E8;
extern void* lbl_80233394;
extern void* lbl_80232AF8;
extern void* lbl_8023ECA0;
void* fn_800575B0(void* p);
void fn_80045CE0();
}

extern "C" void fn_800ECA54(void) {
    igMetaObject* meta = lbl_8023E208;
    char* const data = lbl_80213628;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x24, 5);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_8023E6E8 == 0)
        lbl_8023E6E8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E6E8;
    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_80233394 == 0)
        fn_80045CE0();
    *(void**)(field + 0x3C) = lbl_80233394;
    field[0x35] = 1;
    field[0x40] = 1;
    field[0x41] = 1;
    field = (char*)fn_80056674(meta, first + 3);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80232AF8;
    field = (char*)fn_80056674(meta, first + 4);
    if (lbl_8023ECA0 == 0)
        lbl_8023ECA0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023ECA0;
    fn_80056738(meta, data + 0x84, data + 0x98, data + 0xAC, first);
}
