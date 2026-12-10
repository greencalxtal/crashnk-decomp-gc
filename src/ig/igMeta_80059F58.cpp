// Engine unit .text 0x80059F58..0x8005A028: notifies both objects, forwards
// the event to every field past the base class's fields, then to the object.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" void fn_800551A0(void* field, void* self, void* other);

extern "C" void fn_80059F58(igObject* self, igObject* other) {
    igMetaObject* meta = self->getMeta();
    ((igObjectVt0*)self)->v0x040();
    ((igObjectVt0*)other)->v0x040();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++)
        fn_800551A0(fields->_data[i], self, other);
    ((igObjectVt*)self)->v0x010(other);
}
