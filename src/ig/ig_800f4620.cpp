// Engine unit .text 0x800F4620..0x800F4854 (fn_800F4620): meta field initialiser: cached slots, three
// named enum fields with their getters, and field defaults.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023EB30;
extern char lbl_80214C98[];
extern void* lbl_8023E758;
void* fn_800575B0(void* p);
extern const float lbl_801E79E8;
void fn_80031D30(void* field, const char* name);
void fn_8001F2FC(void* field, igS32 n);
void fn_8003A1D4(void* field, float value);
igU32 fn_800F4864();
igU32 fn_800F48C0();
igU32 fn_800F491C();
}

extern "C" void fn_800F4620(void) {
    igMetaObject* meta = lbl_8023EB30;
    char* const data = lbl_80214C98;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x1C, 25);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_8023E758 == 0)
        lbl_8023E758 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E758;
    field[0x24] = 2;
    field = (char*)fn_80056674(meta, first + 1);
    fn_80031D30(field, data + 0x368);
    *(void**)(field + 0x34) = (void*)fn_800F4864;
    field = (char*)fn_80056674(meta, first + 2);
    fn_80031D30(field, data + 0x36C);
    *(void**)(field + 0x34) = (void*)fn_800F48C0;
    field = (char*)fn_80056674(meta, first + 3);
    fn_80031D30(field, data + 0x370);
    *(void**)(field + 0x34) = (void*)fn_800F491C;
    field = (char*)fn_80056674(meta, first + 4);
    if (lbl_8023EB30 == 0)
        lbl_8023EB30 = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023EB30;
    field[0x24] = 2;
    field = (char*)fn_80056674(meta, first + 5);
    fn_8001F2FC(field, 1);
    field = (char*)fn_80056674(meta, first + 9);
    fn_8003A1D4(field, lbl_801E79E8);
    field = (char*)fn_80056674(meta, first + 0x10);
    field[0x26] = 0;
    field = (char*)fn_80056674(meta, first + 0x11);
    field[0x26] = 0;
    field = (char*)fn_80056674(meta, first + 0x12);
    if (lbl_8023EB30 == 0)
        lbl_8023EB30 = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023EB30;
    field[0x24] = 2;
    fn_80056738(meta, data + 0x23C, data + 0x2A0, data + 0x304, first);
}
