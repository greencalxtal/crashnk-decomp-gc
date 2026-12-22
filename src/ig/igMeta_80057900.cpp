// Engine unit .text 0x80057900..0x80057B94: registers the fields of a meta
// object (creators, names, offsets) from the static tables at lbl_801FA228
// (fn_80057900).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FA228[];
extern igMetaObject* lbl_80233650;
extern igMetaObject* lbl_80233398;
extern igMetaObject* lbl_802337FC;
}

extern "C" void* fn_80056674(igMetaObject* meta, igS32 index, ...);
extern "C" void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
extern "C" void fn_80056738(igMetaObject* meta, void* names, void* slots,
                            void* offsets, igS32 first);
extern "C" igS32 fn_80056B18(igMetaObject* meta, void* table);
extern "C" void fn_80069550(igMetaField* field, igS32 value);
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void fn_8001F2FC(void* field, igS32 value);
extern "C" void fn_80072D28(void* field, igS32 value);

// Runtime meta field: only the members this initialiser writes.
struct MetaField {
    igU8 _00[0x26];
    igU8 _26;       // +0x26
    igU8 _27[0x34 - 0x27];
    igU8 _34;       // +0x34
    igU8 _35;       // +0x35
    igU32 _38;      // +0x38
    void* _3C;      // +0x3C
};

static MetaField* field(igMetaObject* meta, igS32 index) {
    return (MetaField*)fn_80056674(meta, index);
}

extern "C" void fn_80057900(void) {
    igMetaObject* meta = lbl_80233650;
    igS32 first = fn_80056B18(meta, lbl_801FA228);
    fn_800566BC(meta, lbl_801FA228 + 0x10, 0x19);

    MetaField* f = field(meta, first);
    fn_80045A94(f, -1);
    f->_26 = 0;
    f = field(meta, first + 1);
    fn_80045A94(f, -1);
    f->_26 = 0;

    fn_8001F2FC(fn_80056674(meta, first + 5), 1);
    fn_80069550((igMetaField*)fn_80056674(meta, first + 7), 0);

    f = field(meta, first + 8);
    fn_80045A94(f, -1);
    f->_26 = 0;

    f = field(meta, first + 0xA);
    f->_38 = (igU32)lbl_80233398;
    f->_34 = 1;
    f->_35 = 1;
    f->_3C = 0;

    ((MetaField*)fn_80056674(meta, first + 0xB, 1, lbl_80233398))->_26 = 0;
    f = field(meta, first + 0xC);
    f->_38 = (igU32)lbl_80233398;
    f->_35 = 1;
    f->_3C = 0;
    f->_26 = 0;
    f = (MetaField*)fn_80056674(meta, first + 0xD, 1, lbl_80233398);
    f->_38 = (igU32)lbl_80233398;
    f->_3C = 0;
    f = (MetaField*)fn_80056674(meta, first + 0xE, lbl_80233398);
    f->_38 = (igU32)lbl_80233650;
    f->_3C = 0;
    ((MetaField*)fn_80056674(meta, first + 0xF, lbl_80233650))->_26 = 0;
    field(meta, first + 0x10)->_26 = 0;
    f = field(meta, first + 0x11);
    f->_38 = (igU32)lbl_802337FC;
    f->_35 = 1;
    f->_3C = 0;
    f->_26 = 0;
    fn_80045A94(fn_80056674(meta, first + 0x12, 1, lbl_802337FC), -1);
    field(meta, first + 0x13)->_26 = 0;
    field(meta, first + 0x14)->_26 = 0;
    field(meta, first + 0x15)->_26 = 0;
    field(meta, first + 0x16)->_26 = 0;
    fn_80072D28(fn_80056674(meta, first + 0x17), 4);
    field(meta, first + 0x18)->_26 = 0;
    fn_80056738(meta, lbl_801FA228 + 0x1D4, lbl_801FA228 + 0x238,
                lbl_801FA228 + 0x29C, first);
}
