// Engine unit .text 0x8005AA98..0x8005ADAC: fetches (or creates) the list entry
// for a meta id and returns the element whose id/source match, else self
// (fn_8005AA98).
#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

extern "C" {
void fn_8005BAB8(void* list, igS32 newCount);
igU8 fn_8005A5AC(void* field, void* value);
void fn_8005B9F8(void* self, igObject* value);
igObject* fn_8005C2D4(void* owner);
extern void* lbl_80233838;
}

struct FieldEntry : igObject {
    igS32 _08;   // id
    igS32 _0C;
    igU8  _10[0x1C - 0x10];
    igU32 _1C;   // source
};

struct FieldList : igContainer {
    FieldEntry** _data; // +0x10
};

struct FieldOwner {
    igU8        _00[0x50];
    FieldList*  _50;
    igU8        _54[0x100 - 0x54];
    void*       _100;
};

struct FieldContext : igObject {
    igU32 _08;
    igS32 _0C;
    igU8  _10[0x1C - 0x10];
    igU32 _1C;
};

extern "C" igObject* fn_8005AA98(FieldContext* self, FieldOwner* owner) {
    FieldList* list = owner->_50;
    if (list)
        list->addRef();
    if (!list)
        return self;
    igS32 index = *(igS32*)((char*)self->getMeta() + 0xC);
    if (list->_08 <= index) {
        fn_8005BAB8(list, index + 1);
        if (list->_data[index])
            list->_data[index]->release();
        if (list->_08 && index >= 0 && index < list->_08)
            list->_data[index] = 0;
    }
    FieldEntry* value = list->_data[index];
    if (!(value && fn_8005A5AC(value, lbl_80233838)))
        value = 0;
    if (value)
        value->addRef();
    if (!value) {
        FieldEntry* created = (FieldEntry*)fn_8005C2D4(owner->_100);
        value = created;
        if (value)
            value->addRef();
        if (list->_data[index])
            list->_data[index]->release();
        if (list->_08 && index >= 0 && index < list->_08)
            list->_data[index] = created;
    }
    self->_0C = -1;
    for (igS32 i = 0; i < value->_08; i++) {
        FieldEntry* entry = ((FieldList*)value)->_data[i];
        if (entry->_1C == self->_1C && entry->_08 == self->_08) {
            FieldEntry* found = ((FieldList*)value)->_data[i];
            if (value)
                value->release();
            if (list)
                list->release();
            return found;
        }
    }
    fn_8005B9F8(value, self);
    if (value)
        value->release();
    if (list)
        list->release();
    return self;
}
