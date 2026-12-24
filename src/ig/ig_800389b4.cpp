// ig unit .text 0x800389B4-0x80038A9C: meta field setup for a 6-entry table.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232F60;
extern igS32 lbl_80233650;
extern char lbl_801F59D0[];
}

extern "C" void fn_800389B4(void) {
    void* meta = lbl_80232F60;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801F59D0 + 0x18, 6);
    void* f = fn_80056674(meta, n + 2);
    *(igS32*)((char*)f + 0x38) = lbl_80233650;
    *(igU8*)((char*)f + 0x26) = 0;
    f = fn_80056674(meta, n + 3);
    fn_80045A94(f, -1);
    f = fn_80056674(meta, n + 4);
    *(igS32*)((char*)f + 0x38) = lbl_80233650;
    *(igU8*)((char*)f + 0x26) = 0;
    f = fn_80056674(meta, n + 5);
    fn_80045A94(f, -1);
    fn_80056738(meta, lbl_801F59D0 + 0x88, lbl_801F59D0 + 0xA0, lbl_801F59D0 + 0xB8, n);
}
