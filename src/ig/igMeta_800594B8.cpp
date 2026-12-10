// Engine unit .text 0x800594B8..0x8005955C: notifies an object's fields past
// the base class's fields after a vtable event on the object itself.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

extern "C" void fn_800594B8(igObject* self) {
    ((igObjectVt0*)self)->v0x00C();
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = lbl_802337FC->_fields->_count;
    for (; i < end; i++)
        ((igObjectVt*)fields->_data[i])->v0x074(self);
}
