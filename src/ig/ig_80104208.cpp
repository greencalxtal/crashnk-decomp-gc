// ig unit .text 0x80104208-0x80104554: field registration of the meta object
// lbl_8023F7F0 (12 fields).
#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_8023F7F0;
extern char lbl_80216DB0[];
extern void* lbl_80239598;
extern void* lbl_8023F7E8;
extern void* lbl_80242560;
extern void* lbl_80239928;
extern void* lbl_802422F0;
extern void* lbl_80240380;
extern void* lbl_80239348;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
void fn_80056B24(void (*callback)());
void fn_80104580();
}

struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38;
};

extern "C" void fn_80104208() {
    igMetaObject* meta = lbl_8023F7F0;
    char* const base = lbl_80216DB0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x34, 12);
    Field* field;

    field = (Field*)fn_80056674(meta, n);
    if (!lbl_80239598)
        lbl_80239598 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80239598;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 1);
    if (!lbl_8023F7E8)
        lbl_8023F7E8 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_8023F7E8;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 2);
    if (!lbl_80242560)
        lbl_80242560 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80242560;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 3);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 4);
    if (!lbl_80239928)
        lbl_80239928 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80239928;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 5);
    if (!lbl_802422F0)
        lbl_802422F0 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_802422F0;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 6);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 7);
    if (!lbl_80240380)
        lbl_80240380 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80240380;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 8);
    if (!lbl_80239348)
        lbl_80239348 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80239348;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 9);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 10);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 11);
    field->_26 = 0;

    fn_80056738(meta, base + 0x118, base + 0x148, base + 0x178, n);
    fn_80056B24(fn_80104580);
}
