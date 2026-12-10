// Engine unit .text 0x8005A2B4..0x8005A394: compares two objects of the same
// class field by field.
#include "ig/ig_meta_class.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igU8 fn_800557E8(void* field, void* self, void* other);

extern "C" igS32 fn_8005A2B4(igObject* self, igObject* other) {
    igMetaObject* otherMeta = other->getMeta();
    if (otherMeta != self->getMeta())
        return 0;
    igMetaObject* meta = self->getMeta();
    igMetaList* fields = meta->_fields;
    igS32 end = fields->_count;
    igS32 i = fn_80056B18(lbl_802337FC);
    for (; i < end; i++)
        if (!fn_800557E8(fields->_data[i], self, other))
            return 0;
    return 1;
}
