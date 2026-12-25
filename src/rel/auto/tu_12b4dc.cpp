// main_rel unit .text 0x12B4DC-0x12CCF4
// Post-race results rows: per-player panels, place text and banners.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
};

struct Widget {
    void* pool;
    virtual void destroy(s32 flag);         // 0x08
    virtual void setPos(Vec3* pos);         // 0x0C
    virtual void v10();
    virtual void* node();                   // 0x14
    virtual void update(s32 time);          // 0x18
    virtual void moveTo(s32 ms, Vec3* pos, f32 rate); // 0x1C
};

typedef void* (*FnAlloc)(void*, s32);
typedef void* (*FnThisRet)(void*);
typedef void (*FnIdxBuf)(void*, s32, f32*);
typedef void (*FnAttach)(void*, s32, void*);

struct Pair {
    s32 count, value;
};

typedef Pair (*FnPress)(void*, s32);

extern "C" {
s32 fn_1_1159D4(s32 index, char* table);
void fn_1_119C44(void* self, void* a, void* b);
void* fn_1_11C7B0(void* owner, void* text, void* font);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void fn_1_120830(void* self, f32* color);
void* fn_1_120AB4(void* owner, f32* size);
void* fn_1_122CD8(void* owner, s32 arg, void* layout);
void* fn_1_1240E4(void* owner, f32* size, s32 idx);
Vec3 fn_1_1289E4(void* self, s32 index, s32 end);
Vec3 fn_1_128EDC(void* self, s32 index, s32 end);
Vec3 fn_1_12926C(void* self, s32 index, s32 end);
Vec3 fn_1_129490(void* self, s32 index, s32 end);
Vec3 fn_1_129524(void* self, s32 index, s32 end);
s32 fn_1_12FE18(s32 index);
s32 fn_1_1D4A1C(void* self, s32 index);
s32 fn_1_1D4A40(void* self);
s32 fn_1_1D4A4C(void* self, s32 index);
void fn_1_1E4284(void* a, char* text, s32 c, f32 d);
void* fn_1_20900(void* self, s32 index);
char* fn_1_9F9C(void* table, const char* name);
void* fn_1_E9C98(void* self, const char* name);
void* fn_1_F765C(void* font);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, s32 newCount);
void* fn_80134B3C(void* pool);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** out, void* list, s32 index);
f32 fn_80147CD8(void* font, const char* text);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3B46C;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_730;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_178AC[];
extern char lbl_1_data_17A2C[];
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16030;
extern f32 lbl_1_rodata_1603C;
extern f32 lbl_1_rodata_16048;
extern f32 lbl_1_rodata_1604C;
extern f32 lbl_1_rodata_16054;
extern f32 lbl_1_rodata_1608C;
extern f32 lbl_1_rodata_160B4;
extern f32 lbl_1_rodata_160E8;
extern f32 lbl_1_rodata_16128;
extern f32 lbl_1_rodata_16144;
extern f32 lbl_1_rodata_16150;
extern f32 lbl_1_rodata_1618C;
extern f32 lbl_1_rodata_16190;
extern f32 lbl_1_rodata_16194;
extern f32 lbl_1_rodata_16198;
extern f32 lbl_1_rodata_1619C;
extern f32 lbl_1_rodata_161A0;
extern f32 lbl_1_rodata_161A4;
extern f32 lbl_1_rodata_161A8;
extern f32 lbl_1_rodata_161AC;
}

// Screen slot of player `i` for the current game type.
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

// Drops one reference; frees when the low 23 bits of the count reach zero.
static inline void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Recolours every vertex of the geometry whose flags have bit 2 set.
static inline void tint(void* widget, f32* color) {
    void* model = FLD(void*, FLD(void*, widget, 0x28), 0x8);
    s32 n = FLD(s32, FLD(void*, model, 0x20), 0x8);
    for (s32 i = 0; i < n; i++) {
        void* arr = FLD(void*, FLD(void*, model, 0x20), 0x10);
        void* sub = FLD(void*, FLD(void*, arr, 4 * i), 0xC);
        void* flags = VCALL(FnThisRet, sub, 0x58)(sub);
        if (FLD(u32, flags, 0) & 0x4) {
            s32 cnt = FLD(s32, sub, 0xC);
            for (s32 j = 0; j < cnt; j++) {
                VCALL(FnIdxBuf, sub, 0x9C)(sub, j, color);
            }
        }
    }
}

static inline void removeChildren(void* node) {
    void* list = FLD(void*, node, 0x1C);
    s32 count = list != 0 ? FLD(s32, list, 0x8) : 0;
    for (s32 i = count - 1; i >= 0; i--) {
        void* old;
        fn_8011302C(&old, node, i);
        release(old);
    }
}

static inline void* rowFont(void* self) {
    char* names = lbl_1_data_16DB0;
    return FLD(s32, self, 0x18) > 2 ? names + 0x2C0 : names + 0x138;
}

static inline f32 textWidth(void* self, const char* key) {
    char* names = lbl_1_data_16DB0;
    void* font = rowFont(self);
    char* text = fn_1_9F9C(names + 0x120, key);
    return fn_80147CD8(fn_1_F765C(font != 0 ? font : names + 0xBC), text);
}

static inline char* rowText(u8 second) {
    char* names = lbl_1_data_16DB0;
    if (FLD(s32, lbl_1_bss_28B0, 0x184) == 0xF) {
        return fn_1_9F9C(names + 0x120, second ? names + 0x808 : names + 0x81C);
    }
    return fn_1_9F9C(names + 0x120, second ? names + 0x830 : names + 0x840);
}

// Replaces the string of a text widget and rebuilds its scene node.
static inline void setText(void* w, char* text) {
    char line[0x80];
    s32 n = 0;
    f32 widest = lbl_1_rodata_16018;
    for (char* p = text; *p != 0; p++) {
        if (*p == '\n') {
            line[n] = 0;
            f32 width = fn_80147CD8(FLD(void*, w, 0x74), line);
            if (width > widest) {
                widest = width;
            }
            n = 0;
        } else {
            line[n++] = *p;
        }
    }
    line[n] = 0;
    f32 width = fn_80147CD8(FLD(void*, w, 0x74), line);
    if (width > widest) {
        widest = width;
    }
    FLD(f32, w, 0x70) = widest;
    fn_1_1E4284(FLD(void*, w, 0x28), text, 0, lbl_1_rodata_16054);
    fn_8005BAB8(FLD(void*, FLD(void*, w, 0x2C), 0x20), 0);
    void* src = FLD(void*, FLD(void*, w, 0x28), 0x30);
    if (src != 0) {
        void* items = FLD(void*, src, 0x14);
        for (s32 i = 0; i < FLD(s32, items, 0x8); i++) {
            fn_8005B9F8(FLD(void*, FLD(void*, w, 0x2C), 0x20),
                        FLD(void**, items, 0x10)[i]);
        }
    }
    removeChildren(FLD(void*, w, 0x2C));
    fn_80112E94(FLD(void*, w, 0x2C), FLD(void*, FLD(void*, w, 0x28), 0x8));
}

// Zero-based place of player `id`, with tied team mates counted off.
static inline s32 placeOf(void* self, s32 id) {
    if (FLD(u32, lbl_1_bss_28B0, 0x18C) != 0) {
        s32 me = fn_1_1D4A4C(lbl_1_bss_53058, id);
        s32 own = FLD(s32, self, 0x1D0 + me * 4);
        s32 best = own;
        s32 ties = 0;
        for (s32 j = 0; j < 6; j++) {
            if (j != me && FLD(s32, self, 0x1B8 + me * 4) == FLD(s32, self, 0x1B8 + j * 4)) {
                if (FLD(s32, self, 0x1D0 + j * 4) > best) {
                    best = FLD(s32, self, 0x1D0 + j * 4);
                }
                ties++;
            }
        }
        return best == -1 ? own : best - ties;
    }
    s32 own = fn_1_12FE18(id);
    s32 team = fn_1_1159D4(id, FLD(char*, self, 0x8));
    s32 best = own;
    s32 ties = 0;
    for (s32 j = 0; j < fn_1_1D4A40(lbl_1_bss_53058); j++) {
        if (j != id && fn_1_1159D4(j, FLD(char*, self, 0x8)) == team) {
            s32 score = fn_1_12FE18(j);
            if (score > best) {
                best = score;
            }
            ties++;
        }
    }
    return best == -1 ? own : best - ties;
}

extern "C" Vec3 fn_1_12C318(void* self, s32 index, s32 unused, u8 flag);

extern "C" void fn_1_12B4DC(void* self, Vec3* pos) {
    Vec3 p;
    p.x = pos->x;
    p.y = pos->y;
    p.z = pos->z;
    for (s32 i = FLD(s32, self, 0x6C);
         i < FLD(s32, self, 0x58) && i < FLD(s32, self, 0x6C) + FLD(s32, self, 0x68); i++) {
        FLD(Widget*, self, 0x38 + i * 4)->setPos(&p);
        p.x += FLD(f32, self, 0x5C);
        p.y += FLD(f32, self, 0x60);
        p.z += FLD(f32, self, 0x64);
    }
    FLD(f32, self, 0x2C) = pos->x;
    FLD(f32, self, 0x30) = pos->y;
    FLD(f32, self, 0x34) = pos->z;
}

extern "C" void fn_1_12B5C0(void* self) {
    char* names = lbl_1_data_16DB0;
    if (FLD(s32, self, 0x18C) > 0) {
        return;
    }
    for (s32 i = 0; i < FLD(s32, self, 0x18); i++) {
        char* row = (char*)self + i * 0x54;
        Widget*& panel = FLD(Widget*, row, 0x24);
        Widget*& icon = FLD(Widget*, row, 0x60);
        Widget*& badge = FLD(Widget*, row, 0x64);
        Widget*& label = FLD(Widget*, row, 0x28);
        if (panel == 0) {
            f32 first;
            f32 second;
            if (FLD(s32, lbl_1_bss_28B0, 0x184) == 0xF) {
                first = textWidth(self, names + 0x808);
                second = textWidth(self, names + 0x81C);
            } else {
                first = textWidth(self, names + 0x830);
                second = textWidth(self, names + 0x840);
            }
            f32 size[2];
            size[0] = lbl_1_rodata_160B4 + (first > second ? first : second);
            size[1] = lbl_1_rodata_16150;
            panel = (Widget*)fn_1_120AB4(FLD(void*, self, 0), size);

            f32 back[4];
            back[0] = lbl_1_rodata_1618C;
            back[1] = lbl_1_rodata_16190;
            back[2] = lbl_1_rodata_16194;
            back[3] = lbl_1_rodata_1608C;
            tint(panel, back);

            f32 edge[4];
            edge[0] = lbl_1_rodata_16018;
            edge[1] = lbl_1_rodata_16018;
            edge[2] = lbl_1_rodata_16018;
            edge[3] = lbl_1_rodata_16054;
            fn_1_120830(panel, edge);

            Vec3 from = fn_1_129524(self, i, 0);
            panel->setPos(&from);
            Vec3 to = fn_1_129524(self, i, 1);
            panel->moveTo(0x9C4, &to, lbl_1_rodata_16030);
            fn_80112E94(FLD(void*, self, 0xC), panel->node());

            f32 iconSize[2];
            iconSize[0] = lbl_1_rodata_16198;
            iconSize[1] = lbl_1_rodata_16198;
            icon = (Widget*)fn_1_1240E4(FLD(void*, self, 0), iconSize, 1);
            Vec3 iconFrom = fn_1_12926C(self, i, 0);
            icon->setPos(&iconFrom);
            Vec3 iconTo = fn_1_12926C(self, i, 1);
            icon->moveTo(0x9C4, &iconTo, lbl_1_rodata_16030);
            f32 white[4];
            white[0] = lbl_1_rodata_16054;
            white[1] = lbl_1_rodata_16054;
            white[2] = lbl_1_rodata_16054;
            white[3] = lbl_1_rodata_16054;
            Widget* w = icon;
            tint(w, white);
            FLD(u8, w, 0x50) = 1;
            fn_80112E94(FLD(void*, self, 0xC), icon->node());

            f32 badgeSize[2];
            badgeSize[0] = lbl_1_rodata_16198;
            badgeSize[1] = lbl_1_rodata_16198;
            badge = (Widget*)fn_1_1240E4(FLD(void*, self, 0), badgeSize, 2);
            Vec3 badgeFrom = fn_1_128EDC(self, i, 0);
            badge->setPos(&badgeFrom);
            Vec3 badgeTo = fn_1_128EDC(self, i, 1);
            badge->moveTo(0x9C4, &badgeTo, lbl_1_rodata_16030);
            f32 white2[4];
            white2[0] = lbl_1_rodata_16054;
            white2[1] = lbl_1_rodata_16054;
            white2[2] = lbl_1_rodata_16054;
            white2[3] = lbl_1_rodata_16054;
            w = badge;
            tint(w, white2);
            FLD(u8, w, 0x50) = 1;
            fn_80112E94(FLD(void*, self, 0xC), badge->node());
        }

        panel->update(FLD(s32, self, 0x14));
        icon->update(FLD(s32, self, 0x14));
        badge->update(FLD(s32, self, 0x14));

        if (label == 0) {
            char* text = rowText(FLD(u8, row, 0x2C));
            label = (Widget*)fn_1_11C7B0(FLD(void*, self, 0), text, rowFont(self));
            Vec3 from = fn_1_129490(self, i, 0);
            label->setPos(&from);
            Vec3 to = fn_1_129490(self, i, 1);
            label->moveTo(0x9C4, &to, lbl_1_rodata_16030);
            fn_1_119C44(label, FLD(char*, self, 4) + 0xD0, FLD(char*, self, 4) + 0xC0);
            fn_80112E94(FLD(void*, self, 0xC), label->node());
        }

        // Either of the two buttons toggles the caption.
        void* pad = fn_1_20900(lbl_1_bss_7178, i);
        bool pressed = VCALL(FnPress, pad, 0x34)(pad, 0xD).count > 0;
        if (!pressed) {
            pad = fn_1_20900(lbl_1_bss_7178, i);
            pressed = VCALL(FnPress, pad, 0x34)(pad, 0xE).count > 0;
        }
        if (pressed) {
            FLD(u8, row, 0x2C) = !FLD(u8, row, 0x2C);
            char* text = rowText(FLD(u8, row, 0x2C));
            setText(label, text);
        }
        label->update(FLD(s32, self, 0x14));
    }
}

extern "C" void fn_1_12BFBC(void* self) {
    char* names = lbl_1_data_16DB0;
    if (FLD(s32, self, 0x18C) > 0) {
        return;
    }
    for (s32 i = 0; i < FLD(s32, self, 0x18); i++) {
        Widget*& w = FLD(Widget*, self, 0x20 + i * 0x54);
        if (w == 0) {
            s32 place = placeOf(self, fn_1_1D4A1C(lbl_1_bss_53058, i));
            char* text = place == 0 ? fn_1_9F9C(names + 0x120, names + 0x850)
                                    : fn_1_9F9C(names + 0x120, names + 0x860);
            w = (Widget*)fn_1_11C7B0(FLD(void*, self, 0), text, names + 0x138);
            if (FLD(s32, self, 0x18) > 2) {
                FLD(s32, w, 0x6C) = slotFor(i) + 2;
            } else {
                FLD(s32, w, 0x6C) = 1;
            }
            Vec3 from = fn_1_12C318(self, i, 1, 0);
            w->setPos(&from);
            fn_1_119C44(w, FLD(char*, self, 4) + 0xC0, FLD(char*, self, 4) + 0xD0);
            FLD(s32, w, 0x6C) = 0;
            Vec3 to = fn_1_12C318(self, i, 1, 1);
            w->moveTo(0x7D0, &to, lbl_1_rodata_160E8);
            fn_80112E94(FLD(void*, self, 0xC), w->node());
        }
        w->update(FLD(s32, self, 0x14));
    }
}

extern "C" Vec3 fn_1_12C318(void* self, s32 index, s32 unused, u8 flag) {
    switch (FLD(s32, self, 0x18)) {
    case 1:
    case 2:
        switch (index) {
        case 0:
            return flag ? Vec3(lbl_1_rodata_1619C, lbl_1_rodata_161A0, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161A4, lbl_1_rodata_161A0, lbl_1_rodata_16018);
        case 1:
            return flag ? Vec3(lbl_1_rodata_1619C, lbl_1_rodata_161A8, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161A4, lbl_1_rodata_161A8, lbl_1_rodata_16018);
        }
        // fall through
    case 3:
    case 4:
        switch (slotFor(index)) {
        case 0:
            return flag ? Vec3(lbl_1_rodata_1619C, lbl_1_rodata_161A0, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16128, lbl_1_rodata_161A0, lbl_1_rodata_16018);
        case 1:
            return flag ? Vec3(lbl_1_rodata_1619C, lbl_1_rodata_161A8, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16128, lbl_1_rodata_161A8, lbl_1_rodata_16018);
        case 2:
            return flag ? Vec3(lbl_1_rodata_1603C, lbl_1_rodata_161A8, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161AC, lbl_1_rodata_161A8, lbl_1_rodata_16018);
        case 3:
            return flag ? Vec3(lbl_1_rodata_1603C, lbl_1_rodata_161A0, lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161AC, lbl_1_rodata_161A0, lbl_1_rodata_16018);
        }
    }
    f32 d = lbl_1_rodata_16144 * (f32)index;
    return Vec3(d, d, lbl_1_rodata_16018);
}

extern "C" void fn_1_12C71C(void* self) {
    if (FLD(s32, self, 0x18C) > 0) {
        return;
    }
    for (s32 i = 0; i < FLD(s32, self, 0x18); i++) {
        Widget*& w = FLD(Widget*, self, 0x1C + i * 0x54);
        if (w == 0) {
            s32 place = placeOf(self, fn_1_1D4A1C(lbl_1_bss_53058, i));
            w = (Widget*)fn_1_122CD8(FLD(void*, self, 0), place + 1, 0);
            Vec3 from = fn_1_1289E4(self, i, 0);
            w->setPos(&from);
            Vec3 to = fn_1_1289E4(self, i, 1);
            w->moveTo(0xBB8, &to, lbl_1_rodata_16030);
            fn_80112E94(FLD(void*, self, 0xC), w->node());
        }
        w->update(FLD(s32, self, 0x14));
    }
}

extern "C" void fn_1_12C978(void* self) {
    char* names = lbl_1_data_16DB0;
    if (FLD(void*, self, 0x1F0) == 0 && FLD(s32, self, 0x18) > 1) {
        void* owner = FLD(void*, self, 0);
        void* m = VCALL(FnAlloc, owner, 0x1C)(owner, 0x38);
        if (m != 0) {
            FLD(void*, m, 0x00) = owner;
            FLD(void*, m, 0x04) = lbl_1_data_17A2C;
            FLD(s32, m, 0x08) = 0;
            FLD(f32, m, 0x0C) = lbl_1_rodata_16054;
            FLD(u8, m, 0x10) = 0;
            FLD(f32, m, 0x14) = lbl_1_rodata_16018;
            FLD(f32, m, 0x18) = lbl_1_rodata_16018;
            FLD(f32, m, 0x1C) = lbl_1_rodata_16018;
            FLD(s32, m, 0x20) = 0;
            FLD(u8, m, 0x24) = 0;
            FLD(void*, m, 0x04) = lbl_1_data_178AC;
            FLD(f32, m, 0x28) = lbl_1_rodata_16018;
            FLD(f32, m, 0x2C) = lbl_1_rodata_16018;
            FLD(f32, m, 0x30) = lbl_1_rodata_16018;
            FLD(void*, m, 0x34) = 0;
            void* pool = FLD(void*, lbl_1_bss_730, 0x58);
            release(FLD(void*, m, 0x34));
            FLD(void*, m, 0x34) = fn_80134B3C(pool);
        }
        FLD(void*, self, 0x1F0) = m;

        void* node = FLD(s32, self, 0x18) == 2 ? fn_1_E9C98(lbl_1_bss_3B46C, names + 0x870)
                                               : fn_1_E9C98(lbl_1_bss_3B46C, names + 0x888);
        void* widget = FLD(void*, self, 0x1F0);
        void* list = FLD(void*, FLD(void*, widget, 0x34), 0x1C);
        s32 count = list != 0 ? FLD(s32, list, 0x8) : 0;
        for (s32 i = count - 1; i >= 0; i--) {
            void* old;
            fn_8011302C(&old, FLD(void*, widget, 0x34), i);
            release(old);
        }
        fn_80112E94(FLD(void*, widget, 0x34), node);
        void* out = ((Widget*)FLD(void*, self, 0x1F0))->node();
        void* parent = FLD(void*, self, 0xC);
        VCALL(FnAttach, parent, 0x80)(parent, 0, out);
    }

    if (FLD(void*, self, 0x1F4) == 0 && FLD(s32, self, 0x18) == 3) {
        f32 size[2];
        size[0] = lbl_1_rodata_16048;
        size[1] = lbl_1_rodata_1604C;
        FLD(void*, self, 0x1F4) = fn_1_1207BC(FLD(void*, self, 0), size, names + 0xF0);
        Vec3 pos(lbl_1_rodata_16048, lbl_1_rodata_1604C, lbl_1_rodata_16018);
        ((Widget*)FLD(void*, self, 0x1F4))->setPos(&pos);

        f32 color[4];
        color[0] = lbl_1_rodata_16018;
        color[1] = lbl_1_rodata_16018;
        color[2] = lbl_1_rodata_16018;
        color[3] = lbl_1_rodata_16054;
        void* model = FLD(void*, FLD(void*, FLD(void*, self, 0x1F4), 0x28), 0x8);
        s32 n = FLD(s32, FLD(void*, model, 0x20), 0x8);
        for (s32 i = 0; i < n; i++) {
            void* arr = FLD(void*, FLD(void*, model, 0x20), 0x10);
            void* sub = FLD(void*, FLD(void*, arr, 4 * i), 0xC);
            void* flags = VCALL(FnThisRet, sub, 0x58)(sub);
            if (FLD(u32, flags, 0) & 0x4) {
                s32 cnt = FLD(s32, sub, 0xC);
                for (s32 j = 0; j < cnt; j++) {
                    VCALL(FnIdxBuf, sub, 0x9C)(sub, j, color);
                }
            }
        }

        void* out = ((Widget*)FLD(void*, self, 0x1F4))->node();
        void* parent = FLD(void*, self, 0xC);
        VCALL(FnAttach, parent, 0x80)(parent, 0, out);
    }
}
