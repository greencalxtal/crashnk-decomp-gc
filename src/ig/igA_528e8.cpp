// Engine unit .text 0x800528E8..0x800529C4: walks the object's element array
// and, for every non-null item, lets each element of the item's array
// finalise itself and then applies the two arguments to it (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_80233850;
igU8 fn_8005A5AC(void* a, void* b);
igU32 fn_8004B34C(void* item);
void fn_8005A394(void* o, void* a, void* b);
}

extern "C" void fn_800528E8(void* self, void* array, void* arg1, void* arg2) {
    if (!fn_8005A5AC(*(void**)((char*)self + 0x3C), lbl_80233850))
        return;
    igU32 offset = 0;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x4C); i++, offset += 4) {
        void* item = *(void**)((char*)array + *(igS32*)((char*)self + 8) + offset);
        if (item) {
            igS32 count = fn_8004B34C(item) >> 2;
            for (igS32 j = 0; j < count; j++) {
                void* o = *(void**)((char*)item + j * 4);
                if (o) {
                    ((igObjectVt0*)o)->v0x040();
                    fn_8005A394(*(void**)((char*)item + j * 4), arg1, arg2);
                }
            }
        }
    }
}
