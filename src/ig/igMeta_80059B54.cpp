// Engine unit .text 0x80059B54..0x80059D78: lays out a class's fields into a
// caller size record using a per-object field table, with a moving size limit
// taken from the table entries.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igMetaObject* lbl_80233940;
extern "C" igObject* lbl_80233394;
extern "C" void fn_80045CE0();
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" igMetaField* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" igU8 fn_8005A5AC(void* field, igMetaObject* meta);
extern "C" void fn_80054D68(igMetaField* field, igObject* self);
extern "C" igS32 fn_80054F88(igMetaField* field, igObject* self, igS16* cursor,
                             void* object, igU8 flag);

// Parts of the meta object, meta field, caller record and table read here.
struct MetaReady {
    igU8 _00[0x19];
    igU8 _19;
};

struct FieldExtra {
    igU8 _00[0x25];
    igU8 _25;
    igU8 _26[0x34 - 0x26];
    igU8 _34;
};

struct Layout {
    igS32 _00;
    igS32 _04;
    igS16 _08;
};

struct Table {
    igU8 _00[8];
    igS32 _08;
    igU8 _0C[4];
    void** _10;
};

struct SubTable {
    igU8 _00[8];
    igS32 _08;
    igU8 _0C[4];
    igS16* _10;
};

extern "C" igS32 fn_80059B54(igObject* self, Layout* layout, void* object,
                             igU32 unused, igU8 flag) {
    igMetaObject* meta = self->getMeta();
    if (((MetaReady*)meta)->_19 == 0)
        return 0;
    Table* table = *(Table**)((char*)object + 0x38);
    if (flag) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((igObjectVt2*)lbl_80233394)->v0x0C4(layout, (void*)2);
    }
    SubTable* sub = (SubTable*)table->_10[layout->_00];
    igS16* cursor = &layout->_08;
    igS32 first = fn_80056B18(lbl_802337FC);
    igS32 end = fn_80056B18(meta);
    igS32 limit;
    igS32 step;
    igS32 n = 0;
    if (sub->_08 == 0) {
        limit = (igS16)end;
        step = 0;
    } else {
        limit = sub->_10[0];
        step = 1;
    }
    for (igS32 i = first; i < end; i++) {
        igMetaField* field = fn_80056674(meta, i);
        FieldExtra* extra = (FieldExtra*)field;
        if (i < limit) {
            ((igObjectVt*)field)->v0x070(self);
            if (!(fn_8005A5AC(field, lbl_80233940) && extra->_34))
                fn_80054D68(field, self);
        } else {
            igS32 size = fn_80054F88(field, self, cursor, object, flag);
            n++;
            cursor = (igS16*)((char*)cursor + size);
            if (n == sub->_08) {
                limit = (igS16)end;
            } else {
                limit = sub->_10[step];
                step++;
            }
        }
    }
    igS32 result = layout->_04;
    if (flag) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((igObjectVt2*)lbl_80233394)->v0x0C4(layout, (void*)2);
    }
    ((igObjectVt0*)self)->v0x038();
    return result;
}
