// Engine unit .text 0x80140D98..0x80140E24 (fn_80140D98, 1 function): same field registration
// as fn_80140AB8 for the meta class lbl_802425B8, descriptor data at lbl_8021EA10.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_802425B8;
extern "C" char lbl_8021EA10[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);

extern "C" void fn_80140D98() {
    igMetaObject* meta = lbl_802425B8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021EA10 + 0x20, 3);
    *(igU16*)((char*)fn_80056674(meta, n + 1) + 0x14) = 0xC;
    fn_80056738(meta, lbl_8021EA10 + 0x48, lbl_8021EA10 + 0x54, lbl_8021EA10 + 0x60, n);
}
