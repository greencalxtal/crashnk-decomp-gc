// Engine unit .text 0x80114728..0x80114894: field setup of the class whose
// meta object is lbl_802408E8. Flags: cflags_engine (GC/2.7).

#include "ig/ig_field_setup.h"

struct Names {
    char _00[0x18];
    char fields[0x30];
    char a[0xC];
    char b[0xC];
    char c[0xC];
};

extern "C" {
extern igMetaObject* lbl_802408E8;
extern void* lbl_80239D50;
extern void* lbl_80239AA8;
extern void* lbl_80232AF8;
extern char lbl_80218CB0[];
}

extern "C" void fn_80114728() {
    igMetaObject* meta = lbl_802408E8;
    Names* tbl = (Names*)lbl_80218CB0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl->fields, 3);
    FieldDesc* f = fieldDesc(meta, n);
    f->_38 = lazyMeta(lbl_80239D50);
    f = fieldDesc(meta, n + 1);
    f->_38 = lazyMeta(lbl_80239AA8);
    f->_34 = 1;
    f = fieldDesc(meta, n + 2);
    f->_38 = lazyMeta(lbl_80232AF8);
    f->_34 = 1;
    fn_80056738(meta, tbl->a, tbl->b, tbl->c, n);
}
