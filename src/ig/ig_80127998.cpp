// Engine unit .text 0x80127998..0x80127AB8 (2 functions): fn_80127998 (the
// first element of a list whose field +8 matches the key, or 0) and
// fn_80127A18 (removes that element and stores success, or stores failure,
// through the hidden result pointer). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igU32 fn_80136720(void* list);
extern "C" void* fn_8013672C(void* list, igU32 index);
extern "C" void fn_80136740(void* list, igU32 index);
extern "C" igU8 fn_8005A1C0(void* element, void* key);

extern "C" void* fn_80127998(void* list, void* key) {
    igU32 n = fn_80136720(list);
    for (igU32 i = 0; i < n; i++) {
        void* e = fn_8013672C(list, i);
        if (fn_8005A1C0(*(void**)((char*)e + 0x8), key))
            return e;
    }
    return 0;
}

extern "C" void fn_80127A18(igResult* out, void* list, void* key) {
    igU32 n = fn_80136720(list);
    for (igU32 i = 0; i < n; i++) {
        void* e = fn_8013672C(list, i);
        if (fn_8005A1C0(*(void**)((char*)e + 0x8), key)) {
            fn_80136740(list, i);
            *out = lbl_802339D8;
            return;
        }
    }
    *out = lbl_802339DC;
}
