// Engine unit .text 0x80052EE0..0x80052F8C: counts references of every
// element of the array a serialized slot points at.
#include "ig/ig_object.h"

extern "C" igMetaObject* lbl_80233850;
extern "C" igU8 fn_8005A5AC(void* field, void* value);
extern "C" igU32 fn_8004B34C(void* p);

extern "C" void fn_80052EE0(void* self, char* base) {
    if (*(igU8*)((char*)self + 0x42) && *(void**)((char*)self + 0x3C)) {
        if (fn_8005A5AC(*(void**)((char*)self + 0x3C), lbl_80233850)) {
            igObject** array =
                (igObject**)(base + *(igU32*)((char*)self + 8));
            igObject* p = *array;
            if (p) {
                igS32 n = (igS32)(fn_8004B34C(p) >> 2);
                for (igS32 i = 0; i < n; i++) {
                    igObject* e = ((igObject**)p)[i];
                    if (e)
                        e->addRef();
                }
            }
        }
    }
}
