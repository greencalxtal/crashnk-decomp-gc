// Engine unit .text 0x800596C4..0x80059848: lays out the fields of a class
// into a caller buffer: two header words, then a run of field records.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igObject* lbl_80233394;
extern "C" void fn_80045CE0();
extern "C" igS32 fn_80056EA0(igObject* object, igMetaObject* meta);
extern "C" igS32 fn_800595EC(igObject* self);
extern "C" igS32 fn_80054EF8(void* field, void* self, void* dst, void* a4,
                             igU8 a5);

// Opaque parts of the meta object and of a meta field read here.
struct MetaExtra {
    igU8 _00[0x19];
    igU8 _19;
    igU8 _1A[0x40 - 0x1A];
    void* (*_40)(void*);
};

struct FieldExtra {
    igU8 _00[0x25];
    igU8 _25;
    igU8 _26;
};

static inline igMetaObject* resolveMeta(igMetaObject* meta, void* arg) {
    if (((MetaExtra*)meta)->_40)
        return (igMetaObject*)((MetaExtra*)meta)->_40(arg);
    return meta;
}

// Header (owner index, size) and then every persistent field of `base`.
static inline igS32 writeFields(igObject* self, igU32* p, void* a5, void* a6,
                                igU8 a7, igMetaObject* base) {
    igS32 n = 0;
    if (a6)
        n = fn_80056EA0((igObject*)a6, base);
    igS32 end = fn_80056B18(base);
    igS32 i = fn_80056B18(lbl_802337FC);
    *p = n;
    p[1] = fn_800595EC(self);
    if (a7) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((igObjectVt2*)lbl_80233394)->v0x0C4(p, (void*)2);
    }
    p += 2;
    for (; i < end; i++) {
        igMetaField* field = fn_80056674(base, i);
        if (((FieldExtra*)field)->_26 == 1 && ((FieldExtra*)field)->_25 == 0)
            p = (igU32*)((char*)p + fn_80054EF8(field, self, p, a5, a7));
    }
    return fn_800595EC(self);
}

extern "C" igS32 fn_800596C4(igObject* self, igU32* out, void* a5, void* a6,
                             igU8 a7) {
    igMetaObject* meta = self->getMeta();
    if (((MetaExtra*)meta)->_19 == 0)
        return 0;
    void* arg = ((igObjectVt0*)self)->v0x034();
    return writeFields(self, out, a5, a6, a7, resolveMeta(meta, arg));
}
