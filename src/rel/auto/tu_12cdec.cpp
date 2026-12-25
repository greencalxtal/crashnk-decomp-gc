// REL unit .text 0x12CDEC-0x12EB0C: post-race leaderboard screen (state
// machine, per-row widgets and their slide positions). Offsets are from retail.
#include "rel/postrace_121024.h"

// Text/sprite widget; vtable pointer at +4.
struct Widget {
    void* owner;
    virtual void destroy(s32 flag);                        // 0x08
    virtual void setPos(const void* pos);                  // 0x0C
    virtual Vec3f* getPos();                               // 0x10
    virtual void* node();                                  // 0x14
    virtual void update(s32 time);                         // 0x18
    virtual void moveTo(s32 ms, const Vec3f* to, f32 rate); // 0x1C
};

typedef s32 (*FnGet)(void*);
typedef void (*FnAttachAt)(void*, s32, void*);

extern "C" {
void fn_1_1073C(void* self, s32 value);
void fn_1_10B60(void* obj);
void fn_1_121024(char* self);
void* fn_1_121334(void* owner, void* desc, void* arg);
void* fn_1_121DF8(void* owner);
void* fn_1_125184(void* owner, s32 index, void* data, void* layout);
void* fn_1_1207BC(void* owner, f32* size, char* name);
Vec3f fn_1_12EB0C(void* self, s32 index, s32 count, s32 len, u8 flag);
void fn_1_13D38(void* self, s32 mode);
u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
s32 fn_1_1D4A1C(void* self, s32 index);
s32 fn_1_1F28EC(s32 arg0);
void* fn_1_20900(void* self, s32 index);
void fn_8011318C(void* group, void* node);
void fn_8014E7E4(void* self, const f32* vec);
unsigned long strlen(const char*);

void fn_1_12D17C(char* self, s32 state);
void fn_1_12D5B8(char* self);
void fn_1_12D69C(char* self);
void fn_1_12E0E4(char* self, s32 index);
Vec3f fn_1_12E508(void* self, s32 index, s32 mode);

extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_7178;
extern char lbl_1_data_16EA0[];
extern char lbl_1_data_16F60[];
extern f32 lbl_1_rodata_1600C;
extern f32 lbl_1_rodata_1601C;
extern f32 lbl_1_rodata_16020;
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_1602C;
extern f32 lbl_1_rodata_16030;
extern f32 lbl_1_rodata_16034;
extern f32 lbl_1_rodata_16044;
extern f32 lbl_1_rodata_1604C;
extern f32 lbl_1_rodata_16058;
extern f32 lbl_1_rodata_160E8;
extern f32 lbl_1_rodata_16124;
extern f32 lbl_1_rodata_16138;
extern f32 lbl_1_rodata_1613C;
extern f32 lbl_1_rodata_16140;
extern f32 lbl_1_rodata_16144;
extern f32 lbl_1_rodata_16164;
extern f32 lbl_1_rodata_1618C;
extern f32 lbl_1_rodata_161B0;
extern f32 lbl_1_rodata_161B4;
extern f32 lbl_1_rodata_161B8;
extern f32 lbl_1_rodata_161BC;
extern f32 lbl_1_rodata_161C0;
}

static inline Vec3f vec3(f32 x, f32 y, f32 z) {
    Vec3f v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

// Still sliding or waiting to start.
static inline int busy(void* w) {
    return FLD(u8, w, 0x10) != 0 || FLD(s32, w, 8) > 0;
}

// True when none of the eight racer widgets at +0x98 is busy.
static inline u8 carsIdle(char* self) {
    for (s32 i = 0; i < 8; i++) {
        void* w = FLD(void*, self, 0x98 + i * 4);
        if (w && busy(w)) {
            return 0;
        }
    }
    return 1;
}

static inline s32 racerValue(s32 i) {
    void* racer = fn_1_20900(lbl_1_bss_7178, i);
    return VCALL(FnGet, racer, 0x34)(racer);
}

// Screen slot of row `i` for the current game type.
static inline s32 slotFor(s32 i) {
    switch (FLD(s32, lbl_1_bss_28B0, 0x4C)) {
    case 2:
        return i;
    case 3:
    case 4:
        switch (i) {
        case 0:
            return 0;
        case 1:
            return 3;
        case 2:
            return 1;
        case 3:
            return 2;
        default:
            return 0;
        }
    default:
        return 0;
    }
}

// Shows the banner at +0xD4 once every racer widget has settled; true when it
// has finished its own slide.
static inline int bannerDone(char* self) {
    void* banner = FLD(void*, self, 0xD4);
    if (carsIdle(self) && !FLD(u8, banner, 0x48)) {
        FLD(u8, banner, 0x48) = 1;
        Vec3f to = vec3(lbl_1_rodata_16018, lbl_1_rodata_16020, lbl_1_rodata_16018);
        ((Widget*)FLD(void*, self, 0xD4))->moveTo(0x32, &to, lbl_1_rodata_161B0);
    }
    banner = FLD(void*, self, 0xD4);
    return banner && FLD(u8, banner, 0x48) && !busy(banner);
}

extern "C" void fn_1_12CDEC(char* self) {
    if (!FLD(u8, self, 0xCC) || FLD(s32, self, 0x94) < 1) {
        return;
    }
    if (FLD(Widget*, self, 0xD0)) {
        FLD(Widget*, self, 0xD0)->update(FLD(s32, self, 0xC0));
    }
    if (FLD(Widget*, self, 0xD4)) {
        FLD(Widget*, self, 0xD4)->update(FLD(s32, self, 0xC0));
    }
    s32 state = FLD(s32, self, 0x94);
    if (state == 4) {
        return;
    }
    if (state == 3) {
        if (bannerDone(self)) {
            for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
                if (racerValue(i) > 0) {
                    fn_1_1A2EDC(0, 1, 1);
                    fn_1_12D17C(self, 4);
                }
            }
        }
    } else if (state == 2) {
        if (bannerDone(self)) {
            for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
                if (racerValue(i) > 0) {
                    fn_1_12D17C(self, 3);
                }
            }
        }
    } else if (carsIdle(self)) {
        fn_1_12D17C(self, 2);
    }
}

// Entry of a racer widget's slide table (+0x4C).
struct CarSlide {
    s32 delay;
    f32 speed;
    Vec3f offset;
};

extern "C" void fn_1_12D17C(char* self, s32 state) {
    switch (state) {
    case 1:
        fn_1_12D69C(self);
        fn_1_12D5B8(self);
        for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
            char* row = self + i * 0x20;
            FLD(u8, row, 0x28) = 0;
            f32 color[4];
            color[0] = lbl_1_rodata_16018;
            color[1] = lbl_1_rodata_16018;
            color[2] = lbl_1_rodata_16018;
            color[3] = lbl_1_rodata_16018;
            tint(FLD(void*, row, 0x24), color, color);
        }
        break;
    case 2:
        for (s32 i = 0; i < 8; i++) {
            Widget* w = FLD(Widget*, self, 0x98 + i * 4);
            if (!w) {
                continue;
            }
            s32 column;
            CarSlide* slide;
            if (i < 4) {
                column = i;
                slide = (CarSlide*)(FLD(char*, w, 0x4C) + 0x390);
            } else {
                column = i - 4;
                slide = (CarSlide*)(FLD(char*, w, 0x4C) + 0x3A4);
            }
            Vec3f to = *w->getPos();
            to.x += slide->offset.x;
            to.y += slide->offset.y;
            to.z += slide->offset.z;
            to.x += (f32)column * FLD(f32, FLD(char*, w, 0x4C), 0x3D0);
            w->moveTo(slide->delay, &to, slide->speed);
            FLD(u8, w, 0x5C) = 1;
        }
        break;
    case 3:
        for (s32 i = 0; i < 8; i++) {
            Widget* w = FLD(Widget*, self, 0x98 + i * 4);
            if (!w) {
                continue;
            }
            FLD(Vec3f, w, 0x64) = *w->getPos();
            Vec3f to = *w->getPos();
            to.x = i < 4 ? lbl_1_rodata_1602C : lbl_1_rodata_16034;
            w->moveTo(0x64, &to, lbl_1_rodata_16030);
            FLD(u8, w, 0x5D) = 1;
        }
        if (FLD(char*, self, 0xD0)) {
            fn_1_121024(FLD(char*, self, 0xD0));
        }
        {
            Widget* banner = FLD(Widget*, self, 0xD4);
            if (banner) {
                if (busy(banner)) {
                    banner->setPos((char*)banner + 0x14);
                    FLD(u8, banner, 0x10) = 0;
                    FLD(s32, banner, 8) = 0;
                }
                FLD(u8, FLD(void*, self, 0xD4), 0x48) = 0;
                Vec3f to = vec3(lbl_1_rodata_161B4, lbl_1_rodata_16020, lbl_1_rodata_16018);
                FLD(Widget*, self, 0xD4)->moveTo(0x1F4, &to, lbl_1_rodata_161B0);
                FLD(s32, self, 0xDC) = 0;
            }
        }
        break;
    }
    FLD(s32, self, 0x94) = state;
}

extern "C" void fn_1_12D5B8(char* self) {
    if (!FLD(u8, self, 0xCC)) {
        return;
    }
    FLD(void*, self, 0xD0) =
        fn_1_121334(FLD(void*, self, 0), FLD(void*, self, 8), FLD(void*, self, 4));
    attach(FLD(void*, self, 0xB8), FLD(void*, self, 0xD0));
    FLD(void*, self, 0xD4) = fn_1_121DF8(FLD(void*, self, 0));
    FLD(u8, FLD(void*, self, 0xD4), 0x48) = 0;
    Vec3f from = vec3(lbl_1_rodata_16034, lbl_1_rodata_16020, lbl_1_rodata_16018);
    FLD(Widget*, self, 0xD4)->setPos(&from);
    attach(FLD(void*, self, 0xB8), FLD(void*, self, 0xD4));
}

extern "C" void fn_1_12D69C(char* self) {
    for (s32 i = 0; i < 8; i++) {
        char name[0x40];
        fn_1_13A2DC(name, 0x40, lbl_1_data_16F60, i + 1);
        if (*(char*)fn_1_4B4AC(name, 0) != 0) {
            FLD(void*, self, 0x98 + i * 4) = fn_1_125184(FLD(void*, self, 0), i,
                                                         FLD(void*, self, 8), FLD(void*, self, 4));
            attach(FLD(void*, self, 0xB8), FLD(void*, self, 0x98 + i * 4));
        }
    }
}

extern "C" void fn_1_12D758(char* self) {
    char* data = lbl_1_data_16DB0;
    if (FLD(s32, self, 0x94) < 1 || FLD(u8, self, 0xCC)) {
        return;
    }
    if (!FLD(void*, self, 0xC8)) {
        char* key = 0;
        u32 type = FLD(u32, lbl_1_bss_28B0, 0x17C);
        if (type >= 2 && type <= 13) {
            key = data + 0x458 + (type - 2) * 0x10;
        } else if (type == 20) {
            key = data + 0x518;
        }
        char* text = (char*)fn_1_9F9C(data + 0x120, key);
        void* w = fn_1_11C7B0(FLD(void*, self, 0), text, data + 0x138);
        FLD(void*, self, 0xC8) = w;
        FLD(s32, w, 0x6C) = 1;
        Vec3f from = vec3(lbl_1_rodata_16034, lbl_1_rodata_16124, lbl_1_rodata_16018);
        placeText(FLD(void*, self, 0xC8), &from);
        f32 x = lbl_1_rodata_16008 *
                (lbl_1_rodata_16040 - lbl_1_rodata_1600C * (f32)(s32)strlen(text));
        Vec3f to = vec3(x + lbl_1_rodata_16018, lbl_1_rodata_16124, lbl_1_rodata_16018);
        FLD(Widget*, self, 0xC8)->moveTo(0x1F4, &to, lbl_1_rodata_16034);
        char* lay = FLD(char*, self, 4);
        fn_1_119C44(FLD(void*, self, 0xC8), lay + 0xC0, lay + 0xD0);
        attach(FLD(void*, self, 0xB8), FLD(void*, self, 0xC8));
    }
    FLD(Widget*, self, 0xC8)->update(FLD(s32, self, 0xC0));

    if (!FLD(void*, self, 0xC4)) {
        char* text = (char*)fn_1_9F9C(data + 0x120, data + 0x8A0);
        void* w = fn_1_11C7B0(FLD(void*, self, 0), text, data + 0x138);
        FLD(void*, self, 0xC4) = w;
        FLD(s32, w, 0x6C) = 1;
        Vec3f from = vec3(lbl_1_rodata_16034, lbl_1_rodata_16028, lbl_1_rodata_16018);
        placeText(FLD(void*, self, 0xC4), &from);
        f32 x = lbl_1_rodata_16008 *
                (lbl_1_rodata_16040 - lbl_1_rodata_1600C * (f32)(s32)strlen(text));
        Vec3f to = vec3(x + lbl_1_rodata_16018, lbl_1_rodata_16028, lbl_1_rodata_16018);
        FLD(Widget*, self, 0xC4)->moveTo(1, &to, lbl_1_rodata_160E8);
        char* lay = FLD(char*, self, 4);
        fn_1_119C44(FLD(void*, self, 0xC4), lay + 0xC0, lay + 0xD0);
        attach(FLD(void*, self, 0xB8), FLD(void*, self, 0xC4));
    }
    FLD(Widget*, self, 0xC4)->update(FLD(s32, self, 0xC0));
}

extern "C" void fn_1_12DB14(char* self) {
    for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
        char* row = self + i * 0x20;
        if (!FLD(void*, row, 0x24)) {
            f32 size[2];
            size[0] = lbl_1_rodata_16018;
            size[1] = lbl_1_rodata_16018;
            FLD(void*, row, 0x24) = fn_1_1207BC(FLD(void*, self, 0), size, lbl_1_data_16EA0);
            f32 color[4];
            color[0] = lbl_1_rodata_16018;
            color[1] = lbl_1_rodata_16018;
            color[2] = lbl_1_rodata_16018;
            color[3] = lbl_1_rodata_16018;
            tint(FLD(void*, row, 0x24), color, color);
            void* node = FLD(Widget*, row, 0x24)->node();
            void* group = FLD(void*, self, 0xB8);
            VCALL(FnAttachAt, group, 0x80)(group, 0, node);
        }
        if (FLD(u8, row, 0x28)) {
            f32 step = lbl_1_rodata_16058 * (f32)FLD(s32, self, 0xC0);
            FLD(f32, row, 0x2C) = lbl_1_rodata_1618C * step + FLD(f32, row, 0x2C);
            if (FLD(f32, row, 0x2C) > lbl_1_rodata_161B8) {
                FLD(f32, row, 0x2C) = lbl_1_rodata_161B8;
                FLD(u8, row, 0x28) = 0;
            }
            f32 color[4];
            color[3] = FLD(f32, row, 0x2C);
            color[0] = lbl_1_rodata_16018;
            color[1] = lbl_1_rodata_16018;
            color[2] = lbl_1_rodata_16018;
            tint(FLD(void*, row, 0x24), color, color);
        }
        FLD(Widget*, row, 0x24)->update(FLD(s32, self, 0xC0));
    }
}

// Height that centres the banner at +0xC vertically.
static inline f32 bannerY(void* banner) {
    void* info = FLD(void*, FLD(void*, banner, 0x38), 0x74);
    return lbl_1_rodata_16008 * (lbl_1_rodata_16044 - FLD(f32, info, 0xC));
}

extern "C" void fn_1_12DDB4(char* self) {
    s32 shown = 0;
    if (!FLD(void*, self, 0xC)) {
        FLD(void*, self, 0xC) = fn_1_121DF8(FLD(void*, self, 0));
        Vec3f pos = vec3(lbl_1_rodata_16034, bannerY(FLD(void*, self, 0xC)), lbl_1_rodata_16018);
        FLD(Widget*, self, 0xC)->setPos(&pos);
        FLD(u8, FLD(void*, self, 0xC), 0x48) = 1;
        FLD(Widget*, self, 0xC)->moveTo(0x9C4, &pos, lbl_1_rodata_16034);
        attach(FLD(void*, self, 0xB8), FLD(void*, self, 0xC));
    }
    FLD(Widget*, self, 0xC)->update(FLD(s32, self, 0xC0));

    u8 started = 0;
    for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
        char* row = self + i * 0x20;
        if (!FLD(u8, row, 0x20) && !busy(FLD(void*, self, 0xC)) && racerValue(i) > 0) {
            fn_1_12E0E4(self, i);
            started = 1;
        }
        if (FLD(u8, row, 0x20)) {
            shown++;
        }
        if (shown == FLD(s32, self, 0x90) && FLD(s32, self, 0x94) == 0) {
            if (started) {
                void* banner = FLD(void*, self, 0xC);
                Vec3f to = vec3(lbl_1_rodata_1601C, bannerY(banner), lbl_1_rodata_16018);
                FLD(u8, banner, 0x48) = 0;
                FLD(Widget*, self, 0xC)->moveTo(0x1F4, &to, lbl_1_rodata_16030);
            } else if (!busy(FLD(void*, self, 0xC))) {
                fn_1_12D17C(self, 1);
                fn_1_1A2EDC(0, 1, 1);
                fn_1_10B60(lbl_1_bss_4604);
                fn_1_1073C(lbl_1_bss_4604, 1);
                fn_1_1F28EC(1);
                fn_1_13D38(lbl_1_bss_4AD4, 1);
                if (FLD(Widget*, self, 0xD8)) {
                    void* node = FLD(Widget*, self, 0xD8)->node();
                    fn_8011318C(FLD(void*, self, 0xB8), node);
                }
                if (FLD(Widget*, self, 0xE0)) {
                    void* node = FLD(Widget*, self, 0xE0)->node();
                    fn_8011318C(FLD(void*, self, 0xB8), node);
                }
            }
        }
    }
}

// Brings row `index` on screen.
extern "C" void fn_1_12E0E4(char* self, s32 index) {
    char* row = self + index * 0x20;
    FLD(u8, row, 0x20) = 1;
    if (FLD(void*, row, 0x14)) {
        s32 count = FLD(s32, self, 0x90);
        s32 slot = slotFor(index);
        f32 y = (slot == 0 || slot == 3) ? lbl_1_rodata_16028 : lbl_1_rodata_16164;
        f32 x = (slot == 2 || slot == 3 || count <= 2) ? lbl_1_rodata_16034 : lbl_1_rodata_161BC;
        Vec3f to = vec3(x, y, lbl_1_rodata_16018);
        FLD(Widget*, row, 0x14)->moveTo(0x1F4, &to, lbl_1_rodata_16030);
    }

    f32 scale[2];
    switch (FLD(s32, self, 0x90)) {
    case 2:
        scale[0] = lbl_1_rodata_16040;
        scale[1] = lbl_1_rodata_1604C;
        break;
    case 3:
    case 4:
        scale[0] = lbl_1_rodata_16048;
        scale[1] = lbl_1_rodata_1604C;
        break;
    default:
        scale[0] = lbl_1_rodata_16040;
        scale[1] = lbl_1_rodata_16044;
        break;
    }
    char* item = FLD(char*, row, 0x24);
    FLD(f32, item, 0x40) = scale[0];
    FLD(f32, item, 0x44) = scale[1];
    fn_8014E7E4(FLD(void*, item, 0x28), scale);
    Vec3f pos = FLD(Vec3f, item, 0x30);
    FLD(f32, item, 0x30) = lbl_1_rodata_16018;
    FLD(f32, item, 0x34) = lbl_1_rodata_16018;
    FLD(f32, item, 0x38) = lbl_1_rodata_16018;
    ((Widget*)item)->setPos(&pos);

    Vec3f offset;
    switch (slotFor(index)) {
    case 1:
        offset = vec3(lbl_1_rodata_16018, lbl_1_rodata_1604C, lbl_1_rodata_16018);
        break;
    case 2:
        offset = vec3(lbl_1_rodata_16048, lbl_1_rodata_1604C, lbl_1_rodata_16018);
        break;
    case 3:
        offset = vec3(lbl_1_rodata_16048, lbl_1_rodata_16018, lbl_1_rodata_16018);
        break;
    default:
        offset = vec3(lbl_1_rodata_16018, lbl_1_rodata_16018, lbl_1_rodata_16018);
        break;
    }
    FLD(Widget*, row, 0x24)->setPos(&offset);
    FLD(u8, self + index * 0x20, 0x28) = 1;

    Vec3f target = fn_1_12E508(self, index, 2);
    FLD(Widget*, row, 0x10)->moveTo(0x1F4, &target, lbl_1_rodata_16030);
}

// Screen position of row `index`'s label; `mode` 0 and 2 are on screen.
extern "C" Vec3f fn_1_12E508(void* self, s32 index, s32 mode) {
    s32 count = FLD(s32, self, 0x90);
    if (count >= 2 && count < 5) {
        s32 slot = slotFor(index);
        if (slot >= 0 && slot < 4) {
            f32 y = (slot == 0 || slot == 3) ? lbl_1_rodata_1613C : lbl_1_rodata_16138;
            f32 x;
            if (mode == 0 || mode == 2) {
                x = slot < 2 ? lbl_1_rodata_1602C : lbl_1_rodata_16034;
            } else {
                x = slot < 2 ? lbl_1_rodata_16124 : lbl_1_rodata_16140;
            }
            return vec3(x, y, lbl_1_rodata_16018);
        }
    }
    f32 d = lbl_1_rodata_16144 * (f32)index;
    return vec3(d, d, lbl_1_rodata_16018);
}

extern "C" void fn_1_12E8B8(char* self) {
    char* data = lbl_1_data_16DB0;
    s32 player = fn_1_4B37C(data + 0x860, 0);
    for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
        s32 off = 0x18 + i * 0x20;
        if (!FLD(void*, self, off)) {
            char* text;
            if (player == fn_1_1D4A1C(lbl_1_bss_53058, i)) {
                text = (char*)fn_1_9F9C(data + 0x120, data + 0x900);
            } else {
                text = (char*)fn_1_9F9C(data + 0x120, data + 0x910);
            }
            FLD(void*, self, off) = fn_1_11C7B0(FLD(void*, self, 0), text, data + 0x138);
            if (FLD(s32, self, 0x90) > 2) {
                s32 slot = slotFor(i);
                FLD(s32, FLD(void*, self, off), 0x6C) = slot + 2;
            } else {
                FLD(s32, FLD(void*, self, off), 0x6C) = 1;
            }
            Vec3f from = fn_1_12EB0C(self, i, FLD(s32, self, 0x90), strlen(text), 0);
            FLD(Widget*, self, off)->setPos(&from);
            FLD(s32, FLD(void*, self, off), 0x6C) = 0;
            char* lay = FLD(char*, self, 4);
            fn_1_119C44(FLD(void*, self, off), lay + 0xC0, lay + 0xD0);
            Vec3f to = fn_1_12EB0C(self, i, FLD(s32, self, 0x90), strlen(text), 1);
            FLD(Widget*, self, off)->moveTo(0x5DC, &to, lbl_1_rodata_161C0);
            attach(FLD(void*, self, 0xB8), FLD(void*, self, off));
        }
        FLD(Widget*, self, off)->update(FLD(s32, self, 0xC0));
    }
}
