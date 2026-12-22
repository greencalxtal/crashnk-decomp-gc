// REL unit .text 0xE937C..0xE9400: removes element i of a list.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

extern "C" void fn_1_E937C(HudList* list, int i) {
    hudRemove(list, i);
}
