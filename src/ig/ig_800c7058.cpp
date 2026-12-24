// Engine unit .text 0x800C7058..0x800C719C (fn_800C7058): registers a
// field on the class meta object lbl_8023AA08. It looks up the `_data` field
// (fn_80056688), finds its index in the class field list (meta+0x28), makes
// it editable (fn_8005A4DC) and points it at a new object built by
// fn_80031EB0 (its +0x34 holds fn_800C8098), then stores the reference-counted
// slots +0x3C and +0x48 and the setter address +0x1C before putting it back at
// that index (fn_800565F4). Reference counts follow igObject::addRef/release.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

struct FieldRec {
    igU8 _00[0x1C];
    void* _1C;
    igU8 _20[0x38 - 0x20];
    void* _38;
    igObject* _3C;
    igU8 _40[0x48 - 0x40];
    igObject* _48;
};

struct FnSlotObj {
    igU8 _00[0x34];
    void* _34;
};

extern "C" {
extern igMetaObject* lbl_8023AA08;
extern char lbl_8023AA0C[];
extern char lbl_8020D598[];
void* fn_80031EB0(void* pool);
void fn_800C8098(void);
void fn_800565F4(igMetaObject* meta, igS32 index, igMetaField* field);
}

extern "C" void fn_800C7058(void) {
    igMetaObject* meta = lbl_8023AA08;
    void* field = fn_80056688(meta, lbl_8020D598);
    igS32 index = ((igFieldArray*)meta->_fields)->indexOf(field);
    FieldRec* rec = (FieldRec*)fn_8005A4DC(field, 1);
    igObject* obj = (igObject*)fn_80031EB0(fn_8004E1C0());
    ((FnSlotObj*)obj)->_34 = (void*)&fn_800C8098;
    fn_80054E54(obj);

    rec->_3C = obj;
    if (obj)
        obj->addRef();
    if (rec->_48)
        rec->_48->release();
    rec->_48 = obj;
    rec->_38 = 0;
    rec->_1C = lbl_8023AA0C;
    fn_800565F4(meta, index, (igMetaField*)rec);
    if (obj)
        obj->release();
}
