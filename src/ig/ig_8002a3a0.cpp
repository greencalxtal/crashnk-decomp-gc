// Engine unit .text 0x8002A3A0..0x8002A568: field setup of the class with four default-valued fields (fn_8002A3A0).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232B70;
extern char lbl_801F2E30[];
extern void* lbl_80233838;
extern void* lbl_80232B68;
extern void* lbl_80232AC8;
extern void* lbl_80233B20;
}

#pragma opt_propagation off
extern "C" void fn_8002A3A0() {
    void* meta = lbl_80232B70;
    char* base = lbl_801F2E30;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x2C, 5);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80233838 == 0)
        lbl_80233838 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80233838;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80232B68 == 0)
        lbl_80232B68 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232B68;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_80232AC8 == 0)
        lbl_80232AC8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232AC8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 3);
    if (lbl_80233B20 == 0)
        lbl_80233B20 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80233B20;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x90, base + 0xA4, base + 0xB8, n);
}
