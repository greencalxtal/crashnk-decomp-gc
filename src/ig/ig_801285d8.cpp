// ig unit .text 0x801285D8-0x80128664 (fn_801285D8): field setup of one class.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241C08;
extern char lbl_8021B8C8[];

void fn_80045A94(void* field, igS32 value);
}

extern "C" void fn_801285D8() {
    igMetaObject* meta = lbl_80241C08;
    char* const base = lbl_8021B8C8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 3);
    fn_80045A94(fn_80056674(meta, n + 1), -1);
    fn_80056738(meta, base + 0x3C, base + 0x48, base + 0x54, n);
}
