// Engine unit .text 0x80052F8C..0x80053050: releases every element of the
// array a serialized slot points at (fn_80052F8C).
#include "ig/ig_object.h"

extern "C" void* lbl_80233850;
extern "C" igU32 fn_8004B34C(void* p);
extern "C" igU8 fn_8005A5AC(void* field, void* value);

extern "C" void fn_80052F8C(void* self, char* base) {
    void* meta = *(void**)((char*)self + 0x3C);
    if (!*(igU8*)((char*)self + 0x42) || !meta || !fn_8005A5AC(meta, lbl_80233850))
        return;
    igObject* p = *(igObject**)(base + *(igU32*)((char*)self + 8));
    if (!p)
        return;
    igS32 n = (igS32)(fn_8004B34C(p) >> 2);
    for (igS32 i = 0; i < n; i++) {
        igObject* e = ((igObject**)p)[i];
        if (e)
            e->release();
    }
}
