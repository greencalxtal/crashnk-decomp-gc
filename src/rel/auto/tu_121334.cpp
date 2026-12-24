// REL unit .text 0x121334-0x1217D0: post-race widgets.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_1213A0(char* self, void* owner, char* desc, char* lay);
s32 fn_1_83778(void* obj);

extern void* lbl_1_bss_1ED2C;
extern char lbl_1_data_1792C[];
}

extern "C" void* fn_1_121334(void* owner, char* desc, char* lay) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x50);
    if (r) {
        r = fn_1_1213A0((char*)r, owner, desc, lay);
    }
    return r;
}

static inline void addCaption(char* self, void* widget, s32 off) {
    Slide* s = (Slide*)(FLD(char*, self, 0x3C) + off);
    placeText(widget, &s->from);
    ((Node*)widget)->slideTo(s->delay, s->speed, &s->to);
    char* lay = FLD(char*, self, 0x3C);
    fn_1_119C44(widget, lay + 0xC0, lay + 0xD0);
    attach(FLD(void*, self, 0x34), widget);
}

extern "C" void* fn_1_1213A0(char* self, void* owner, char* desc, char* lay) {
    char* data = lbl_1_data_16DB0;
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_1792C;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(void*, self, 0x34) = 0;
    FLD(char*, self, 0x38) = desc;
    FLD(char*, self, 0x3C) = lay;
    FLD(void*, self, 0x40) = 0;
    FLD(void*, self, 0x44) = 0;
    FLD(void*, self, 0x48) = 0;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_801134F8(pool);

    void* key = 0;
    u32 type = FLD(u32, FLD(char*, self, 0x38), 0x50);
    if (type >= 2 && type <= 13) {
        key = data + 0x458 + (type - 2) * 0x10;
    } else if (type == 20) {
        key = data + 0x518;
    }
    void* w = fn_1_11C7B0(owner, fn_1_9F9C(data + 0x120, key), data + 0x138);
    FLD(void*, self, 0x40) = w;
    FLD(s32, w, 0x6C) = 1;
    addCaption(self, w, 0x330);

    w = fn_1_11C7B0(owner, fn_1_9F9C(data + 0x120, data + 0x524), data + 0x138);
    FLD(void*, self, 0x48) = w;
    FLD(s32, w, 0x6C) = 1;
    addCaption(self, w, 0x370);

    s32 n = fn_1_83778(lbl_1_bss_1ED2C);
    char buf[0x40];
    fn_1_13A2DC(buf, 0x40, data + 0x538, fn_1_9F9C(data + 0x120, data + 0x544), n, 3);
    w = fn_1_11C7B0(owner, buf, data + 0x2C0);
    FLD(void*, self, 0x44) = w;
    FLD(s32, w, 0x6C) = 1;
    addCaption(self, w, 0x350);

    FLD(void*, self, 0x4C) = 0;
    return self;
}

// slideTo override: no alignment.
extern "C" void fn_1_1217A4(char* self, s32 delay, const Vec3f* to, f32 speed) {
    startSlide(self, delay, speed, to->x, to->y, to->z);
}
