// Engine unit .text 0x8002BF54..0x8002C1A4: field setup of the directory class (fn_8002BF54).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void fn_80069550(void* field, const char* name);
void* fn_800575B0(void* p);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_802329D0;
extern void* lbl_80232BB0;
extern char lbl_801F3198[];
extern void* lbl_80232BE8;
extern void* lbl_80233378;
extern void* lbl_80233990;
extern void* lbl_80232B40;
extern void* lbl_80232AC8;
}

#pragma opt_propagation off
extern "C" void fn_8002BF54() {
    void* meta = lbl_80232BB0;
    char* base = lbl_801F3198;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x28, 0xC);

    char* f = (char*)fn_80056674(meta, n);
    fn_80069550(f, 0);
    f[0x35] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80232BE8 == 0)
        lbl_80232BE8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232BE8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_80233378 == 0)
        lbl_80233378 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80233378;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 3);
    if (lbl_80233990 == 0)
        lbl_80233990 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80233990;
    f[0x3C] = 0;

    fn_8001F2FC(fn_80056674(meta, n + 5), 1);

    f = (char*)fn_80056674(meta, n + 8);
    if (lbl_80232B40 == 0)
        lbl_80232B40 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232B40;

    fn_8001F2FC(fn_80056674(meta, n + 0xA), 1);

    f = (char*)fn_80056674(meta, n + 11);
    if (lbl_80232AC8 == 0)
        lbl_80232AC8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232AC8;

    fn_80056738(meta, base + 0x124, base + 0x154, base + 0x184, n);
}
