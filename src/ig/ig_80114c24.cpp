// Engine unit .text 0x80114C24..0x80114E78: field setup of the class whose
// meta object is lbl_802408F8. Flags: cflags_engine (GC/2.7).

#include "ig/ig_field_setup.h"

struct Names {
    char _00[0x30];
    char fields[0x64];
    char a[0x1C];
    char b[0x1C];
    char c[0x1C];
};

extern "C" {
extern igMetaObject* lbl_802408F8;
extern void* lbl_80242568;
extern void* lbl_80240A78;
extern void* lbl_802408E8;
extern void* lbl_80239D48;
extern void* lbl_80239A98;
extern char lbl_80218D70[];
void fn_80045A94(void* field, igS32 value);
void fn_80056B24(void* callback);
void fn_80114EA4();
}

extern "C" void fn_80114C24() {
    igMetaObject* meta = lbl_802408F8;
    Names* tbl = (Names*)lbl_80218D70;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl->fields, 7);
    FieldDesc* f = fieldDesc(meta, n);
    f->_38 = lazyMeta(lbl_80242568);
    f->_34 = 1;
    f = fieldDesc(meta, n + 1);
    f->_38 = lazyMeta(lbl_80240A78);
    f->_34 = 1;
    f = fieldDesc(meta, n + 2);
    f->_38 = lazyMeta(lbl_802408E8);
    f->_34 = 1;
    fn_80045A94(fieldDesc(meta, n + 3), 5);
    fieldDesc(meta, n + 4)->_26 = 0;
    f = fieldDesc(meta, n + 5);
    f->_38 = lazyMeta(lbl_80239D48);
    f->_26 = 0;
    f = fieldDesc(meta, n + 6);
    f->_38 = lazyMeta(lbl_80239A98);
    f->_34 = 1;
    f->_26 = 0;
    fn_80056738(meta, tbl->a, tbl->b, tbl->c, n);
    fn_80056B24((void*)fn_80114EA4);
}
