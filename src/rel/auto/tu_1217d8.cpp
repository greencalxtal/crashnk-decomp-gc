// REL unit .text 0x1217D8-0x121CE0: builds the widgets of a post-race screen.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_121DF8(void* owner);
void* fn_1_122194(void* owner, void* data, void* layout);
void* fn_1_122CD8(void* owner, s32 arg, void* layout);
void* fn_1_123238(void* owner, s32 a, s32 b, void* layout, s32 c, void* d);
void* fn_1_124674(void* owner, void* data, s32 a, void* layout);
void* fn_1_124E80(void* owner, void* data, void* layout);
void* fn_1_125184(void* owner, s32 index, void* data, void* layout);
void fn_1_1255E8(void* self);

extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_16020;
extern f32 lbl_1_rodata_16024;
extern f32 lbl_1_rodata_16034;
}

extern "C" void fn_1_1217D8(char* self, void* parent, s32 state) {
    char* data = lbl_1_data_16DB0;
    char* game = (char*)lbl_1_bss_28B0;
    u8 isType6 = FLD(s32, game, 0x180) == 0 && FLD(s32, game, 0x184) == 6;
    u8 isType5 = FLD(s32, game, 0x180) == 0 && FLD(s32, game, 0x184) == 5;
    u8 isMode1 = FLD(s32, game, 0x180) == 1;
    u8 isType8 = isMode1 && FLD(s32, game, 0x184) == 8;

    fn_1_1255E8(self);

    if (!isType6 && !isType5 && !isMode1) {
        for (s32 i = 0; i < 8; i++) {
            char name[0x40];
            fn_1_13A2DC(name, 0x40, data + 0x1B0, i + 1);
            if (*(char*)fn_1_4B4AC(name, 0) != 0) {
                FLD(void*, self, 0x14 + i * 4) =
                    fn_1_125184(FLD(void*, self, 0), i, self + 0x61C, self + 0x5C);
                FLD(s32, FLD(void*, self, 0x14 + i * 4), 0x20) = 0;
                attach(FLD(void*, self, 4), FLD(void*, self, 0x14 + i * 4));
            }
        }
    }

    if (FLD(s32, lbl_1_bss_28B0, 0x180) == 0 && FLD(s32, lbl_1_bss_28B0, 0x184) == 2) {
        FLD(void*, self, 0x3C) = fn_1_124E80(FLD(void*, self, 0), self + 0x5A3, self + 0x5C);
        FLD(s32, FLD(void*, self, 0x3C), 0x20) = 0;
        attach(FLD(void*, self, 4), FLD(void*, self, 0x3C));
    }

    s32 time = 0;
    if (isType6) {
        FLD(void*, self, 0x40) = fn_1_124674(FLD(void*, self, 0), self + 0x5A8, 0, self + 0x5C);
        attach(FLD(void*, self, 4), FLD(void*, self, 0x40));
        char* w = FLD(char*, self, 0x40);
        s32 bonus = 0;
        s32 kind = FLD(s32, FLD(void*, w, 0x3C), 4);
        if (kind >= 3 && kind <= 5) {
            bonus = FLD(s32, FLD(void*, w, 0x38), 0x204);
        }
        if (fn_1_4B5BC(data + 0x10C, 0)) {
            bonus += FLD(s32, FLD(void*, w, 0x38), 0x224);
        }
        char* p = FLD(char*, w, 0x3C);
        if (FLD(s32, p, 0x10) == FLD(s32, p, 0x14)) {
            bonus += FLD(s32, FLD(void*, w, 0x38), 0x228);
        }
        time = bonus + 0x5DC;
    }

    if (!isType6 && !isType5 && !isType8) {
        FLD(void*, self, 0x34) =
            fn_1_123238(FLD(void*, self, 0), FLD(s32, self, 0x678), FLD(s32, self, 0x67C) != -1,
                        self + 0x5C, 0, 0);
        FLD(s32, FLD(void*, self, 0x34), 0x20) = 0;
        attach(FLD(void*, self, 4), FLD(void*, self, 0x34));
    }

    if (!isType6 && !isType5 && !isMode1) {
        char name[0x40];
        fn_1_13A2DC(name, 0x40, data + 0x604, 1);
        s32 value = fn_1_4B37C(name, 0);
        FLD(void*, self, 0x38) = fn_1_122CD8(FLD(void*, self, 0), value, self + 0x5C);
        FLD(s32, FLD(void*, self, 0x38), 0x20) = 0;
        attach(FLD(void*, self, 4), FLD(void*, self, 0x38));
    }

    if (isType5) {
        FLD(void*, self, 0x44) = fn_1_122194(FLD(void*, self, 0), self + 0x60C, self + 0x5C);
        attach(FLD(void*, self, 4), FLD(void*, self, 0x44));
    }

    s32 wait = (state == 5 || state == 6) ? 0x5DC : 0xED8;
    if (time != 0) {
        wait = time;
    }

    FLD(void*, self, 0x54) = fn_1_121DF8(FLD(void*, self, 0));
    Vec3f from;
    from.x = lbl_1_rodata_16034;
    from.y = lbl_1_rodata_16020;
    from.z = lbl_1_rodata_16018;
    ((Node*)FLD(void*, self, 0x54))->setPos(&from);
    FLD(u8, FLD(void*, self, 0x54), 0x48) = 1;
    Vec3f to;
    to.x = lbl_1_rodata_16034;
    to.y = lbl_1_rodata_16020;
    to.z = lbl_1_rodata_16018;
    ((Node*)FLD(void*, self, 0x54))->slideTo(wait, lbl_1_rodata_16024, &to);
    attach(FLD(void*, self, 4), FLD(void*, self, 0x54));

    FLD(u8, self, 0x5A0) = state == 0;
}
