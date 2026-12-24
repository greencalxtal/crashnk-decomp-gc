// ig unit .text 0x80147130-0x8014728C
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80147130(IgDispatcher* self, void* unused, void* key) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v70(index, 0))
}

extern "C" void fn_80147200(IgDispatcher* self, void* unused, void* a) {
    IG_DISPATCH(self, v50(a, 1))
}
