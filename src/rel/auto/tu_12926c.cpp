// main_rel unit .text 0x12926C-0x12AF6C: place and drive the rows of the post-race points table (label widget,
// scrolling racer list and its two arrows).
#include "rel/postrace_121024.h"

// The copy constructor keeps returns and assignments in float registers, as retail does.
struct V3 {
    f32 x, y, z;
    V3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    V3(const V3& o) : x(o.x), y(o.y), z(o.z) {}
    V3& operator=(const V3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

extern "C" {
f32 fn_80147CD8(void* font, void* text);
void* fn_1_F765C(void* a);
void fn_8011302C(void** out, void* list, s32 index);
void fn_1_120830(void* self, f32* v);
void* fn_1_120AB4(void* owner, f32* size);
void* fn_1_1240E4(void* self, f32* size, s32 idx);
void* fn_1_127674(void* owner, s32 a, s32 racer, void* data, void* layout, s32 c);
void fn_1_12B4A4(void* self, u8 flag);
s32 fn_1_1D4A1C(void* self, s32 index);
s32 fn_1_1D4A40(void* h);
void* fn_1_20900(void* pads, s32 player);
V3 fn_1_128DC4(char* self, s32 row, u8 off);
V3 fn_1_128E54(char* self, s32 row, u8 off);
V3 fn_1_129524(char* self, s32 row, u8 off);
V3 fn_1_129B84(char* self, s32 row, u8 off);

extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_53058;
extern char lbl_1_data_1778C[];
extern f32 lbl_1_rodata_1600C;
extern f32 lbl_1_rodata_16020;
extern f32 lbl_1_rodata_16024;
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_16030;
extern f32 lbl_1_rodata_1603C;
extern f32 lbl_1_rodata_1608C;
extern f32 lbl_1_rodata_16094;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160B4;
extern f32 lbl_1_rodata_1610C;
extern f32 lbl_1_rodata_1612C;
extern f32 lbl_1_rodata_16144;
extern f32 lbl_1_rodata_16148;
extern f32 lbl_1_rodata_1614C;
extern f32 lbl_1_rodata_16150;
extern f32 lbl_1_rodata_16154;
extern f32 lbl_1_rodata_16158;
extern f32 lbl_1_rodata_1615C;
extern f32 lbl_1_rodata_16160;
extern f32 lbl_1_rodata_16164;
extern f32 lbl_1_rodata_16168;
extern f32 lbl_1_rodata_1616C;
extern f32 lbl_1_rodata_16170;
extern f32 lbl_1_rodata_16174;
extern f32 lbl_1_rodata_16178;
extern f32 lbl_1_rodata_1617C;
extern f32 lbl_1_rodata_16180;
extern f32 lbl_1_rodata_16184;
extern f32 lbl_1_rodata_16188;
extern f32 lbl_1_rodata_1618C;
extern f32 lbl_1_rodata_16190;
extern f32 lbl_1_rodata_16194;
extern f32 lbl_1_rodata_16198;
}

typedef s32 (*FnPad)(void*, s32);

static inline V3 makeVec(f32 x, f32 y, f32 z) {
    return V3(x, y, z);
}

static inline f32 textWidth(char* str, s32 key, char* font) {
    void* text = fn_1_9F9C(str + 0x120, str + key);
    return fn_80147CD8(fn_1_F765C(font ? font : str + 0xBC), text);
}

struct Size {
    f32 w, h;
};

// Size of the widest of the headings shown above the table.
static inline Size headingSize(char* self) {
    char* str = lbl_1_data_16DB0;
    f32 a;
    f32 b;
    if (FLD(s32, lbl_1_bss_28B0, 0x184) == 0xF) {
        a = textWidth(str, 0x808, str + (FLD(s32, self, 0x18) > 2 ? 0x2C0 : 0x138));
        b = textWidth(str, 0x81C, str + (FLD(s32, self, 0x18) > 2 ? 0x2C0 : 0x138));
    } else {
        a = textWidth(str, 0x830, str + (FLD(s32, self, 0x18) > 2 ? 0x2C0 : 0x138));
        b = textWidth(str, 0x840, str + (FLD(s32, self, 0x18) > 2 ? 0x2C0 : 0x138));
    }
    Size s;
    s.w = lbl_1_rodata_160B4 + (a > b ? a : b);
    s.h = lbl_1_rodata_16150;
    return s;
}

extern "C" V3 fn_1_12926C(char* self, s32 row, u8 off) {
    V3 pos = fn_1_129524(self, row, off);
    Size s = headingSize(self);
    return makeVec(pos.x + lbl_1_rodata_16018, pos.y + lbl_1_rodata_16008 * s.h,
                   pos.z + lbl_1_rodata_16018);
}

extern "C" V3 fn_1_129490(char* self, s32 row, u8 off) {
    V3 pos = fn_1_129524(self, row, off);
    f32 dy = FLD(s32, self, 0x18) > 2 ? lbl_1_rodata_16154 : lbl_1_rodata_16158;
    return makeVec(pos.x + lbl_1_rodata_1610C, pos.y + dy, pos.z + lbl_1_rodata_16018);
}

// Racer counts 3 and 4 lay the rows out by camera slot.
static inline s32 remapRow(s32 row) {
    switch (FLD(s32, lbl_1_bss_28B0, 0x4C)) {
    case 2: break;
    case 3:
    case 4:
        switch (row) {
        case 1: row = 3; break;
        case 2: row = 1; break;
        case 3: row = 2; break;
        default: row = 0; break;
        }
        break;
    default: row = 0; break;
    }
    return row;
}

extern "C" V3 fn_1_129524(char* self, s32 row, u8 off) {
    f32 z = lbl_1_rodata_16018;
    V3 pos = makeVec(z, z, z);
    f32 base = z;
    f32 span = lbl_1_rodata_16040;
    switch (FLD(s32, self, 0x18)) {
    case 1:
        pos = off ? makeVec(lbl_1_rodata_1615C, lbl_1_rodata_16144, z)
                  : makeVec(lbl_1_rodata_16160, lbl_1_rodata_16144, z);
        break;
    case 2:
        switch (row) {
        case 0:
            pos = off ? makeVec(lbl_1_rodata_1615C, lbl_1_rodata_16028, z)
                      : makeVec(lbl_1_rodata_16160, lbl_1_rodata_16028, z);
            break;
        case 1:
            pos = off ? makeVec(lbl_1_rodata_1615C, lbl_1_rodata_16164, z)
                      : makeVec(lbl_1_rodata_16160, lbl_1_rodata_16164, z);
            break;
        }
        break;
    case 3:
    case 4:
        span = lbl_1_rodata_16048;
        switch (remapRow(row)) {
        case 0:
            pos = off ? makeVec(lbl_1_rodata_16144, lbl_1_rodata_16028, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16160, lbl_1_rodata_16028, lbl_1_rodata_16018);
            base = lbl_1_rodata_1600C;
            break;
        case 1:
            pos = off ? makeVec(lbl_1_rodata_16144, lbl_1_rodata_16164, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16160, lbl_1_rodata_16164, lbl_1_rodata_16018);
            base = lbl_1_rodata_1600C;
            break;
        case 2:
            pos = off ? makeVec(lbl_1_rodata_16020, lbl_1_rodata_16164, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16024, lbl_1_rodata_16164, lbl_1_rodata_16018);
            base = lbl_1_rodata_16168;
            break;
        case 3:
            pos = off ? makeVec(lbl_1_rodata_16020, lbl_1_rodata_16028, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16024, lbl_1_rodata_16028, lbl_1_rodata_16018);
            base = lbl_1_rodata_16168;
            break;
        }
        break;
    }
    // On screen: centre the heading inside the row's span.
    if (off) {
        Size s = headingSize(self);
        pos.x = lbl_1_rodata_16008 * (span - s.w) + base;
    }
    return pos;
}

extern "C" V3 fn_1_129B1C(char* self, s32 row, u8 off) {
    V3 pos = fn_1_129B84(self, row, off);
    return makeVec(pos.x + lbl_1_rodata_160B0, pos.y + lbl_1_rodata_160B0,
                   pos.z + lbl_1_rodata_16018);
}

extern "C" V3 fn_1_129B84(char* self, s32 row, u8 off) {
    f32 z = lbl_1_rodata_16018;
    V3 pos = makeVec(z, z, z);
    f32 base = z;
    f32 span = lbl_1_rodata_16040;
    switch (FLD(s32, self, 0x18)) {
    case 1:
        pos = off ? makeVec(lbl_1_rodata_1616C, lbl_1_rodata_16170, z)
                  : makeVec(lbl_1_rodata_16174, lbl_1_rodata_16170, z);
        break;
    case 2:
        switch (row) {
        case 0:
            pos = off ? makeVec(lbl_1_rodata_1616C, lbl_1_rodata_16178, z)
                      : makeVec(lbl_1_rodata_16174, lbl_1_rodata_16178, z);
            break;
        case 1:
            pos = off ? makeVec(lbl_1_rodata_1616C, lbl_1_rodata_1617C, z)
                      : makeVec(lbl_1_rodata_16174, lbl_1_rodata_1617C, z);
            break;
        }
        break;
    case 3:
    case 4:
        span = lbl_1_rodata_16048;
        switch (remapRow(row)) {
        case 0:
            pos = off ? makeVec(lbl_1_rodata_16180, lbl_1_rodata_16178, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16174, lbl_1_rodata_16178, lbl_1_rodata_16018);
            base = lbl_1_rodata_160B4;
            break;
        case 1:
            pos = off ? makeVec(lbl_1_rodata_16180, lbl_1_rodata_1617C, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_16174, lbl_1_rodata_1617C, lbl_1_rodata_16018);
            base = lbl_1_rodata_160B4;
            break;
        case 2:
            pos = off ? makeVec(lbl_1_rodata_16184, lbl_1_rodata_1617C, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_1603C, lbl_1_rodata_1617C, lbl_1_rodata_16018);
            base = lbl_1_rodata_16188;
            break;
        case 3:
            pos = off ? makeVec(lbl_1_rodata_16184, lbl_1_rodata_16178, lbl_1_rodata_16018)
                      : makeVec(lbl_1_rodata_1603C, lbl_1_rodata_16178, lbl_1_rodata_16018);
            base = lbl_1_rodata_16188;
            break;
        }
        break;
    }
    if (off) {
        Size s;
        s.w = lbl_1_rodata_16148;
        s.h = lbl_1_rodata_1614C;
        pos.x = lbl_1_rodata_16008 * (span - s.w) + base;
    }
    return pos;
}

static inline void setPos(void* widget, const V3& pos) {
    ((Node*)widget)->setPos(&pos);
}

static inline void slideTo(void* widget, const V3& to) {
    ((Node*)widget)->slideTo(0x9C4, lbl_1_rodata_16030, (const Vec3f*)&to);
}

static inline void update(void* widget, s32 arg) {
    VCALL(FnSetInt, widget, 0x18)(widget, arg);
}

// Gives every drawable (flag 4) under a widget's text node one colour.
static inline void paint(void* widget, const f32* color) {
    char* node = FLD(char*, FLD(void*, widget, 0x28), 8);
    s32 n = FLD(s32, FLD(void*, node, 0x20), 8);
    for (s32 i = 0; i < n; i++) {
        void* item = FLD(void*, FLD(void**, FLD(void*, node, 0x20), 0x10)[i], 0xC);
        u32* flags = VCALL(FnFlags, item, 0x58)(item);
        if (*flags & 4) {
            s32 count = FLD(s32, item, 0xC);
            for (s32 j = 0; j < count; j++) {
                VCALL(FnSetColor, item, 0x9C)(item, j, color);
            }
        }
    }
}

static inline void setColor(f32* c, f32 v, f32 a) {
    c[0] = v;
    c[1] = v;
    c[2] = v;
    c[3] = a;
}

// Racer list: entries at +0x38, count +0x58, visible +0x68, first visible +0x6C.
static inline void refreshList(char* w) {
    void* old = FLD(void*, FLD(void*, w, 0x28), 0x1C);
    for (s32 k = (old ? FLD(s32, old, 8) : 0) - 1; k >= 0; k--) {
        void* ref;
        fn_8011302C(&ref, FLD(void*, w, 0x28), k);
        release(ref);
    }
    for (s32 i = FLD(s32, w, 0x6C);
         i < FLD(s32, w, 0x58) && i < FLD(s32, w, 0x6C) + FLD(s32, w, 0x68); i++) {
        attach(FLD(void*, w, 0x28), FLD(void*, w, 0x38 + i * 4));
    }
    ((Node*)w)->setPos(w + 0x2C);
}

static inline char* newList(void* owner) {
    char* w = (char*)VCALL(FnAlloc, owner, 0x1C)(owner, 0x70);
    if (w) {
        initWidget(w, owner);
        FLD(void*, w, 4) = lbl_1_data_1778C;
        FLD(void*, w, 0x28) = 0;
        FLD(f32, w, 0x2C) = lbl_1_rodata_16018;
        FLD(f32, w, 0x30) = lbl_1_rodata_16018;
        FLD(f32, w, 0x34) = lbl_1_rodata_16018;
        FLD(s32, w, 0x58) = 0;
        FLD(f32, w, 0x5C) = lbl_1_rodata_16018;
        FLD(f32, w, 0x60) = lbl_1_rodata_1600C;
        FLD(f32, w, 0x64) = lbl_1_rodata_16018;
        FLD(s32, w, 0x68) = 3;
        FLD(s32, w, 0x6C) = 0;
        void* pool = FLD(void*, lbl_1_bss_730, 0x58);
        release(FLD(void*, w, 0x28));
        FLD(void*, w, 0x28) = fn_801134F8(pool);
    }
    return w;
}

static inline s32 padPressed(s32 player, s32 button) {
    void* pad = fn_1_20900(lbl_1_bss_7178, player);
    return VCALL(FnPad, pad, 0x34)(pad, button);
}

extern "C" void fn_1_129FB8(char* self) {
    if (FLD(s32, self, 0x18C) > 0) {
        return;
    }
    for (s32 i = 0; i < FLD(s32, self, 0x18); i++) {
        char* r = self + i * 0x54;
        if (FLD(void*, r, 0x30) == 0) {
            f32 size[2];
            size[0] = lbl_1_rodata_16148;
            size[1] = lbl_1_rodata_1614C;
            FLD(void*, r, 0x30) = fn_1_120AB4(FLD(void*, self, 0), size);
            f32 back[4];
            back[0] = lbl_1_rodata_1618C;
            back[1] = lbl_1_rodata_16190;
            back[2] = lbl_1_rodata_16194;
            back[3] = lbl_1_rodata_1608C;
            paint(FLD(void*, r, 0x30), back);
            f32 v[4];
            setColor(v, lbl_1_rodata_16018, lbl_1_rodata_16054);
            fn_1_120830(FLD(void*, r, 0x30), v);
            setPos(FLD(void*, r, 0x30), fn_1_129B84(self, i, 0));
            slideTo(FLD(void*, r, 0x30), fn_1_129B84(self, i, 1));
            attach(FLD(void*, self, 0xC), FLD(void*, r, 0x30));

            f32 upSize[2];
            upSize[0] = upSize[1] = lbl_1_rodata_16198;
            FLD(void*, r, 0x68) = fn_1_1240E4(FLD(void*, self, 0), upSize, 0);
            setPos(FLD(void*, r, 0x68), fn_1_128E54(self, i, 0));
            slideTo(FLD(void*, r, 0x68), fn_1_128E54(self, i, 1));
            char* up = FLD(char*, r, 0x68);
            f32 upColor[4];
            setColor(upColor, lbl_1_rodata_16054, lbl_1_rodata_16054);
            paint(up, upColor);
            FLD(u8, up, 0x50) = 1;
            attach(FLD(void*, self, 0xC), FLD(void*, r, 0x68));

            f32 downSize[2];
            downSize[0] = downSize[1] = lbl_1_rodata_16198;
            FLD(void*, r, 0x6C) = fn_1_1240E4(FLD(void*, self, 0), downSize, 3);
            setPos(FLD(void*, r, 0x6C), fn_1_128DC4(self, i, 0));
            slideTo(FLD(void*, r, 0x6C), fn_1_128DC4(self, i, 1));
            char* down = FLD(char*, r, 0x6C);
            f32 downColor[4];
            setColor(downColor, lbl_1_rodata_16054, lbl_1_rodata_16054);
            paint(down, downColor);
            FLD(u8, down, 0x50) = 1;
            attach(FLD(void*, self, 0xC), FLD(void*, r, 0x6C));
        }
        update(FLD(void*, r, 0x30), FLD(s32, self, 0x14));
        if (FLD(void*, r, 0x34) == 0) {
            FLD(char*, r, 0x34) = newList(FLD(void*, self, 0));
            char* w = FLD(char*, r, 0x34);
            if (FLD(s32, w, 0x68) != 2) {
                FLD(s32, w, 0x68) = 2;
                refreshList(w);
            }
            w = FLD(char*, r, 0x34);
            FLD(f32, w, 0x5C) = lbl_1_rodata_16018;
            FLD(f32, w, 0x60) = lbl_1_rodata_1612C;
            FLD(f32, w, 0x64) = lbl_1_rodata_16018;
            refreshList(w);
            setPos(FLD(void*, r, 0x34), fn_1_129B1C(self, i, 0));
            slideTo(FLD(void*, r, 0x34), fn_1_129B1C(self, i, 1));
            attach(FLD(void*, self, 0xC), FLD(void*, r, 0x34));

            for (s32 j = 0; j < fn_1_1D4A40(lbl_1_bss_53058); j++) {
                s32 idx = fn_1_1D4A1C(lbl_1_bss_53058, i);
                FLD(void*, r, 0x38 + j * 4) =
                    fn_1_127674(FLD(void*, self, 0), idx, j, FLD(void*, self, 8),
                                FLD(void*, self, 4), FLD(s32, self, 0x1E8));
                char* list = FLD(char*, r, 0x34);
                FLD(void*, list, 0x38 + FLD(s32, list, 0x58) * 4) = FLD(void*, r, 0x38 + j * 4);
                FLD(s32, list, 0x58)++;
                refreshList(list);
            }
        }
        for (s32 k = 0; k < 8; k++) {
            if (FLD(void*, r, 0x38 + k * 4)) {
                fn_1_12B4A4(FLD(void*, r, 0x38 + k * 4), FLD(u8, r, 0x2C));
            }
        }

        // Pad buttons 0xB / 0xC scroll the racer list.
        if (padPressed(i, 0xB) > 0) {
            char* w = FLD(char*, r, 0x34);
            if (FLD(s32, w, 0x6C) > 0) {
                FLD(s32, w, 0x6C)--;
                refreshList(w);
            }
        }
        if (padPressed(i, 0xC) > 0) {
            char* w = FLD(char*, r, 0x34);
            if (FLD(s32, w, 0x6C) + FLD(s32, w, 0x68) < FLD(s32, w, 0x58)) {
                FLD(s32, w, 0x6C)++;
                refreshList(w);
            }
        }
        update(FLD(void*, r, 0x34), FLD(s32, self, 0x14));

        char* up = FLD(char*, r, 0x68);
        u8 canUp = FLD(s32, FLD(void*, r, 0x34), 0x6C) > 0;
        f32 color[4];
        if (canUp) {
            setColor(color, lbl_1_rodata_16054, lbl_1_rodata_16054);
        } else {
            setColor(color, lbl_1_rodata_16094, lbl_1_rodata_16054);
        }
        paint(up, color);
        FLD(u8, up, 0x50) = canUp;

        char* w = FLD(char*, r, 0x34);
        char* down = FLD(char*, r, 0x6C);
        u8 canDown = FLD(s32, w, 0x6C) + FLD(s32, w, 0x68) < FLD(s32, w, 0x58);
        if (canDown) {
            setColor(color, lbl_1_rodata_16054, lbl_1_rodata_16054);
        } else {
            setColor(color, lbl_1_rodata_16094, lbl_1_rodata_16054);
        }
        paint(down, color);
        FLD(u8, down, 0x50) = canDown;

        update(FLD(void*, r, 0x68), FLD(s32, self, 0x14));
        update(FLD(void*, r, 0x6C), FLD(s32, self, 0x14));
    }
}
