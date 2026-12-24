// Engine unit .text 0x800F1F18..0x800F2014 (fn_800F1F18): meta field
// initialiser. Field first is set to -1 (fn_80045A94), field first+1 gets the
// cached slot lbl_802422C8, field first+2 gets its name and the function
// pointer fn_800F2024 at +0x34; the class tables go through fn_80056738.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E6C8;
extern char lbl_80214198[];
extern void* lbl_802422C8;
void* fn_800575B0(void* p);
void fn_80045A94(void* field, igS32 value);
void fn_80031D30(void* field, const char* name);
igU32 fn_800F2024(void);
}

extern "C" void fn_800F1F18(void) {
    igMetaObject* meta = lbl_8023E6C8;
    char* data = lbl_80214198;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x1C, 3);
    fn_80045A94(fn_80056674(meta, first), -1);
    char* f1 = (char*)fn_80056674(meta, first + 1);
    if (lbl_802422C8 == 0)
        lbl_802422C8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f1 + 0x38) = lbl_802422C8;
    char* f2 = (char*)fn_80056674(meta, first + 2);
    fn_80031D30(f2, data + 0x6C);
    *(void**)(f2 + 0x34) = (void*)fn_800F2024;
    fn_80056738(meta, data + 0x48, data + 0x54, data + 0x60, first);
}
