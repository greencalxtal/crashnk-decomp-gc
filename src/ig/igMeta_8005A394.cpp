// Engine unit .text 0x8005A394..0x8005A488: lets a callback walk an object's
// fields and gives each unhandled field a chance to react through its vtable.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

extern "C" void fn_8005A394(igObject* self, void* cb, void* arg) {
    if (((igS32 (*)(void*, igS32))cb)(self, 0) == 1)
        return;
    ((igObjectVt0*)self)->v0x040();
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++) {
        void* field = fields->_data[i];
        if (((igS32 (*)(void*, void*, void*))cb)(self, field, arg) == 1)
            continue;
        ((igObjectVt3*)field)->v0x09C(self, cb, arg);
    }
}
