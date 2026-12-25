// ig unit .text 0x800D9B40-0x800D9CF8: field setup of the class registered by
// igMeta_800D9A14.cpp (igVertexArray1_1).
#include "ig/ig_object.h"

struct Field {
    igU8 _00[0x14];
    igU16 _14;
    igU8 _16[0x24 - 0x16];
    igU8 _24;
    igU8 _25;
    igU8 _26;
    igU8 _27;
    igU8 _28;
    igU8 _29[0x35 - 0x29];
    igU8 _35;
    igU8 _36[2];
    void* _38;
    void* _3C;
    igU8 _40;
    igU8 _41;
};

extern "C" {
extern igMetaObject* lbl_8023AD18;
extern char lbl_802112D8[];
extern void* lbl_80232FE4;
extern void* lbl_80233500;
extern void* lbl_80233D1C;
Field* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(igMetaObject* meta);
void fn_8003A334();
void fn_80071258(void);
igMetaObject* fn_800C2AFC();

void fn_800D9B40() {
    char* base = lbl_802112D8;
    igMetaObject* meta = lbl_8023AD18;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 6);
    Field* field = fn_80056674(meta, n);
    field->_14 = 4;

    field = fn_80056674(meta, n + 1);
    if (!lbl_80232FE4)
        fn_8003A334();
    field->_3C = lbl_80232FE4;
    field->_35 = 1;
    field->_40 = 1;
    field->_41 = 1;

    field = fn_80056674(meta, n + 2);
    if (!lbl_80233D1C)
        fn_80071258();
    field->_3C = lbl_80233D1C;
    field->_35 = 1;
    field->_40 = 1;
    field->_41 = 1;

    fn_80056674(meta, n + 3)->_26 = 0;

    field = fn_80056674(meta, n + 4);
    if (!lbl_80232FE4)
        fn_8003A334();
    field->_3C = lbl_80232FE4;
    field->_35 = 1;
    field->_40 = 1;
    field->_41 = 1;

    field = fn_80056674(meta, n + 5);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field->_26 = 0;
    field->_28 = 1;
    field->_27 = 1;

    fn_80056738(meta, base + 0x88, base + 0xA0, base + 0xB8, n);
    *(void**)((char*)lbl_8023AD18 + 0x3C) = (void*)fn_800C2AFC;
}
}
