// ig unit .text 0x80118A48-0x80118D40
// Field registration of one class (thirteen fields).

#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
}

/* A registered meta field: only the bytes this unit writes. */
struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    void* _34; /* a function, or a flag byte for reference fields */
    void* _38; /* meta object of a reference field */
};

/* Meta object of the referenced class, looked up on first use. */
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" {
extern igMetaObject* lbl_80240980;
extern char lbl_802194D8[];
extern void* lbl_8023ADA8;
extern void* lbl_8023AB90;
extern void* lbl_802399C0;
extern void* lbl_80232AF0;
extern void* lbl_80232B20;
extern void* lbl_8023ACC8;
void fn_80031D30(void* field, const char* name);
void fn_800C84E8();
}

extern "C" void fn_80118A48() {
    igMetaObject* meta = lbl_80240980;
    char* desc = lbl_802194D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x28, 13);
    Field* f = (Field*)fn_80056674(meta, n);
    f->_38 = cached(lbl_8023ADA8);
    f = (Field*)fn_80056674(meta, n + 1);
    f->_38 = cached(lbl_8023AB90);
    f = (Field*)fn_80056674(meta, n + 4);
    f->_38 = cached(lbl_802399C0);
    f = (Field*)fn_80056674(meta, n + 5);
    f->_38 = cached(lbl_80232AF0);
    f = (Field*)fn_80056674(meta, n + 6);
    f->_38 = cached(lbl_802399C0);
    f = (Field*)fn_80056674(meta, n + 7);
    f->_38 = cached(lbl_80232AF0);
    f = (Field*)fn_80056674(meta, n + 8);
    fn_80031D30(f, desc + 0x1AC);
    f->_34 = (void*)fn_800C84E8;
    f = (Field*)fn_80056674(meta, n + 11);
    f->_38 = cached(lbl_80232B20);
    f = (Field*)fn_80056674(meta, n + 12);
    f->_38 = cached(lbl_8023ACC8);
    fn_80056738(meta, desc + 0x110, desc + 0x144, desc + 0x178, n);
}
