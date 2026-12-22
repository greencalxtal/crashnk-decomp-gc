// Engine unit .text 0x8005F5A0..0x8005F970: field initialisers of a class.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802338F0;
extern char lbl_801FAF50[];
extern void* lbl_802338E8;
extern void* lbl_802333B0;
extern void* lbl_802333C0;
igMetaField* fn_800575B0(void* arg);
}

extern "C" void fn_8005F5A0() {
    igMetaObject* meta = lbl_802338F0;
    char* base = lbl_801FAF50;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 4);
    fn_80069550(fn_80056674(meta, n), (igS32)(base + 0xA4));

    igMetaField* field = fn_80056674(meta, n + 1);
    if (!lbl_802338E8)
        lbl_802338E8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_802338E8;
    *(igU8*)((char*)field + 0x34) = 1;

    field = fn_80056674(meta, n + 2);
    if (!lbl_802333B0)
        lbl_802333B0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_802333B0;
    *(igU8*)((char*)field + 0x34) = 1;

    field = fn_80056674(meta, n + 3);
    if (!lbl_802333C0)
        lbl_802333C0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_802333C0;
    *(igU8*)((char*)field + 0x34) = 1;

    fn_80056738(meta, base + 0x74, base + 0x84, base + 0x94, n);
}

extern "C" {
extern void* lbl_802333A8;
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
void* fn_800468DC(void* pool, const char* text);
}

extern "C" void fn_8005F728(void* self) {
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    char* text = (char*)fn_800468DC(lbl_802333A8, 0);
    char** name = (char**)((char*)self + 8);
    if (*name) {
        igStringHeader* h = (igStringHeader*)(*name - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *name = text;
    igObject** ref = (igObject**)((char*)self + 0xC);
    if (*ref)
        (*ref)->release();
    *ref = 0;
}
