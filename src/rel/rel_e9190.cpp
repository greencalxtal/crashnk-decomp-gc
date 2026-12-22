// REL unit .text 0xE9190..0xE91AC: count of the list at +0x1C.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

struct HudGroup {
    char pad[0x1C];     // 0x00
    HudList* list;      // 0x1C
};

extern "C" int fn_1_E9190(HudGroup* g) {
    if (g->list != 0) {
        return g->list->count;
    }
    return 0;
}
