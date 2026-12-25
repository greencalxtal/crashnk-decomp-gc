// main_rel unit .text 0x128784-0x12926C: slides one player's result widgets to
// their places and computes some of those places.
#include "rel/postrace_121024.h"

extern "C" {
Vec3f fn_1_12926C(char* self, s32 i, bool flag);
Vec3f fn_1_129490(char* self, s32 i, bool flag);
Vec3f fn_1_129524(char* self, s32 i, bool flag);
Vec3f fn_1_129B1C(char* self, s32 i, bool flag);
Vec3f fn_1_129B84(char* self, s32 i, bool flag);
Vec3f fn_1_1289E4(char* self, s32 i, s32 state);
Vec3f fn_1_128DC4(char* self, s32 i, bool flag);
Vec3f fn_1_128E54(char* self, s32 i, bool flag);
Vec3f fn_1_128EDC(char* self, s32 i, bool flag);
void* fn_1_F765C(void* name);
f32 fn_80147CD8(void* font, void* text);

extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_1602C;
extern f32 lbl_1_rodata_16034;
extern f32 lbl_1_rodata_160B4;
extern f32 lbl_1_rodata_160E8;
extern f32 lbl_1_rodata_16124;
extern f32 lbl_1_rodata_16138;
extern f32 lbl_1_rodata_1613C;
extern f32 lbl_1_rodata_16140;
extern f32 lbl_1_rodata_16144;
extern f32 lbl_1_rodata_16148;
extern f32 lbl_1_rodata_1614C;
extern f32 lbl_1_rodata_16150;
}

static inline void slideOut(char* self, s32 i, s32 off, const Vec3f& to) {
    ((Node*)FLD(void*, self + i * 0x54, off))->slideTo(100, lbl_1_rodata_160E8, &to);
}

extern "C" void fn_1_128784(char* self, s32 i) {
    FLD(u8, self + i * 0x54, 0x58) = 1;
    slideOut(self, i, 0x30, fn_1_129B84(self, i, false));
    slideOut(self, i, 0x34, fn_1_129B1C(self, i, false));
    slideOut(self, i, 0x24, fn_1_129524(self, i, false));
    slideOut(self, i, 0x28, fn_1_129490(self, i, false));
    slideOut(self, i, 0x60, fn_1_12926C(self, i, false));
    slideOut(self, i, 0x64, fn_1_128EDC(self, i, false));
    slideOut(self, i, 0x68, fn_1_128E54(self, i, false));
    slideOut(self, i, 0x6C, fn_1_128DC4(self, i, false));
    slideOut(self, i, 0x1C, fn_1_1289E4(self, i, 2));
}

static inline Vec3f vec(f32 x, f32 y, f32 z) {
    Vec3f v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

// Place of player i's panel. state 0 and 2 are off the screen edge of state 1.
extern "C" Vec3f fn_1_1289E4(char* self, s32 i, s32 state) {
    switch (FLD(s32, self, 0x18)) {
    case 1:
        return vec(lbl_1_rodata_16124, lbl_1_rodata_16138, lbl_1_rodata_16018);
    case 2:
    case 3:
    case 4: {
        s32 quadrant;
        switch (FLD(s32, lbl_1_bss_28B0, 0x4C)) {
        case 2:
            quadrant = i;
            break;
        case 3:
        case 4:
            switch (i) {
            case 1:
                quadrant = 3;
                break;
            case 2:
                quadrant = 1;
                break;
            case 3:
                quadrant = 2;
                break;
            default:
                quadrant = 0;
                break;
            }
            break;
        default:
            quadrant = 0;
            break;
        }
        bool off = state == 0 || state == 2;
        switch (quadrant) {
        case 0:
            return vec(off ? lbl_1_rodata_1602C : lbl_1_rodata_16124, lbl_1_rodata_1613C,
                       lbl_1_rodata_16018);
        case 1:
            return vec(off ? lbl_1_rodata_1602C : lbl_1_rodata_16124, lbl_1_rodata_16138,
                       lbl_1_rodata_16018);
        case 3:
            return vec(off ? lbl_1_rodata_16034 : lbl_1_rodata_16140, lbl_1_rodata_1613C,
                       lbl_1_rodata_16018);
        case 2:
            return vec(off ? lbl_1_rodata_16034 : lbl_1_rodata_16140, lbl_1_rodata_16138,
                       lbl_1_rodata_16018);
        }
        break;
    }
    }
    f32 v = lbl_1_rodata_16144 * (f32)i;
    return vec(v, v, lbl_1_rodata_16018);
}

extern "C" Vec3f fn_1_128DC4(char* self, s32 i, bool flag) {
    Vec3f v = fn_1_129B84(self, i, flag);
    return vec(v.x + lbl_1_rodata_16008 * lbl_1_rodata_16148, v.y + lbl_1_rodata_1614C,
               v.z + lbl_1_rodata_16018);
}

extern "C" Vec3f fn_1_128E54(char* self, s32 i, bool flag) {
    Vec3f v = fn_1_129B84(self, i, flag);
    return vec(v.x + lbl_1_rodata_16008 * lbl_1_rodata_16148, v.y + lbl_1_rodata_16018,
               v.z + lbl_1_rodata_16018);
}

static inline f32 textWidth(char* self, char* key) {
    char* str = lbl_1_data_16DB0;
    char* font = str + 0x138;
    if (FLD(s32, self, 0x18) > 2) {
        font = str + 0x2C0;
    }
    void* text = fn_1_9F9C(str + 0x120, key);
    return fn_80147CD8(fn_1_F765C(font ? font : str + 0xBC), text);
}

// Width of the wider of two captions, plus a margin.
static inline f32 captionWidth(char* self) {
    char* str = lbl_1_data_16DB0;
    f32 a;
    f32 b;
    if (FLD(s32, lbl_1_bss_28B0, 0x184) == 15) {
        a = textWidth(self, str + 0x808);
        b = textWidth(self, str + 0x81C);
    } else {
        a = textWidth(self, str + 0x830);
        b = textWidth(self, str + 0x840);
    }
    return lbl_1_rodata_160B4 + (a > b ? a : b);
}

extern "C" Vec3f fn_1_128EDC(char* self, s32 i, bool flag) {
    Vec3f v = fn_1_129524(self, i, flag);
    // Retail measures the captions twice: once for each component of the size.
    captionWidth(self);
    f32 half = lbl_1_rodata_16008 * lbl_1_rodata_16150;
    f32 width = captionWidth(self);
    return vec(v.x + width, v.y + half, v.z + lbl_1_rodata_16018);
}
