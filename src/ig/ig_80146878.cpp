// ig unit .text 0x80146878-0x80146994
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80146878(IgDispatcher* self, void* unused, void* unused2, void* a) {
    IG_DISPATCH(self, v58(a, 0))
}

extern "C" void fn_80146904(IgDispatcher* self, void* unused, void* a, void* b) {
    IG_DISPATCH(self, v78(a, b))
}
