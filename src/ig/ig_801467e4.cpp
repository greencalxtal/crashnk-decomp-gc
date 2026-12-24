// ig unit .text 0x801467E4-0x80146870
#include "ig/ig_event_dispatch.h"

extern "C" void fn_801467E4(IgDispatcher* self, void* unused, void* unused2, void* a) {
    IG_DISPATCH(self, v58(a, 1))
}
