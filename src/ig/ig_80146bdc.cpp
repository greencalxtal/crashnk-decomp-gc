// ig unit .text 0x80146BDC-0x80146CB4
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146BDC(IgDispatcher* self, void* unused, void* key, void* a) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v60(index, a, 1))
}
