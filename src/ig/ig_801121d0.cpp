// Engine unit .text 0x801121D0..0x80112318: field setup of the class whose
// meta object is lbl_802408A8. Flags: cflags_engine (GC/2.7).

#include "ig/ig_field_setup.h"

struct CopiedField {
    igU8 _00[0x1C];
    void* _1C;
};

struct Names {
    char _00[0x14];
    char fields[0x10];
    char a[4];
    char b[4];
    char c[4];
    char name[1];
};

extern "C" {
extern igMetaObject* lbl_802408A8;
extern void* lbl_802408AC;
extern void* lbl_80239628;
extern char lbl_802186C0[];
void fn_8001F2FC(void* field, igS32 n);
}

extern "C" void fn_801121D0() {
    igMetaObject* meta = lbl_802408A8;
    Names* tbl = (Names*)lbl_802186C0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl->fields, 1);
    igMetaField* found = fn_80056688(meta, tbl->name);
    igS32 index = meta->_fields->indexOf(found);
    CopiedField* copy = (CopiedField*)fn_8005A4DC((igObject*)found, 1);
    fn_8001F2FC(copy, 1);
    copy->_1C = &lbl_802408AC;
    fn_800565F4(meta, index, (igMetaField*)copy);
    FieldDesc* f = fieldDesc(meta, n);
    f->_38 = lazyMeta(lbl_80239628);
    f->_26 = 0;
    fn_80056738(meta, tbl->a, tbl->b, tbl->c, n);
}
