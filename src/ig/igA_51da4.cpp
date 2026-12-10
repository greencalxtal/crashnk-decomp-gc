// Engine unit .text 0x80051DA4..0x80051EB4: collects the objects of a
// collection whose id is not repeated by an earlier slot into an output array.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80032774(igU32 id, igS32 arg);

extern "C" void fn_80051DA4(void* collection, igS32 arg, igU32* out, igS32 count) {
    igS32 i;
    igS32 j;
    igS32 found;
    igU32 id;
    for (i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt*)collection)->v0x008((void*)i);
        if (!object)
            continue;
        id = (igU32)((igObjectVt0*)object)->v0x134();
        if (!id)
            continue;
        found = 0;
        for (j = 0; j < i; j++) {
            void* other = ((igObjectVt*)collection)->v0x008((void*)j);
            if (other) {
                igU32 otherId = (igU32)((igObjectVt0*)other)->v0x134();
                if (otherId == id) {
                    found = 1;
                    break;
                }
            }
        }
        if (found || !id)
            continue;
        if (count <= 0)
            return;
        *out = id + 0x2424;
        out++;
        count--;
        fn_80032774(id, arg);
    }
}
