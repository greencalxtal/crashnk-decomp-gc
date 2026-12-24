// ig unit .text 0x800FA9B8-0x800FAA84
// fn_800FA9B8: adds a field to the meta object lbl_8023ECA8 (name table lbl_80216218),
// with the shared type slot lbl_80232AF8 and the flag 1 at +0x34.

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023ECA8;
extern char lbl_80216218[];
extern igU32 lbl_80232AF8;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
igU32 fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

struct NameTable {
    char _0[0x1C];
    char _1c[0x50];
    char _6c[0xC];
    char _78[0xC];
    char _84[0x4];
};

extern "C" void fn_800FA9B8(void) {
    NameTable* t = (NameTable*)lbl_80216218;
    igMetaObject* meta = lbl_8023ECA8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t->_1c, 3);
    igU8* field = (igU8*)fn_80056674(meta, n);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    *(igU32*)(field + 0x38) = lbl_80232AF8;
    *(field + 0x34) = 1;
    fn_80056738(meta, t->_6c, t->_78, t->_84, n);
}
