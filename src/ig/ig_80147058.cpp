// ig unit .text 0x80147058-0x80147128
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80147058(IgDispatcher* self, void* unused, void* key) {
    int index = self->indexOf(key);
    IG_DISPATCH(self, v70(index, 1))
}
