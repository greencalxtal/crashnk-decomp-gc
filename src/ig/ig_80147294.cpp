// ig unit .text 0x80147294-0x80147320
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80147294(IgDispatcher* self, void* unused, void* a) {
    IG_DISPATCH(self, v50(a, 0))
}
