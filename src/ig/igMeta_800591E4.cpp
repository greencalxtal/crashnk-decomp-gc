// Engine unit .text 0x800591E4..0x800592AC: notifies an object's fields past
// the base class's fields when the meta object is ready or the context says
// the object is being (re)initialised.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

extern "C" void fn_800591E4(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igContext* ctx = lbl_802329D0;
    if ((meta && (meta->_flags & 4)) || *(igU8*)((char*)ctx + 0x14) == 0 ||
        *(igU8*)ctx != 0) {
        igMetaList* fields = meta->_fields;
        igS32 end = fields->_count;
        igS32 i = lbl_802337FC->_fields->_count;
        for (; i < end; i++)
            ((igObjectVt*)fields->_data[i])->v0x078(self);
    }
}
