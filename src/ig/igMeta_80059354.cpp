// Engine unit .text 0x80059354..0x800593F0: forwards an event to every field
// of an object's meta object past the base class's fields, then resets the
// object.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" void fn_80054D68(void* field, void* self);

extern "C" void fn_80059354(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = lbl_802337FC->_fields->_count;
    for (; i < end; i++)
        fn_80054D68(fields->_data[i], self);
    ((igObjectVt*)self)->v0x030((void*)1);
}
