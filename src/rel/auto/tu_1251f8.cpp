// main_rel unit .text 0x1251F8-0x125918: a post-race racer card and the screen
// container that groups the post-race widgets.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_118F34(char* self, void* owner, f32* size, void* name);
void* fn_1_1207BC(void* owner, f32* size, char* name);
f32* fn_1_E82DC(void* mgr, s32 team, s32 id);
void* fn_800F5AD0(void* pool);
void* fn_8009ACD8(void* pool);
void* fn_80089F80(void* pool);
void* fn_80089144(void* pool);
void* fn_8008C8E0(void* pool);
void fn_8005B9F8(void* list, void* value);
void fn_1_12F7F8(void* self, void* group, s32 state);
void fn_1_12CCF4(void* self, void* group, s32 state);
void fn_1_125918(void* self, void* group, s32 state);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3AEC0;
extern char lbl_1_data_177EC[];
extern f32 lbl_1_rodata_16034;
extern f32 lbl_1_rodata_16100;
}

extern "C" void* fn_1_1251F8(char* self, void* owner, s32 index, void* data, char* layout) {
    char* str = lbl_1_data_16DB0;
    char name[0x40];
    fn_1_13A2DC(name, 0x40, str + 0x1B0, index + 1);
    void* text = (void*)fn_1_4B4AC(name, 0);
    f32 size[2];
    size[0] = FLD(f32, layout, 0);
    size[1] = FLD(f32, layout, 0);
    fn_1_118F34(self, owner, size, text);

    char num[4];
    FLD(void*, self, 4) = lbl_1_data_177EC;
    FLD(s32, self, 0x48) = 0;
    FLD(char*, self, 0x4C) = layout;
    FLD(void*, self, 0x50) = data;
    FLD(s32, self, 0x58) = 0;
    FLD(u8, self, 0x7D) = 0;
    FLD(f32, self, 0x80) = lbl_1_rodata_16018;
    FLD(u8, self, 0x5C) = 0;
    FLD(s32, self, 0x60) = index;
    FLD(u8, self, 0x5D) = 0;
    fn_1_13A2DC(num, 4, str + 0x250, index + 1);
    FLD(void*, self, 0x54) = fn_1_11C7B0(owner, num, str + 0x2C0);

    f32 size2[2];
    size2[0] = FLD(f32, layout, 0) + lbl_1_rodata_16100;
    size2[1] = FLD(f32, layout, 0) + lbl_1_rodata_16100;
    FLD(void*, self, 0x70) = fn_1_1207BC(FLD(void*, self, 0), size2, str + 0xF0);

    Vec3f from;
    from.x = lbl_1_rodata_16034;
    from.y = FLD(f32, layout, 8);
    from.z = lbl_1_rodata_16018;
    ((Node*)self)->setPos(&from);

    Vec3f to;
    to.x = FLD(f32, layout, 0xC) * (f32)index + FLD(f32, layout, 4);
    to.y = FLD(f32, layout, 8);
    to.z = lbl_1_rodata_16018;
    ((Node*)self)->slideTo(FLD(s32, layout, 0x10) + FLD(s32, layout, 0x14) * index,
                           FLD(f32, layout, 0x18), &to);

    Vec3f* pos = ((Node*)self)->getPos();
    FLD(f32, self, 0x64) = pos->x;
    FLD(f32, self, 0x68) = pos->y;
    FLD(f32, self, 0x6C) = pos->z;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x48));
    FLD(void*, self, 0x48) = fn_801134F8(pool);
    attach(FLD(void*, self, 0x48), FLD(void*, self, 0x70));
    fn_80112E94(FLD(void*, self, 0x48), FLD(void*, self, 0x2C));
    attach(FLD(void*, self, 0x48), FLD(void*, self, 0x54));

    for (s32 i = 0; i < 8; i++) {
        char key[0x10];
        fn_1_13A2DC(key, 0x10, str + 0x604, i + 1);
        if (fn_1_4B37C(key, 0) - 1 == FLD(s32, self, 0x60)) {
            fn_1_13A2DC(key, 0x10, str + 0x7B4, i + 1);
            FLD(s32, self, 0x74) = fn_1_4B37C(key, 0);
            break;
        }
    }

    f32* src = fn_1_E82DC(lbl_1_bss_3AEC0, FLD(s32, self, 0x74), -1);
    f32 color[4];
    color[0] = src[0];
    color[1] = src[1];
    color[2] = src[2];
    color[3] = src[3];
    tint(FLD(void*, self, 0x70), color, color);

    FLD(u8, self, 0x7C) = 1;
    FLD(f32, self, 0x78) = lbl_1_rodata_16008;
    return self;
}

extern "C" void fn_1_1255E8(char* self) {
    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 4));
    FLD(void*, self, 4) = fn_800F5AD0(pool);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 8));
    FLD(void*, self, 8) = fn_8009ACD8(pool);
    VCALL(FnSetInt, FLD(void*, self, 8), 0x74)(FLD(void*, self, 8), 1);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0xC));
    FLD(void*, self, 0xC) = fn_80089F80(pool);
    VCALL(FnSetInt, FLD(void*, self, 0xC), 0x74)(FLD(void*, self, 0xC), 1);

    void* a = fn_80089144(FLD(void*, lbl_1_bss_730, 0x58));
    VCALL(FnSetInt, a, 0x74)(a, 4);
    VCALL(FnSetInt, a, 0x78)(a, 5);
    void* b = fn_8008C8E0(FLD(void*, lbl_1_bss_730, 0x58));
    VCALL(FnSetInt, b, 0x74)(b, 0);

    fn_8005B9F8(FLD(void*, FLD(void*, self, 4), 0x20), FLD(void*, self, 8));
    fn_8005B9F8(FLD(void*, FLD(void*, self, 4), 0x20), FLD(void*, self, 0xC));
    fn_8005B9F8(FLD(void*, FLD(void*, self, 4), 0x20), a);
    fn_8005B9F8(FLD(void*, FLD(void*, self, 4), 0x20), b);
    release(b);
    release(a);
}

#pragma dont_inline on
extern "C" void fn_1_125814(char* self, void* parent, s32 state) {
    if (FLD(u8, self, 0x10) != 0) {
        FLD(u8, self, 0x10) = 0;
        fn_1_1255E8(self);
    }
    s32 mode = FLD(s32, lbl_1_bss_28B0, 0x180);
    s32 kind = FLD(s32, lbl_1_bss_28B0, 0x184);
    switch (mode) {
    case 2:
    case 3:
        switch (kind) {
        case 10: fn_1_12F7F8(self, FLD(void*, self, 4), state); break;
        case 9: fn_1_12CCF4(self, FLD(void*, self, 4), state); break;
        }
        break;
    case 4:
        switch (kind) {
        case 12:
        case 13:
        case 15:
        case 17: fn_1_125918(self, FLD(void*, self, 4), state); break;
        }
        break;
    }
    fn_80112E94(parent, FLD(void*, self, 4));
}
#pragma dont_inline reset
