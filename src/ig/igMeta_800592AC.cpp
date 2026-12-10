// Engine unit .text 0x800592AC..0x80059354: notifies an object's fields past
// the base class's fields, then signals the object.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

extern "C" void fn_800592AC(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = lbl_802337FC->_fields->_count;
    for (; i < end; i++)
        ((igObjectVt*)fields->_data[i])->v0x070(self);
    ((igObjectVt*)self)->v0x008((void*)1);
}
