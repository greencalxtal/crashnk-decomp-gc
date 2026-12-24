// ig unit .text 0x801038E4-0x80103A98: field registration of the meta object
// lbl_8023F7C0 (8 fields).
#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_8023F7C0;
extern char lbl_80216B98[];
extern void* lbl_802422C0;
extern void* lbl_80233AF0;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
void fn_80045A94(void* field, igS32 value);
void fn_8001F2FC(void* field, igS32 value);
}

struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38;
};

extern "C" void fn_801038E4() {
    igMetaObject* meta = lbl_8023F7C0;
    char* const base = lbl_80216B98;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 8);

    Field* field = (Field*)fn_80056674(meta, n);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 1);
    if (!lbl_802422C0)
        lbl_802422C0 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_802422C0;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 2);
    fn_80045A94(field, -1);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 3);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 4);
    if (!lbl_80233AF0)
        lbl_80233AF0 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80233AF0;
    field->_34 = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 5);
    fn_8001F2FC(field, 1);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 6);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 7);
    field->_26 = 0;

    fn_80056738(meta, base + 0x98, base + 0xB8, base + 0xD8, n);
}
