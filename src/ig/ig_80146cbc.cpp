// ig unit .text 0x80146CBC-0x80146E78
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146CBC(IgDispatcher* self, void* unused, void* key, void* a) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v60(index, a, 0))
}

extern "C" void fn_80146D94(IgDispatcher* self, void* unused, void* key, void* a, float v) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v64(index, a, v))
}
