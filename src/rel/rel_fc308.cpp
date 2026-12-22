// REL unit .text 0xFC308..0xFCBC4: methods of the HUD place indicator
// (constructor in rel_fc1a4.cpp).
#include "rel/hud_place.h"

extern "C" u8 lbl_1_data_14DB0[]; // unit string table
extern "C" void* lbl_1_bss_12C5C;
extern "C" u8* lbl_1_bss_730;
extern "C" u8* lbl_1_bss_84C0;
extern "C" void* lbl_802422C8; // model class id
extern "C" const f32 lbl_1_rodata_15CB0; // 0.0f
extern "C" const f32 lbl_1_rodata_15CB8; // 1.0f
extern "C" const f32 lbl_1_rodata_15CC0; // -2pi
extern "C" const f32 lbl_1_rodata_15CC4; // 2pi

extern "C" void fn_1_EFDCC(HudPlace* self, const char* name, const char* value);
extern "C" void fn_1_ED0E8(HudWidget* text, Vec3* pos);
extern "C" void fn_1_ED1D4(HudWidget* text, f32* scale);
extern "C" void fn_1_EFE38(HudPlace* self, RefObj* font);
extern "C" void* fn_1_4EDC8(void* list, s32 index);
extern "C" const char* fn_1_9F9C(const char* dict, const char* key);
extern "C" u8 fn_8005A5AC(void* obj, void* classId);
extern "C" void fn_800A7450(void* matrix, f32 x, f32 y, f32 z);
extern "C" void fn_80112E94(RefObj* font, const char* name);
extern "C" RefObj* fn_80134B3C(void* heap);

struct Ref {
    RefObj* ptr;
    Ref() : ptr(0) {}
    Ref(const Ref& other) : ptr(other.ptr) {
        if (ptr)
            ptr->refCount++;
    }
    ~Ref() { release(); }
    void release() {
        if (ptr) {
            ptr->refCount--;
            if ((ptr->refCount & 0x7FFFFF) == 0)
                fn_800590E4(ptr);
        }
    }
    void create(void* heap) {
        release();
        ptr = fn_80134B3C(heap);
    }
};

struct FontTable {
    u8 pad[0x10];
    Ref font[1];
};

extern "C" Ref fn_1_FCAF0(FontTable* table, s32 index);

#define STR(off) (strings + (off))

extern "C" void fn_1_FC308(HudPlace* self, const char* name, const char* value) {
    const char* strings = (const char*)lbl_1_data_14DB0;
    f32 scale[2];

    fn_1_EFDCC(self, name, value);
    if (strcmp(name, STR(0xC8)) == 0) { // idlerotationspeed
        fn_1_EA52C(value, (Vec3*)self->speed);
    } else if (strcmp(name, STR(0xDC)) == 0) { // maxrotation
        fn_1_EA52C(value, (Vec3*)self->target);
    } else if (strcmp(name, STR(0xE8)) == 0) { // fastrmult
        fn_1_EA52C(value, (Vec3*)self->fast);
    } else if (strcmp(name, STR(0xF4)) == 0) { // lettersOffset
        fn_1_EA4AC(value, &self->lettersOffset);
    } else if (strcmp(name, STR(0x104)) == 0) { // lettersScale
        if (fn_1_EA444(value, scale))
            fn_1_ED1D4(self->text, scale);
    } else if (strcmp(name, STR(0x114)) == 0 || strcmp(name, STR(0x11C)) == 0 ||
               strcmp(name, STR(0x124)) == 0 || strcmp(name, STR(0x130)) == 0) {
        self->text->setProperty(name, value);
    }
}

struct Position : Vec3 {
    Position(f32 px, f32 py, f32 pz) {
        x = px;
        y = py;
        z = pz;
    }
};

extern "C" void fn_1_FC480(HudPlace* self) {
    Position pos(self->pos.x + self->lettersOffset.x, self->pos.y + self->lettersOffset.y,
                 self->pos.z + self->lettersOffset.z);
    fn_1_ED0E8(self->text, &pos);
}

static inline void showPlace(HudPlace* self, FontTable* table, const char* strings) {
    const char* key;

    {
        const Ref& font = fn_1_FCAF0(table, self->place);
        ((HudWidget*)self)->setFont(font.ptr);
    }
    switch (self->place) {
    case 0:
        key = STR(0x13C); // 1st
        break;
    case 1:
        key = STR(0x140);
        break;
    case 2:
        key = STR(0x144);
        break;
    default:
        key = STR(0x148);
        break;
    }
    fn_1_EDD8C(self->text, fn_1_9F9C(STR(0x14C), key)); // ldict.dct
}

// One rotation axis bounces between +target and -target.
static inline void bounce(HudPlace* self, s32 i) {
    if ((self->speed[i] < 0.0f) != (self->angle[i] >= self->target[i])) {
        if (self->spinning[i]) {
            if (lbl_1_rodata_15CB0 != self->speed[i] &&
                lbl_1_rodata_15CB0 != self->fast[i]) {
                self->target[i] -= self->speed[i] < lbl_1_rodata_15CB0
                                       ? lbl_1_rodata_15CC0
                                       : lbl_1_rodata_15CC4;
                self->speed[i] *= lbl_1_rodata_15CB8 / self->fast[i];
            }
            self->spinning[i] = 0;
        }
        self->angle[i] = self->target[i];
        self->speed[i] = -self->speed[i];
        self->target[i] = -self->target[i];
    }
}

extern "C" void fn_1_FC4D8(HudPlace* self) {
    const char* strings = (const char*)lbl_1_data_14DB0;
    u8* player = (u8*)fn_1_4EDC8(lbl_1_bss_12C5C, self->playerIndex);
    s32 frames = *(s32*)(*(u8**)(lbl_1_bss_84C0 + 4) + 8);

    if (player != 0) {
        u8* kart = *(u8**)(player + 8);
        FontTable* table = (FontTable*)lbl_1_bss_3B46C;
        s32 place;
        s32 i;
        void* model;

        if (self->place == -1) {
            self->place = *(s32*)(kart + 0x90) - 1;
            showPlace(self, table, strings);
        }
        place = *(s32*)(kart + 0x90) - 1;
        if (self->place == place) {
            self->angle[0] += self->speed[0] * frames;
            self->angle[1] += self->speed[1] * frames;
            self->angle[2] += self->speed[2] * frames;
            for (i = 0; i < 3; i++)
                bounce(self, i);
        } else {
            self->place = place;
            showPlace(self, table, strings);
            for (i = 0; i < 3; i++) {
                if (!self->spinning[i]) {
                    self->angle[i] += self->speed[i] * frames;
                    bounce(self, i);
                    // a place change starts one fast full turn
                    if (lbl_1_rodata_15CB0 != self->speed[i] &&
                        lbl_1_rodata_15CB0 != self->fast[i]) {
                        self->speed[i] *= self->fast[i];
                        self->target[i] += self->speed[i] < lbl_1_rodata_15CB0
                                               ? lbl_1_rodata_15CC0
                                               : lbl_1_rodata_15CC4;
                        self->spinning[i] = 1;
                    }
                } else {
                    self->angle[i] += self->speed[i] * frames;
                    bounce(self, i);
                }
            }
        }

        model = self->model;
        if (!(model != 0 && fn_8005A5AC(model, lbl_802422C8)))
            model = 0;
        fn_800A7450((u8*)model + 0x20, self->angle[0], self->angle[1], self->angle[2]);
    }
}

extern "C" Ref fn_1_FCAF0(FontTable* table, s32 index) {
    return table->font[index];
}

extern "C" void fn_1_FCB1C(HudPlace* self, const char* name) {
    Ref font;

    font.create(*(void**)(lbl_1_bss_730 + 0x70));
    fn_80112E94(font.ptr, name);
    fn_1_EFE38(self, font.ptr);
}
