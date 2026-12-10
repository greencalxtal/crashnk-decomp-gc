// Engine unit .text 0x8005A028..0x8005A0CC: forwards an event to every field
// of an object's meta object past the base class's fields, then to the object.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" void fn_80055178(void* field, void* self, void* arg);

extern "C" void fn_8005A028(igObject* self, void* arg) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++)
        fn_80055178(fields->_data[i], self, arg);
    ((igObjectVt*)self)->v0x014(arg);
}
