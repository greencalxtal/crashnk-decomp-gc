// REL unit .text 0x121CE8-0x12218C: the two-part title widget.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_121E4C(char* self, void* owner);
void* fn_1_1207BC(void* owner, f32* size, void* name);
void fn_800A70D8(f32* out, const f32* s);
void* fn_80134B3C(void* a);
char* strchr(const char* s, int c);

extern char lbl_1_data_1790C[];
extern f32 lbl_1_rodata_1608C;
extern f32 lbl_1_rodata_160CC;
extern f32 lbl_1_rodata_160D0;
extern f32 lbl_1_rodata_160D4;
}

// setPos override: moves the three parts side by side.
extern "C" void fn_1_121CE8(char* self, const Vec3f* pos) {
    *(Vec3f*)(self + 0x2C) = *pos;
    if (FLD(u8, self, 0x48) != 0 && FLD(u8, self, 0x24) == 0) {
        FLD(f32, self, 0x2C) =
            lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, self, 0x44));
    }
    ((Node*)FLD(void*, self, 0x38))->setPos(self + 0x2C);

    Vec3f p = *(Vec3f*)(self + 0x2C);
    p.x = p.x + FLD(f32, FLD(void*, self, 0x38), 0x70);
    ((Node*)FLD(void*, self, 0x40))->setPos(&p);

    Vec3f q = p;
    q.x = q.x + lbl_1_rodata_160CC;
    ((Node*)FLD(void*, self, 0x3C))->setPos(&q);
}

extern "C" void* fn_1_121DF8(void* owner) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x4C);
    if (r) {
        r = fn_1_121E4C((char*)r, owner);
    }
    return r;
}

static inline void setColors(void* widget) {
    f32 top[4];
    f32 bottom[4];
    top[0] = lbl_1_rodata_16054;
    top[1] = lbl_1_rodata_16018;
    top[2] = lbl_1_rodata_16018;
    top[3] = lbl_1_rodata_16054;
    bottom[0] = lbl_1_rodata_16054;
    bottom[1] = lbl_1_rodata_16054;
    bottom[2] = lbl_1_rodata_16018;
    bottom[3] = lbl_1_rodata_16054;
    fn_1_119C44(widget, bottom, top);
}

extern "C" void* fn_1_121E4C(char* self, void* owner) {
    char* data = lbl_1_data_16DB0;
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_1790C;
    FLD(void*, self, 0x28) = 0;

    // The localised string holds both halves, separated by '@'.
    char text[0x80];
    fn_1_13A2DC(text, 0x80, data + 0x108, fn_1_9F9C(data + 0x120, data + 0x614));
    char* sep = strchr(text, '@');
    *sep = 0;
    char left[0x40];
    char right[0x40];
    fn_1_13A2DC(left, 0x40, data + 0x108, text);
    fn_1_13A2DC(right, 0x40, data + 0x108, sep + 1);

    FLD(void*, self, 0x38) = fn_1_11C7B0(owner, left, data + 0x138);
    setColors(FLD(void*, self, 0x38));
    FLD(void*, self, 0x3C) = fn_1_11C7B0(owner, right, data + 0x138);
    setColors(FLD(void*, self, 0x3C));

    f32 size[2];
    size[0] = lbl_1_rodata_160CC;
    size[1] = lbl_1_rodata_160CC;
    FLD(void*, self, 0x40) = fn_1_1207BC(owner, size, data + 0x624);

    FLD(f32, self, 0x44) = lbl_1_rodata_160CC + FLD(f32, FLD(void*, self, 0x38), 0x70) +
                           FLD(f32, FLD(void*, self, 0x3C), 0x70);
    FLD(u8, self, 0x48) = 0;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x28));
    FLD(void*, self, 0x28) = fn_80134B3C(pool);

    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x38));
    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x40));
    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x3C));

    if (FLD(s32, lbl_1_bss_730, 0xA70) == 1) {
        f32 scale[3];
        scale[0] = lbl_1_rodata_1608C;
        scale[1] = lbl_1_rodata_1608C;
        scale[2] = lbl_1_rodata_16054;
        fn_800A70D8((f32*)(FLD(char*, self, 0x28) + 0x20), scale);
        f32 offset[3];
        offset[0] = lbl_1_rodata_160D0;
        offset[1] = lbl_1_rodata_160D4;
        offset[2] = lbl_1_rodata_16018;
        fn_800A6EE0(FLD(char*, self, 0x28) + 0x20, offset);
    }
    return self;
}
