// Engine unit .text 0x80055CDC..0x80055FB0: registers the field set of one
// meta class, then the lazy singleton and the reference accessor of the same
// TU (fn_80055CDC, fn_80055E9C, fn_80055EF8).
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802335F8;
extern char lbl_801F9EF8[];
extern void* lbl_80233650;
extern void* lbl_80233648;
extern char lbl_801FA150[];

void fn_80066930(igMetaField* field, igS32 value);
void fn_8002153C(igMetaField* field, igS32 value);
void fn_8001F2FC(igMetaField* field, igS32 value);
void* fn_80054328(void* a, void* b, void* c, igS32 count);
void* fn_800561AC(void* owner);
}

struct MetaField {
    igU8  _00[0x26];
    igU8  _26;
    igU8  _27;
    igU8  _28;
    igU8  _29[0x35 - 0x29];
    igU8  _35;
    igU8  _36[0x38 - 0x36];
    igU32 _38;
    igU8  _3C;
    igU8  _3D[0x40 - 0x3D];
    igU8  _40;
    igU8  _41;
};

extern "C" void fn_80055CDC(void) {
    igMetaObject* object = lbl_802335F8;
    igS32 count = fn_80056B18(object);
    fn_800566BC(object, lbl_801F9EF8 + 0xC, 0x12);
    fn_80066930(fn_80056674(object, count + 2), -1);
    fn_80066930(fn_80056674(object, count + 3), -1);
    MetaField* field = (MetaField*)fn_80056674(object, count + 5);
    field->_38 = *(igU32*)lbl_80233650;
    field->_3C = 0;
    field->_28 = 1;
    field->_27 = 1;
    field = (MetaField*)fn_80056674(object, count + 6);
    field->_26 = 0;
    field->_28 = 1;
    field = (MetaField*)fn_80056674(object, count + 7);
    field->_35 = 1;
    field->_40 = 1;
    field->_41 = 1;
    field->_26 = 0;
    fn_8002153C(fn_80056674(object, count + 8), 0);
    fn_8001F2FC(fn_80056674(object, count + 0xA), 1);
    fn_8002153C(fn_80056674(object, count + 0xB), 1);
    fn_8002153C(fn_80056674(object, count + 0xC), 0);
    fn_8002153C(fn_80056674(object, count + 0xD), 0);
    fn_8002153C(fn_80056674(object, count + 0xE), 0);
    fn_8002153C(fn_80056674(object, count + 0xF), 1);
    fn_8002153C(fn_80056674(object, count + 0x10), 2);
    ((MetaField*)fn_80056674(object, count + 0x11))->_26 = 0;
    fn_80056738(object, lbl_801F9EF8 + 0x180, lbl_801F9EF8 + 0x1C8, lbl_801F9EF8 + 0x210, count);
}

extern "C" void* fn_80055E9C(void) {
    if (lbl_80233648 == 0) {
        char* base = lbl_801FA150;
        lbl_80233648 = fn_80054328(base + 0x6C, base + 0x4C, base + 0x5C, 4);
    }
    return lbl_80233648;
}

extern "C" void fn_80055EF8(igObject** out, void* owner) {
    igObject* object = (igObject*)fn_800561AC(owner);
    if (object)
        object->addRef();
    if (object)
        object->release();
    *out = object;
    if (*out)
        (*out)->addRef();
    if (object)
        object->release();
}
