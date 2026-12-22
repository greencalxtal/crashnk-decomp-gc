// REL unit .text 0xE9350..0xE9364: element i of the list at +0x1C.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

struct HudGroup {
    char pad[0x1C];     // 0x00
    HudList* list;      // 0x1C
};

extern "C" HudObj* fn_1_E9350(HudGroup* g, int i) {
    return g->list->items[i];
}
