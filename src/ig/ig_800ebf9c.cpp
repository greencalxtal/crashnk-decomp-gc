// Engine unit .text 0x800EBF9C..0x800EBFC4 (fn_800EBF9C): tests whether the list at +0x1C has any element.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct ListOwner {
    igU8 _00[0x1C];
    igContainer* list; // 0x1C
};

extern "C" igS32 fn_800EBF9C(ListOwner* self) {
    igS32 count = self->list ? self->list->_08 : 0;
    return count > 0;
}
