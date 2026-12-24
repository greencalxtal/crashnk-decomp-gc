// Engine unit .text 0x8016760C..0x80167684: class field registration of two
// fields.
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_802428F8;
extern char lbl_802246D8[];
igS32 fn_80056B18(igMetaObject*);
void fn_800566BC(igMetaObject*, const void*, igS32);
void fn_80056738(igMetaObject*, const void*, const void*, const void*, igS32);
}

extern "C" void fn_8016760C() {
    igMetaObject* meta = lbl_802428F8;
    char* desc = lbl_802246D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x1C, 2);
    fn_80056738(meta, desc + 0x34, desc + 0x3C, desc + 0x44, n);
}
