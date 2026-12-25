// Engine unit .text 0x80058074..0x80058140: field initialiser of a list class.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_802336B8;
extern "C" char lbl_801FA580[];
extern "C" void* _Meta__17igNamedObjectList;
extern "C" void* fn_800575B0(void*);
extern "C" igS32 fn_80056B18(igMetaObject*);
extern "C" igMetaField* fn_80056674(igMetaObject*, igS32);
extern "C" void fn_800566BC(igMetaObject*, void*, igS32);
extern "C" void fn_80056738(igMetaObject*, void*, void*, void*, igS32);

extern "C" void fn_80058074() {
    char* base = lbl_801FA580;
    igMetaObject* meta = lbl_802336B8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);
    igMetaField* field = fn_80056674(meta, n);
    if (!_Meta__17igNamedObjectList)
        _Meta__17igNamedObjectList = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    field->_38 = (igS32)_Meta__17igNamedObjectList;
    *(igU8*)&field->_34 = 1; // retail stb
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
