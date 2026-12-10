// Engine unit .text 0x800533C8..0x80053480: finalises every element of the
// array a serialized slot points at (fn_800533C8).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_80233850;
extern "C" igU32 fn_8004B34C(void* p);
extern "C" void fn_8005A394(void* element, void* a, void* b);
extern "C" igU8 fn_8005A5AC(void* field, void* value);

extern "C" void fn_800533C8(void* self, char* base, void* arg2, void* arg3) {
    void* meta = *(void**)((char*)self + 0x3C);
    if (!fn_8005A5AC(meta, lbl_80233850))
        return;
    void* p = *(void**)(base + *(igU32*)((char*)self + 8));
    if (!p)
        return;
    igS32 n = (igS32)(fn_8004B34C(p) >> 2);
    for (igS32 i = 0; i < n; i++) {
        igObject* e = ((igObject**)p)[i];
        if (e) {
            ((igObjectVt0*)e)->v0x040();
            fn_8005A394(e, arg2, arg3);
        }
    }
}
