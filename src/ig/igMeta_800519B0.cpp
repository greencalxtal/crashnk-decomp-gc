// Engine unit .text 0x800519B0..0x80051AA0: reports the first object of each
// id found in a collection.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_800326E4(igU32 id, igS32 arg);

extern "C" void fn_800519B0(void* collection, igS32 arg) {
    for (igS32 i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt*)collection)->v0x008((void*)i);
        if (!object)
            continue;
        igU32 id = (igU32)((igObjectVt0*)object)->v0x134();
        if (!id)
            continue;
        igS32 found = 0;
        for (igS32 j = 0; j < i; j++) {
            void* other = ((igObjectVt*)collection)->v0x008((void*)j);
            if (other && (igU32)((igObjectVt0*)other)->v0x134() == id) {
                found = 1;
                break;
            }
        }
        if (!found && id)
            fn_800326E4(id, arg);
    }
}
