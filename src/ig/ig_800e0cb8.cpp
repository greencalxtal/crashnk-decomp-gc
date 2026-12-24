// ig unit .text 0x800E0CB8-0x800E10EC: field registration of the visual
// context class (27 fields, meta at lbl_8023B010).
#include "ig/ig_object.h"

struct Descriptor {
    char _000[0x24];
    char factories[0x254];   // 0x024
    char names[0x6C];        // 0x278
    char keys[0x6C];         // 0x2E4
    char offsets[0x6C];      // 0x350
    char enumDefault[4];     // 0x3BC
};

// View over the meta field classes set here: +0x34 and up depends on the class.
struct Field {
    igU8 _00[0x24];
    igU8 _24;
    igU8 _25;
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    union {
        igMetaObject* (*getMeta)();
        struct { igU8 _34, _35, _36, _37; } b;
    } _34;
    igMetaObject* _38;
    void* _3C;
    union {
        igS32 count;
        struct { igU8 _40, _41, _42, _43; } b;
    } _40;
};

struct MetaView {
    igU8 _00[0x3C];
    void* (*_3C)();
};

extern "C" {
extern igMetaObject* lbl_8023B010;
extern igMetaObject* lbl_80233D00;
extern void* lbl_80239A84;
extern igMetaObject* lbl_8023AD98;
extern igMetaObject* lbl_8023A9B8;
extern igMetaObject* lbl_8023A9D0;
extern igMetaObject* lbl_80233500;
extern char lbl_80212328[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, void* factories, igS32 count);
Field* fn_80056674(igMetaObject* meta, igS32 index);
igMetaObject* fn_800575B0(void* pool);
void fn_80056738(igMetaObject* meta, void* names, void* keys, void* offsets, igS32 first);
void fn_80045A94(Field* field, igS32 value);
void fn_80048270(Field* field, long long value);  // value in r5:r6, r4 is skipped
void fn_80031D30(Field* field, const char* name);
void fn_8001F2FC(Field* field, igS32 value);
void fn_800A978C();
igMetaObject* fn_800C83D4();
void* fn_800C33F0();

void fn_800E0CB8() {
    igMetaObject* meta = lbl_8023B010;
    Descriptor* desc = (Descriptor*)lbl_80212328;
    igS32 n = fn_80056B18(meta);
    Field* field;
    fn_800566BC(meta, desc->factories, 0x1B);
    fn_80045A94(fn_80056674(meta, n), -1);
    field = fn_80056674(meta, n + 1);
    if (lbl_80233D00 == 0)
        lbl_80233D00 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80233D00;
    field->_24 = 3;
    field = fn_80056674(meta, n + 6);
    field->_26 = 0;
    field = fn_80056674(meta, n + 7);
    field->_26 = 0;
    field = fn_80056674(meta, n + 8);
    if (lbl_80239A84 == 0)
        fn_800A978C();
    field->_3C = lbl_80239A84;
    field->_34.b._35 = 1;
    field->_40.b._40 = 1;
    field->_40.b._41 = 1;
    field->_26 = 0;
    field = fn_80056674(meta, n + 9);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0xA);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0xB);
    fn_80048270(field, 0);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0xC);
    fn_80031D30(field, desc->enumDefault);
    field->_34.getMeta = fn_800C83D4;
    field = fn_80056674(meta, n + 0xD);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0xE);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0xF);
    fn_8001F2FC(field, 1);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0x10);
    if (lbl_8023AD98 == 0)
        lbl_8023AD98 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_8023AD98;
    field->_40.count = 0x10;
    field->_26 = 0;
    field = fn_80056674(meta, n + 0x11);
    if (lbl_8023A9B8 == 0)
        lbl_8023A9B8 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_8023A9B8;
    field->_24 = 3;
    field->_26 = 0;
    field = fn_80056674(meta, n + 0x12);
    if (lbl_8023A9D0 == 0)
        lbl_8023A9D0 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_8023A9D0;
    field->_24 = 3;
    field->_26 = 0;
    field = fn_80056674(meta, n + 0x13);
    field->_26 = 0;
    field = fn_80056674(meta, n + 0x14);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x15);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x16);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x17);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x18);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x19);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    field = fn_80056674(meta, n + 0x1A);
    field->_38 = lbl_80233500;
    field->_24 = 3;
    fn_80056738(meta, desc->names, desc->keys, desc->offsets, n);
    ((MetaView*)lbl_8023B010)->_3C = fn_800C33F0;
}
}
