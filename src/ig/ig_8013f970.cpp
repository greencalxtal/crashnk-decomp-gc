// fn_8013F970: overrides the meta of an inherited field (same shape as fn_80058870).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"
#include "ig/ig_list.h"

// A field object as seen by the field initialiser: only the members it sets.
struct igFieldOverride {
    igU8          _00[0x1C];
    void*         _1C;
    igU8          _20[0x38 - 0x20];
    igU32         _38;
    igMetaObject* _3C;
    igU8          _40[2];
    igU8          _42;
};

extern "C" {
extern igMetaObject* lbl_80242580;
extern void* lbl_80242584;
extern igMetaObject* lbl_80233854; // igMemoryRefMetaField class meta (when ready)
extern char lbl_8021E794[];
void fn_8005DE90();
}

extern "C" void fn_8013F970() {
    igMetaObject* meta = lbl_80242580;
    igMetaField* f = fn_80056688(meta, lbl_8021E794);
    igS32 index = meta->_fields->indexOf(f);
    igFieldOverride* c = (igFieldOverride*)fn_8005A4DC((igObject*)f, 1);
    if (!lbl_80233854)
        fn_8005DE90();
    c->_3C = lbl_80233854;
    c->_38 = 0;
    c->_42 = 0;
    c->_1C = &lbl_80242584;
    fn_800565F4(meta, index, (igMetaField*)c);
}
