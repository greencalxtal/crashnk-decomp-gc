// ig unit .text 0x801481C0-0x80148368
// Field setup of one class meta object (lbl_802426D0).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_802426D0;
extern char lbl_8021FA90[];
extern void* lbl_802408A8;
extern void* lbl_802392C8;
extern igF32 lbl_801E7FA8;
extern igF32 lbl_801E7FAC;
void fn_800ADC60(void* field, const igF32* v);
void fn_800AEF1C(void* field, const igF32* v);
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_801481C0() {
    igMetaObject* meta = lbl_802426D0;
    char* const base = lbl_8021FA90;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 4);
    char* f;

    f = (char*)fn_80056674(meta, n);
    if (lbl_802408A8 == 0)
        lbl_802408A8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802408A8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    igF32 a[3];
    a[0] = lbl_801E7FA8;
    a[1] = lbl_801E7FA8;
    a[2] = lbl_801E7FA8;
    fn_800ADC60(f, a);

    f = (char*)fn_80056674(meta, n + 2);
    igF32 b[4];
    b[0] = lbl_801E7FAC;
    b[1] = lbl_801E7FAC;
    b[2] = lbl_801E7FAC;
    b[3] = lbl_801E7FAC;
    fn_800AEF1C(f, b);

    f = (char*)fn_80056674(meta, n + 3);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392C8;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x64, base + 0x74, base + 0x84, n);
}

extern "C" void fn_80058A54(void* self);

extern "C" void fn_80148334(void* self) {
    fn_80058A54(self);
    *(void**)(*(char**)((char*)self + 0x1C) + 0x20) = self;
}
