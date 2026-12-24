// ig unit .text 0x800FA520-0x800FA598
// fn_800FA520: adds a field to the meta object lbl_8023ECA0 (field name table lbl_802160F0).

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023ECA0;
extern char lbl_802160F0[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

struct NameTable {
    char _0[0xC];
    char _c[0x10];
    char _1c[0x4];
    char _20[0x4];
    char _24[0x4];
};

extern "C" void fn_800FA520(void) {
    NameTable* t = (NameTable*)lbl_802160F0;
    igMetaObject* meta = lbl_8023ECA0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t->_c, 1);
    fn_80056738(meta, t->_1c, t->_20, t->_24, n);
}
