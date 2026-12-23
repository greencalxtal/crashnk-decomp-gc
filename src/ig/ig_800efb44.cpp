// Engine unit .text 0x800EFB44..0x800EFC98: meta field registration of a class
// with 8 fields (two object-ref fields with a lazily resolved ref type, one
// bool/int pair with defaults).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
typedef struct Meta Meta;
extern Meta* lbl_8023E628;
extern char lbl_80213878[];
extern void* lbl_8023EB30;
extern void* lbl_802422C0;
extern char* lbl_802329D0;
igS32 fn_80056B18(Meta*);
void fn_800566BC(Meta*, const char*, igS32);
void* fn_80056674(Meta*, igS32);
void* fn_800575B0(void*);
void fn_80045A94(void*, int);
void fn_80056738(Meta*, void*, void*, void*, igS32);
}

extern "C" void fn_800EFB44() {
    char* base = lbl_80213878;
    Meta* meta = lbl_8023E628;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x28, 8);
    char* field = (char*)fn_80056674(meta, n);
    if (lbl_8023EB30 == 0) {
        lbl_8023EB30 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    }
    *(void**)(field + 0x38) = lbl_8023EB30;
    *(igU8*)(field + 0x24) = 2;
    field = (char*)fn_80056674(meta, n + 1);
    if (lbl_802422C0 == 0) {
        lbl_802422C0 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    }
    *(void**)(field + 0x38) = lbl_802422C0;
    *(igU8*)(field + 0x24) = 2;
    field = (char*)fn_80056674(meta, n + 6);
    fn_80045A94(field, 1);
    *(igU8*)(field + 0x26) = 0;
    fn_80045A94(fn_80056674(meta, n + 7), -1);
    fn_80056738(meta, base + 0xDC, base + 0xFC, base + 0x11C, n);
}
