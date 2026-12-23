#include "rel/hud_widget.h"

// REL unit .text 0xFDC1C..0xFDC88: fills the float limits and HUD
// constants of the shared HUD state block (lbl_1_bss_3F850).
extern "C" f32 __float_epsilon;
extern "C" f32 __float_max;
extern "C" f32 __float_min;
extern "C" u8 lbl_1_bss_3F850[];

extern "C" void fn_1_FDC1C(void) {
    *(f32*)(lbl_1_bss_3F850 + 0x25C) = __float_epsilon;
    *(f32*)(lbl_1_bss_3F850 + 0x260) = __float_max;
    *(f32*)(lbl_1_bss_3F850 + 0x264) = __float_min;
    *(f32*)(lbl_1_bss_3F850 + 0x5FC) = 50.0f;
    *(f32*)(lbl_1_bss_3F850 + 0x600) = 5.0f;
    *(f32*)(lbl_1_bss_3F850 + 0x604) = 0.0f;
}
