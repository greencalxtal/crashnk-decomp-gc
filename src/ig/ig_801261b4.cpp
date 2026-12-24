// ig unit .text 0x801261B4-0x80126354 (2 functions): field setup of one class and the
// lazily registered enum of its third field.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_list.h"
#include "ig/ig_meta_class.h"

struct EnumTable {
    char name[0x48];
    char* keys[4];    // +0x48
    igS32 values[4];  // +0x58
    char label[4];    // +0x68
};

extern "C" {
extern igMetaObject* lbl_80241BB0;
extern char lbl_8021B278[];
extern EnumTable lbl_8021B340;
extern void* lbl_80241BC0;

void* fn_800575B0(void* p);
void fn_80031D30(void* field, const char* name);
void* fn_80054328(void* name, void* keys, void* values, int count);
void* fn_801262F8();
}

extern "C" void fn_801261B4() {
    igMetaObject* meta = lbl_80241BB0;
    char* const base = lbl_8021B278;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);

    char* f = (char*)fn_80056674(meta, n);
    if (igNamedObjectList::_Meta == 0)
        igNamedObjectList::_Meta = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = igNamedObjectList::_Meta;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (igNamedObjectList::_Meta == 0)
        igNamedObjectList::_Meta = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = igNamedObjectList::_Meta;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 2);
    fn_80031D30(f, base + 0x74);
    *(void* (**)())(f + 0x34) = fn_801262F8;

    fn_80056738(meta, base + 0x50, base + 0x5C, base + 0x68, n);
}

extern "C" void* fn_801262F8() {
    EnumTable* t = &lbl_8021B340;
    if (lbl_80241BC0 == 0)
        lbl_80241BC0 = fn_80054328(t->label, t->keys, t->values, 4);
    return lbl_80241BC0;
}
