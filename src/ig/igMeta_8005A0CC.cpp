// Engine unit .text 0x8005A0CC..0x8005A1C0: compares two objects of the same
// class field by field and lets the second one take the first one's data.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igU8 fn_80055810(void* field, void* self, void* other);

extern "C" void* fn_8005A0CC(igObject* self, igObject* other) {
    igMetaObject* otherMeta = other->getMeta();
    if (otherMeta != self->getMeta())
        return 0;
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++)
        if (!fn_80055810(fields->_data[i], self, other))
            return 0;
    return ((igObjectVt*)self)->v0x018(other);
}
