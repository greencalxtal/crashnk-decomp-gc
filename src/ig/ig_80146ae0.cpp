// ig unit .text 0x80146AE0-0x80146BD4
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146AE0(IgDispatcher* self, void* unused, void* key, void* a, float x, float y) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v5C(index, a, x, y))
}
