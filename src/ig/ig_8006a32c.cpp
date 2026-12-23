// Engine unit .text 0x8006A32C..0x8006A4A8: wires two
// meta fields of the global meta object (lbl_80233A50 + 0x8C) into new field
// objects, then fetches the field slot for the index found by the first
// lookup and hands the name slots of lbl_801FC618 to fn_80056738.
// Each lookup scans the meta object's field list for the returned field and
// yields its index, or -1 when it is absent.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern igU8 lbl_80233A50[]; // global engine block
extern char lbl_801FC618[]; // name table
void fn_8002153C(void* p, igS32 arg);
void fn_8001F2FC(void* field, igS32 value);
}

static igS32 fieldIndex(igMetaObject* meta, void* field) {
    igMetaList* list = meta->_fields;
    for (igS32 i = 0; i < list->_count; i++) {
        if (list->_data[i] == field)
            return i;
    }
    return -1;
}

extern "C" void fn_8006A32C(void) {
    igMetaObject* meta = *(igMetaObject**)(lbl_80233A50 + 0x8C);
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801FC618 + 0x1C, 1);

    void* f = fn_80056688(meta, lbl_801FC618 + 0x38);
    igS32 idx = fieldIndex(meta, f);
    void* obj = fn_8005A4DC((igObject*)f, 1);
    fn_8002153C(obj, 2);
    *(void**)((igU8*)obj + 0x1C) = lbl_80233A50 + 0x94;
    fn_800565F4(meta, idx, (igMetaField*)obj);

    f = fn_80056688(meta, lbl_801FC618 + 0x4C);
    idx = fieldIndex(meta, f);
    obj = fn_8005A4DC((igObject*)f, 1);
    fn_8001F2FC(obj, 1);
    *(void**)((igU8*)obj + 0x1C) = lbl_80233A50 + 0x98;
    fn_800565F4(meta, idx, (igMetaField*)obj);

    fn_8001F2FC(fn_80056674(meta, n), 1);
    fn_80056738(meta, lbl_801FC618 + 0x2C, lbl_801FC618 + 0x30,
                lbl_801FC618 + 0x34, n);
}
