// main_rel unit .text 0xF3684-0xF3778 (HUD): trophy/medal label of a track.
#include "rel/hud_f1a7c.h"

extern "C" u8 fn_1_7FF2C(void* menu, s32 field, s32 index);
extern "C" void* fn_1_4C084(void* msg);
extern "C" char lbl_1_data_14350[];

extern "C" void fn_1_F3684(char* self) {
    char* data = lbl_1_data_14350;
    void* menu = lbl_1_bss_1ED2C;
    s32 track = S32AT(lbl_1_bss_28B0, 0x17C);
    if (fn_1_7FF2C(menu, track, 5)) {
        fn_1_EDD8C(self, fn_1_4C084(data + 0xC0));
    } else if (fn_1_7FF2C(menu, track, 4)) {
        fn_1_EDD8C(self, fn_1_4C084(data + 0xC0));
    } else if (fn_1_7FF2C(menu, track, 3)) {
        fn_1_EDD8C(self, fn_1_4C084(data + 0xD0));
    } else {
        fn_1_EDD8C(self, fn_1_4C084(data + 0xDC));
    }
}
