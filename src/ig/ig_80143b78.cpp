// Engine unit .text 0x80143B78..0x80143C38 (fn_80143B78, 1 function): registers two
// fields of the meta class in lbl_80242600 from the descriptor data at lbl_8021F0B0.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_80242600;
extern "C" char lbl_8021F0B0[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80031D30(void* field, const char* name);
extern "C" void fn_8014A310();
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);

extern "C" void fn_80143B78() {
    igMetaObject* meta = lbl_80242600;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021F0B0 + 0x10, 2);

    void* f = fn_80056674(meta, n);
    fn_80031D30(f, lbl_8021F0B0 + 0x50);
    *(void**)((char*)f + 0x34) = (void*)fn_8014A310;

    f = fn_80056674(meta, n + 1);
    fn_80031D30(f, lbl_8021F0B0 + 0x54);
    *(void**)((char*)f + 0x34) = (void*)fn_8014A310;

    fn_80056738(meta, lbl_8021F0B0 + 0x38, lbl_8021F0B0 + 0x40, lbl_8021F0B0 + 0x48, n);
}
