// REL unit .text 0x121024-0x12132C: post-race widgets.
#include "rel/postrace_121024.h"

extern "C" {
void fn_1_121024(char* self);
void fn_1_121228(char* self, s32 delay, const Vec3f* to, f32 speed);
void fn_1_1212D8(char* self, s32 delay, const Vec3f* to, f32 speed);
extern f32 lbl_1_rodata_160C8;
}

extern "C" void fn_1_121024(char* self) {
    char* data = lbl_1_data_16DB0;
    if (FLD(void*, self, 0x40) == 0) {
        return;
    }
    void* name;
    if (fn_1_4B5BC(data + 0xE0, 0)) {
        name = fn_1_9F9C(data + 0x120, data + 0x3D4);
    } else {
        char* desc = FLD(char*, self, 0x38);
        s32 kind = FLD(s32, desc, 0x4C);
        if (kind == -1) {
            char buf[0x40];
            fn_1_13A2DC(buf, 0x40, data + 0x448, FLD(s32, desc, 0x48));
            name = fn_1_9F9C(data + 0x120, buf);
        } else {
            s32 off;
            switch (kind) {
            case 0: off = 0x3E4; break;
            case 1: off = 0x3FC; break;
            case 2: off = 0x414; break;
            case 3: off = 0x430; break;
            default: off = 0x3E4; break;
            }
            name = fn_1_9F9C(data + 0x120, data + off);
        }
    }
    FLD(void*, self, 0x4C) = fn_1_11C7B0(FLD(void*, self, 0), name, data + 0x138);
    FLD(s32, FLD(void*, self, 0x4C), 0x6C) = 1;

    Slide* s = (Slide*)(FLD(char*, self, 0x3C) + 0x330);
    placeText(FLD(void*, self, 0x4C), &s->from);
    ((Node*)FLD(void*, self, 0x4C))->slideTo(s->delay, s->speed, &s->to);
    char* lay = FLD(char*, self, 0x3C);
    fn_1_119C44(FLD(void*, self, 0x4C), lay + 0xC0, lay + 0xD0);
    attach(FLD(void*, self, 0x34), FLD(void*, self, 0x4C));

    // Send the old caption off screen.
    s = (Slide*)(FLD(char*, self, 0x3C) + 0x330);
    Vec3f out = s->to;
    out.x = lbl_1_rodata_160C8;
    FLD(s32, FLD(void*, self, 0x40), 0x6C) = 0;
    ((Node*)FLD(void*, self, 0x40))->slideTo(s->delay, s->speed, &out);
}

// slideTo override: the target x depends on the widget's alignment (+0x6C) and width (+0x70).
extern "C" void fn_1_121228(char* self, s32 delay, const Vec3f* to, f32 speed) {
    f32 x = to->x;
    f32 y = to->y;
    f32 z = to->z;
    switch (FLD(s32, self, 0x6C)) {
    case 1:
        x = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, self, 0x70));
        break;
    case 2:
    case 3:
        x = lbl_1_rodata_16008 * (lbl_1_rodata_16048 - FLD(f32, self, 0x70));
        break;
    case 4:
    case 5:
        x = lbl_1_rodata_16008 * (lbl_1_rodata_16048 - FLD(f32, self, 0x70)) + lbl_1_rodata_16048;
        break;
    }
    startSlide(self, delay, speed, x, y, z);
}

extern "C" void fn_1_1212D8(char* self, s32 delay, const Vec3f* to, f32 speed) {
    f32 x = to->x;
    f32 y = to->y;
    f32 z = to->z;
    if (FLD(u8, self, 0x48) != 0) {
        x = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, self, 0x44));
    }
    startSlide(self, delay, speed, x, y, z);
}
