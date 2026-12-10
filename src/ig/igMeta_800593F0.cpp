// Engine unit .text 0x800593F0..0x800594B8: forwards an event to every field
// of an object's meta object past the base class's fields, skipping fields
// that handle it themselves, then resets the object.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igU32 lbl_80233940;
extern "C" igU8 fn_8005A5AC(void* field, igU32 flags);
extern "C" void fn_80054D68(void* field, void* self);

extern "C" void fn_800593F0(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = lbl_802337FC->_fields->_count;
    for (; i < end; i++) {
        void* field = fields->_data[i];
        if (fn_8005A5AC(field, lbl_80233940) && *(igU8*)((char*)field + 0x34))
            continue;
        fn_80054D68(field, self);
    }
    ((igObjectVt*)self)->v0x030((void*)1);
}
