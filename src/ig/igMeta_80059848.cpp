// Engine unit .text 0x80059848..0x80059B54: lays out the fields a class adds
// beyond its parent into a caller size record, dispatching each field by kind
// and stepping a per-field size cursor.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" igMetaObject* lbl_80233940;
extern "C" igObject* lbl_80233394;
extern "C" igObject* lbl_802339EC;
extern "C" void fn_80045CE0();
extern "C" void fn_80066B8C();
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" igMetaField* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" igU8 fn_8005A5AC(void* field, igMetaObject* meta);
extern "C" void fn_80054D68(igMetaField* field, igObject* self);
extern "C" igS32 fn_80054F48(igMetaField* field, igObject* self, igS16* cursor,
                             void* object, igU8 flag);

// Parts of the meta object and of a meta field read here.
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

// Caller size record: a value at +4, a field limit at +8 and the cursor of
// per-field sizes from +0xC.
struct Layout {
    igU8 _00[4];
    igS32 _04;
    igS32 _08;
    igS16 _0C;
};

extern "C" igS32 fn_80059848(igObject* self, Layout* layout, void* object,
                             igU32 unused, igU8 flag) {
    igMetaObject* meta = self->getMeta();
    if (((MetaReady*)meta)->_19 == 0)
        return 0;
    if (flag) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((igObjectVt2*)lbl_80233394)->v0x0C4(layout, (void*)3);
    }
    igS32 first = fn_80056B18(lbl_802337FC);
    igS32 end = fn_80056B18(meta);
    igS16* cursor = &layout->_0C;
    igS32 added = 0;
    igS32 used = 0;
    for (igS32 i = first; i < end; i++) {
        igMetaField* field = fn_80056674(meta, i);
        FieldExtra* extra = (FieldExtra*)field;
        if (extra->_25) {
            ((igObjectVt*)field)->v0x070(self);
            added++;
            if (!(fn_8005A5AC(field, lbl_80233940) && extra->_34))
                fn_80054D68(field, self);
        } else if (used >= layout->_08) {
            ((igObjectVt*)field)->v0x070(self);
            if (!(fn_8005A5AC(field, lbl_80233940) && extra->_34))
                fn_80054D68(field, self);
        } else {
            if (flag) {
                if (!lbl_802339EC)
                    fn_80066B8C();
                ((igObjectVt2*)lbl_802339EC)->v0x0C4(cursor, (void*)2);
            }
            if (*cursor + added > i) {
                ((igObjectVt*)field)->v0x070(self);
                if (!(fn_8005A5AC(field, lbl_80233940) && extra->_34))
                    fn_80054D68(field, self);
                if (flag) {
                    if (!lbl_802339EC)
                        fn_80066B8C();
                    ((igObjectVt2*)lbl_802339EC)->v0x0C4(cursor, (void*)2);
                }
            } else {
                igS32 size = fn_80054F48(field, self, cursor, object, flag);
                used++;
                cursor = (igS16*)((char*)cursor + size);
            }
        }
    }
    if (flag) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((igObjectVt2*)lbl_80233394)->v0x0C4(layout, (void*)3);
    }
    igS32 result = layout->_04;
    ((igObjectVt0*)self)->v0x038();
    return result;
}
