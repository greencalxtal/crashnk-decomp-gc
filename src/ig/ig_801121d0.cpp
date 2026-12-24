// Engine unit .text 0x801121D0..0x80112318: field setup of the class whose
// meta object is lbl_802408A8. Flags: cflags_engine (GC/2.7).

#include "ig/ig_field_setup.h"

struct FieldList {
    igU8 _00[8];
    void** data; // 0x08
    igS32 count; // 0x0C
};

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
extern void* lbl_802408A8;
extern void* lbl_802408AC;
extern void* lbl_80239628;
extern char lbl_802186C0[];
void* fn_80056688(void* meta, const char* name);
CopiedField* fn_8005A4DC(void* obj, igS32 flag);
void fn_8001F2FC(void* field, igS32 n);
void fn_800565F4(void* meta, igS32 index, void* field);
}

static inline igS32 indexOf(FieldList* list, void* item) {
    for (igS32 i = 0; i < list->count; i++)
        if (list->data[i] == item)
            return i;
    return -1;
}

extern "C" void fn_801121D0() {
    void* meta = lbl_802408A8;
    Names* tbl = (Names*)lbl_802186C0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl->fields, 1);
    void* found = fn_80056688(meta, tbl->name);
    igS32 index = indexOf((FieldList*)((igMetaObject*)meta)->_28, found);
    CopiedField* copy = fn_8005A4DC(found, 1);
    fn_8001F2FC(copy, 1);
    copy->_1C = &lbl_802408AC;
    fn_800565F4(meta, index, copy);
    FieldDesc* f = fn_80056674(meta, n);
    f->_38 = lazyMeta(lbl_80239628);
    f->_26 = 0;
    fn_80056738(meta, tbl->a, tbl->b, tbl->c, n);
}
