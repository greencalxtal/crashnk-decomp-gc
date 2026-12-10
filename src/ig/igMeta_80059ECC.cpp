// Engine unit .text 0x80059ECC..0x80059F58: forwards an event to every field
// of an object's meta object past the base class's fields.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" void fn_800551C8(void* field, void* self, void* arg);

extern "C" void fn_80059ECC(igObject* self, void* arg) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++)
        fn_800551C8(fields->_data[i], self, arg);
}
