// Engine unit .text 0x801140A0..0x8011416C: field setup of the class whose
// meta object is lbl_802408E0 (igHashedUserInfo). Flags: cflags_engine.

#include "ig/ig_field_setup.h"

struct Names {
    char _00[0x1C];
    char fields[0x14];
    char a[4];
    char b[4];
    char c[4];
};

extern "C" {
extern igMetaObject* lbl_802408E0;
extern void* lbl_80241390;
extern char lbl_80218B30[];
}

extern "C" void fn_801140A0() {
    igMetaObject* meta = lbl_802408E0;
    Names* tbl = (Names*)lbl_80218B30;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl->fields, 1);
    FieldDesc* f = fieldDesc(meta, n);
    f->_38 = lazyMeta(lbl_80241390);
    f->_26 = 0;
    fn_80056738(meta, tbl->a, tbl->b, tbl->c, n);
}
