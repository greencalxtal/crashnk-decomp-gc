// REL unit .text 0xE9208..0xE928C: removes element i of the list at +0x20.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

struct HudOuter {
    char pad[0x20];     // 0x00
    HudList* list;      // 0x20
};

extern "C" void fn_1_E9208(HudOuter* o, int i) {
    HudList* list = o->list;
    hudRemove(list, i);
}
