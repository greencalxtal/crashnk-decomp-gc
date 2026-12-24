// ig unit .text 0x80146F6C-0x80147050
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146F6C(IgDispatcher* self, void* unused, void* key, void* a, float v) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v68(index, a, v))
}
