// Engine unit .text 0x8005955C..0x800595EC: lets every field of an object's
// meta object (past the base class's fields) handle an event.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

extern "C" void fn_8005955C(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igMetaList* base = lbl_802337FC->_fields;
    igS32 end = fields->_count;
    for (igS32 i = base->_count; i < end; i++)
        ((igObjectVt*)fields->_data[i])->v0x07C(self);
}
