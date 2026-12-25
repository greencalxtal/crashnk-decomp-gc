// ig unit .text 0x800BF9F4-0x800BFAA0: fn_800BF9F4, field setup of
// a meta object with one field.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023A440;
extern char lbl_80209E08[];
igS32 fn_80056B18(igMetaObject* meta);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(igMetaObject* meta, const char* creators, int count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 first);
igMetaObject* fn_800BFAA0();
}

struct MetaField {
    igU8 _00[0x14];
    igU16 _14;
    igU8 _16[0x26 - 0x16];
    igU8 _26;
};

extern "C" void fn_800BF9F4() {
    igMetaObject* meta = lbl_8023A440;
    char* tables = lbl_80209E08;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, tables + 0x10, 1);

    MetaField* f = (MetaField*)fn_80056674(meta, first);
    f->_14 = 0x7C;
    f->_26 = 0;
    fn_80056738(meta, tables + 0x20, tables + 0x24, tables + 0x28, first);
    ((void**)lbl_8023A440)[0x40 / 4] = (void*)fn_800BFAA0;
}
