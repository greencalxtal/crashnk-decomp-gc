// Engine unit .text 0x800595EC..0x800596C4: computes the instance size of a
// class from its meta object: 8-byte object header plus every field's size.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;

// The meta object's own class pointer is opaque: only the byte at 0x19 and the
// hook at 0x40 are read here.
struct MetaExtra {
    igU8 _00[0x19];
    igU8 _19;
    igU8 _1A[0x40 - 0x1A];
    void* (*_40)(void*);
};

extern "C" igS32 fn_800595EC(igObject* self) {
    igMetaObject* meta = self->getMeta();
    igMetaObject* obj = meta;
    if (((MetaExtra*)obj)->_40)
        obj = (igMetaObject*)((MetaExtra*)obj)->_40(obj);
    if (((MetaExtra*)obj)->_19 == 0)
        return 0;
    igMetaObject* cls = obj;
    igS32 total = 8;
    igS32 start = fn_80056B18(lbl_802337FC);
    igS32 end = fn_80056B18(cls);
    for (igS32 i = start; i < end; i++) {
        void* field = fn_80056674(cls, i);
        total += (igS32)((igObjectVt*)field)->v0x0B8(self);
    }
    return total;
}
