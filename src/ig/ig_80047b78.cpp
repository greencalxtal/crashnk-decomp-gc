// ig unit .text 0x80047B78-0x80047D40
// Engine unit: field setup of a class (fn_80047B78).
#include "ig/ig_twins.h"

struct MetaField47B78 {
    igU8 _00[0x34];
    igU8 attr34;
    igU8 _35[3];
    void* value38;
};

extern "C" {
extern igMetaObject* lbl_802333C8;
extern char lbl_801F7D90[];
extern void* lbl_80232B20;
extern void* lbl_80232AF8;
extern void* lbl_80233B28;
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(igMetaObject* meta);
void* fn_800575B0(void* p);
}

extern "C" void fn_80047B78() {
    igMetaObject* meta = lbl_802333C8;
    char* base = lbl_801F7D90;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 6);

    MetaField47B78* field = (MetaField47B78*)fn_80056674(meta, n + 2);
    if (lbl_80232B20 == 0)
        lbl_80232B20 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80232B20;
    field->attr34 = 1;

    field = (MetaField47B78*)fn_80056674(meta, n + 3);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80232AF8;
    field->attr34 = 1;

    field = (MetaField47B78*)fn_80056674(meta, n + 4);
    if (lbl_80233B28 == 0)
        lbl_80233B28 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80233B28;
    field->attr34 = 1;

    field = (MetaField47B78*)fn_80056674(meta, n + 5);
    if (lbl_80233B28 == 0)
        lbl_80233B28 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80233B28;
    field->attr34 = 1;

    fn_80056738(meta, base + 0x90, base + 0xA8, base + 0xC0, n);
}
