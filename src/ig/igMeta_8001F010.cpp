// Engine unit .text 0x8001F010..0x8001F09C: field setup of a class meta object
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

class igMetaObject;

extern "C" igMetaObject* lbl_802329F0;
extern "C" char lbl_801F0F00[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, void* name, int flag);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80045A94(void* field, int flag);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 n);

extern "C" void fn_8001F010() {
    char* base = lbl_801F0F00;
    igMetaObject* meta = lbl_802329F0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
