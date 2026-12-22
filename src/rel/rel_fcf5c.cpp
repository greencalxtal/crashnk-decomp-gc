// REL unit .text 0xFCF5C..0xFD17C: property setter of the HUD icon column
// (constructor in rel_fcc48.cpp).
#include "rel/hud_icons.h"

extern "C" u8 lbl_1_data_14F40[]; // unit string table

extern "C" void fn_1_EA2F4(HudIcons* self, const char* name, const char* value);
extern "C" s32 sscanf(const char* str, const char* fmt, ...);

#define STR(off) (strings + (off))

extern "C" void fn_1_FCF5C(HudIcons* self, const char* name, const char* value) {
    const char* strings = (const char*)lbl_1_data_14F40;
    fn_1_EA2F4(self, name, value);
    if (strcmp(name, STR(0xE8)) == 0) { // pos
        fn_1_EA4AC(value, &self->pos);
    } else if (strcmp(name, STR(0xEC)) == 0) { // length
        fn_1_EA3EC(value, &self->length);
    } else if (strcmp(name, STR(0xF4)) == 0) { // numEntries
        s32 count;
        if (sscanf(value, STR(0xE4), &count) == 1 && count >= 0 && count <= 8)
            self->numEntries = count;
    } else if (strcmp(name, STR(0x100)) == 0) { // iconSize
        fn_1_EA444(value, self->iconSize);
    } else if (strcmp(name, STR(0x10C)) == 0) { // iconInterval
        fn_1_EA3EC(value, &self->iconInterval);
    } else if (strcmp(name, STR(0x11C)) == 0) { // horizontal
        s32 flag;
        if (sscanf(value, STR(0xE4), &flag) == 1)
            self->horizontal = flag == 1;
    } else if (strcmp(name, STR(0x128)) == 0) { // iconMoveTime
        fn_1_EA3EC(value, &self->iconMoveTime);
    } else if (strcmp(name, STR(0x138)) == 0) { // iconArcHeight
        fn_1_EA3EC(value, &self->iconArcHeight);
    } else if (strcmp(name, STR(0x148)) == 0) { // numberOffset
        fn_1_EA52C(value, &self->numberOffset);
    } else if (strcmp(name, STR(0x158)) == 0) { // font
        s32 i;
        for (i = 0; i < 8; i++)
            self->text[i]->setProperty(name, value);
    }
}
