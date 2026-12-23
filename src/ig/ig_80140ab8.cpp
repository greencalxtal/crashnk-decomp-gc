// Engine unit .text 0x80140AB8..0x80140B44 (fn_80140AB8, 1 function): registers the
// field list of a meta class (lbl_802425A8) from the descriptor data at lbl_8021E970.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_802425A8;
extern "C" char lbl_8021E970[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);

extern "C" void fn_80140AB8() {
    igMetaObject* meta = lbl_802425A8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021E970 + 0x18, 2);
    *(igU16*)((char*)fn_80056674(meta, n + 1) + 0x14) = 0xC;
    fn_80056738(meta, lbl_8021E970 + 0x34, lbl_8021E970 + 0x3C, lbl_8021E970 + 0x44, n);
}
