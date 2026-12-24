// ig unit .text 0x800E0A68-0x800E0B34: field registration of
// igVisualContextCapabilityManager.
#include "ig/ig_object.h"

struct Descriptor {
    char _00[0x2C];
    char factories[0x14];  // 0x2C
    char names[4];         // 0x40
    char keys[4];          // 0x44
    char offsets[4];       // 0x48
};
struct RefField {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x38 - 0x27];
    void* _38;
};

extern "C" {
extern igMetaObject* lbl_8023B008;
extern igMetaObject* lbl_8023B010;
extern char lbl_802122D8[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, void* factories, igS32 count);
RefField* fn_80056674(igMetaObject* meta, igS32 index);
igMetaObject* fn_800575B0(void* pool);
void fn_80056738(igMetaObject* meta, void* names, void* keys, void* offsets, igS32 first);

void fn_800E0A68() {
    igMetaObject* meta = lbl_8023B008;
    Descriptor* desc = (Descriptor*)lbl_802122D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc->factories, 1);
    RefField* field = fn_80056674(meta, n);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_8023B010;
    field->_26 = 0;
    fn_80056738(meta, desc->names, desc->keys, desc->offsets, n);
}
}
