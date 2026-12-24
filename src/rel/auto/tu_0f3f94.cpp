// main_rel unit .text 0xF3F94-0xF3FF0 (HUD): two saved counters as text.
#include "rel/hud_f1a7c.h"

extern "C" char lbl_1_data_144FC[];

extern "C" void fn_1_F3F94(void* self) {
    u8 buf[0x40];
    char* menu = (char*)lbl_1_bss_1ED2C;
    fn_1_13A2DC(buf, 0x32, lbl_1_data_144FC, S32AT(menu, 0x1AC), S32AT(menu, 0x1A8));
    fn_1_EDD8C(self, buf);
}
