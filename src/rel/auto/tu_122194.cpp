// REL unit .text 0x122194-0x122A7C: the race result panel.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_122200(char* self, void* owner, s32* result, char* layout);
void fn_1_6C160(void* stream, s32 a, s32 b);
void* fn_1_6C4B4(void* obj);
void fn_800A70F4(f32* m, const f32* s);

extern char lbl_1_bss_48288[];
extern char lbl_1_data_178EC[];
extern f32 lbl_1_rodata_160D8;
}

extern "C" void* fn_1_122194(void* owner, s32* result, char* layout) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x60);
    if (r) {
        r = fn_1_122200((char*)r, owner, result, layout);
    }
    return r;
}

static inline void finish(char* self, void* widget) {
    char* lay = FLD(char*, self, 0x38);
    fn_1_119C44(widget, lay + 0xC0, lay + 0xD0);
    attach(FLD(void*, self, 0x34), widget);
}

static inline void slideIn(char* self, void* widget, s32 off) {
    Slide* s = (Slide*)(FLD(char*, self, 0x38) + off);
    ((Node*)widget)->slideTo(s->delay, s->speed, &s->to);
}

static inline void setSlide(char* self, void* widget, s32 off) {
    ((Node*)widget)->setPos(FLD(char*, self, 0x38) + off);
    slideIn(self, widget, off);
}

static inline void setScale(void* widget, f32 x, f32 y, f32 z) {
    f32 s[3];
    s[0] = x;
    s[1] = y;
    s[2] = z;
    fn_800A70F4((f32*)fn_1_6C4B4(FLD(void*, widget, 0x38)), s);
}

extern "C" void* fn_1_122200(char* self, void* owner, s32* result, char* layout) {
    char* data = lbl_1_data_16DB0;
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_178EC;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(void*, self, 0x34) = 0;
    FLD(char*, self, 0x38) = layout;
    FLD(s32*, self, 0x5C) = result;
    FLD(u8, self, 0x58) = fn_1_4B5BC(data + 0xE0, 0);

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_801134F8(pool);
    FLD(void*, self, 0x3C) = 0;
    FLD(void*, self, 0x40) = 0;
    FLD(void*, self, 0x44) = 0;
    FLD(void*, self, 0x4C) = 0;
    FLD(void*, self, 0x50) = 0;
    FLD(void*, self, 0x54) = 0;

    void* w;
    char title[0x40];
    fn_1_13A2DC(title, 0x40, data + 0x108, fn_1_9F9C(data + 0x120, data + 0x634));
    w = fn_1_11C7B0(owner, title, data + 0x138);
    FLD(void*, self, 0x3C) = w;
    FLD(s32, w, 0x6C) = 1;
    setSlide(self, w, 0x230);
    finish(self, w);

    s32 ms = FLD(s32*, self, 0x5C)[3];
    fn_1_13A2DC(lbl_1_bss_48288, 0x40, data + 0x648, ms / 60000, ms / 1000 % 60, ms / 10 % 100);
    char time[0x40];
    fn_1_13A2DC(time, 0x40, data + 0x108, lbl_1_bss_48288);
    w = fn_1_11C7B0(owner, time, data + 0x138);
    FLD(void*, self, 0x40) = w;
    FLD(s32, w, 0x6C) = 1;
    placeText(w, (Vec3f*)(FLD(char*, self, 0x38) + 0x250));
    slideIn(self, w, 0x250);
    finish(self, w);

    w = fn_1_122A84(owner, data + 0x658);
    FLD(void*, self, 0x44) = w;
    setSlide(self, w, 0x270);
    setScale(FLD(void*, self, 0x44), lbl_1_rodata_16008, lbl_1_rodata_16008, lbl_1_rodata_16008);
    fn_1_6C160(FLD(void*, FLD(void*, self, 0x44), 0x38), 1, 0);
    attach(FLD(void*, self, 0x34), FLD(void*, self, 0x44));

    char place[0x40];
    fn_1_13A2DC(place, 0x40, data + 0x668, FLD(s32*, self, 0x5C)[0], FLD(s32*, self, 0x5C)[1]);
    w = fn_1_11C7B0(owner, place, data + 0x138);
    FLD(void*, self, 0x48) = w;
    setSlide(self, w, 0x290);
    finish(self, w);

    if (FLD(u8, self, 0x58) != 0) {
        char label[0x40];
        fn_1_13A2DC(label, 0x40, data + 0x108, fn_1_9F9C(data + 0x120, data + 0x670));
        w = fn_1_11C7B0(owner, label, data + 0x138);
        FLD(void*, self, 0x4C) = w;
        FLD(s32, w, 0x6C) = 1;
        placeText(w, (Vec3f*)(FLD(char*, self, 0x38) + 0x2B0));
        slideIn(self, w, 0x2B0);
        finish(self, w);

        void* icon = 0;
        switch (FLD(s32*, self, 0x5C)[2]) {
        case 6: icon = data + 0x680; break;
        case 7: icon = data + 0x69C; break;
        case 8: icon = data + 0x6B8; break;
        case 9: icon = data + 0x6D4; break;
        }
        if (icon) {
            w = fn_1_122A84(owner, icon);
            FLD(void*, self, 0x50) = w;
            setSlide(self, w, 0x2D0);
            setScale(FLD(void*, self, 0x50), lbl_1_rodata_160D8, lbl_1_rodata_16054,
                     lbl_1_rodata_16054);
            attach(FLD(void*, self, 0x34), FLD(void*, self, 0x50));

            char reward[0x40];
            fn_1_13A2DC(reward, 0x40, data + 0x108, fn_1_9F9C(data + 0x120, data + 0x6F4));
            w = fn_1_11C7B0(owner, reward, data + 0x138);
            FLD(void*, self, 0x54) = w;
            FLD(s32, w, 0x6C) = 1;
            fn_1_11C764(FLD(void*, self, 0x54), 0x64);
            w = FLD(void*, self, 0x54);
            placeText(w, (Vec3f*)(FLD(char*, self, 0x38) + 0x2F0));
            slideIn(self, w, 0x2F0);
            f32* src = (f32*)(FLD(char*, self, 0x38) + 0xC0);
            f32* dst = (f32*)((char*)FLD(void*, self, 0x54) + 0x40);
            for (s32 i = 0; i < 8; i++) {
                dst[i] = src[i];
            }
            attach(FLD(void*, self, 0x34), FLD(void*, self, 0x54));
        }
    } else {
        char label[0x40];
        fn_1_13A2DC(label, 0x40, data + 0x108, fn_1_9F9C(data + 0x120, data + 0x708));
        w = fn_1_11C7B0(owner, label, data + 0x138);
        FLD(void*, self, 0x4C) = w;
        FLD(s32, w, 0x6C) = 1;
        placeText(w, (Vec3f*)(FLD(char*, self, 0x38) + 0x310));
        slideIn(self, w, 0x310);
        finish(self, w);
    }
    return self;
}
