// REL unit .text 0xED9DC..0xEDC8C: attribute setter of the HUD text element.
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define NULL 0

struct RefObj;

struct HudText {
    char pad0[0x8C];
    RefObj* font; // +0x8C
    u32 color0;
    u32 color1;
    char pad98[0xC];
    s32 align; // +0xA4
};

extern "C" char lbl_1_data_13A40[];          // attribute names
extern "C" const float lbl_1_rodata_15A34; // 255.0f

extern "C" int strcmp(const char* a, const char* b);
extern "C" void fn_1_ECF48(void* self, const char* name, const char* value);
extern "C" RefObj* fn_1_F765C(const char* name);
extern "C" u8 fn_1_EA59C(const char* value, float* rgba);
extern "C" void fn_1_EE03C(HudText* self, RefObj* obj);
extern "C" void fn_1_EDD8C(HudText* self, const char* text);
extern "C" void fn_1_EE140(HudText* self, u32* pair);

static inline u32 pack_color(const float* v) {
    float k = lbl_1_rodata_15A34;
    return ((u32)(s32)(k * v[3]) << 24) | ((u32)(s32)(k * v[2]) << 16) |
           ((u32)(s32)(k * v[1]) << 8) | (u32)(s32)(k * v[0]);
}

extern "C" void fn_1_ED9DC(HudText* self, const char* name, const char* value) {
    char* const str = lbl_1_data_13A40;
    fn_1_ECF48(self, name, value);
    if (strcmp(name, str + 0xBC) == 0) { // "font"
        RefObj* font = fn_1_F765C(value);
        if (font == NULL) {
            font = fn_1_F765C(str + 0xC4); // "Bane"
        }
        fn_1_EE03C(self, font);
    } else if (strcmp(name, str + 0xCC) == 0) { // "text"
        if (self->font == NULL) {
            RefObj* font = fn_1_F765C(str + 0xC4);
            fn_1_EE03C(self, font);
        }
        fn_1_EDD8C(self, value);
    } else if (strcmp(name, str + 0xD4) == 0) { // "startColor"
        u32 pair[2];
        float rgba[4];
        pair[0] = self->color0;
        pair[1] = self->color1;
        if (fn_1_EA59C(value, rgba)) {
            pair[0] = pack_color(rgba);
            fn_1_EE140(self, pair);
        }
    } else if (strcmp(name, str + 0xE0) == 0) { // "endColor"
        u32 pair[2];
        float rgba[4];
        pair[0] = self->color0;
        pair[1] = self->color1;
        if (fn_1_EA59C(value, rgba)) {
            pair[1] = pack_color(rgba);
            fn_1_EE140(self, pair);
        }
    } else if (strcmp(name, str + 0xEC) == 0) { // "align"
        if (strcmp(value, str + 0xF4) == 0) { // "left"
            self->align = 0;
        } else if (strcmp(value, str + 0xFC) == 0) { // "right"
            self->align = 1;
        } else if (strcmp(value, str + 0x104) == 0) { // "center"
            self->align = 2;
        }
    }
}
