// ig unit .text 0x80146E80-0x80146F64
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146E80(IgDispatcher* self, void* unused, void* key, void* a, float v) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v6C(index, a, v))
}
