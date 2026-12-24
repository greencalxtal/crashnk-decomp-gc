// ig unit .text 0x8014699C-0x80146A2C
#include "ig/ig_event_dispatch.h"

extern "C" void fn_8014699C(IgDispatcher* self, void* unused, void* a, void* b) {
    IG_DISPATCH(self, v74(a, b))
}
