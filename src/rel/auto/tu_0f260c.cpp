// main_rel unit .text 0xF260C-0xF2B04 (HUD): centred "item" banner and its fade.
#include "rel/hud_f1a7c.h"

extern "C" char lbl_1_data_13D58[];
extern "C" u8 lbl_1_bss_3DADC[];
extern "C" u8 lbl_1_bss_3DAE0[];
extern "C" const f32 lbl_1_rodata_15A60;
extern "C" const f32 lbl_1_rodata_15A70;
extern "C" const f32 lbl_1_rodata_15A88;
extern "C" const f32 lbl_1_rodata_15A8C;
extern "C" const f32 lbl_1_rodata_15AAC;

extern "C" void fn_1_F260C(char* self, const char* name, const char* value) {
    char* data = lbl_1_data_13D58;
    fn_1_ED9DC(self, name, value);
    if (fn_8003D81C(name, data + 0x24C) == 0) {
        void* str = 0;
        if (fn_8003D81C(value, data + 0x254) == 0) {
            S32AT(self, 0xB4) = 0;
            str = fn_1_9F9C(data + 0x230, data + 0x25C);
            fn_1_EDD8C(self, str);
        } else if (fn_8003D81C(value, data + 0x26C) == 0) {
            S32AT(self, 0xB4) = 1;
            str = fn_1_9F9C(data + 0x230, data + 0x274);
            fn_1_EDD8C(self, str);
        }
        f32 w = fn_80147CD8(fn_1_F765C(data + 0x224), str);
        Vec3 pos = *(Vec3*)(self + 0x30);
        switch (S32AT(lbl_1_bss_28B0, 0x4C)) {
        case 1:
        case 2:
            pos.x = lbl_1_rodata_15A8C * ((f32)S32AT(lbl_1_bss_4604, 0x34) - w);
            break;
        case 3:
        case 4: {
            s32 width = S32AT(lbl_1_bss_4604, 0x34);
            pos.x = lbl_1_rodata_15A8C * ((f32)width - w);
            if (S32AT(self, 0x1C) > 2) {
                pos.x = lbl_1_rodata_15A8C * (f32)width + pos.x;
            }
            break;
        }
        }
        fn_1_ED0E8(self, &pos);
    }
}

extern "C" void fn_1_F27F8(char* self) {
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (S32AT(self, 0xAC) > 0) {
        S32AT(self, 0xAC) -= S32AT(PAT(lbl_1_bss_84C0, 4), 8);
        if (S32AT(self, 0xAC) < 0) {
            S32AT(self, 0xAC) = 0;
        }
    }
    if (U8AT(self, 0xB0) == 0 && S32AT(self, 0xAC) == 0) {
        if (!*(signed char*)lbl_1_bss_3DAE0) {
            *(f32*)lbl_1_bss_3DADC = lbl_1_rodata_15A70;
            *(signed char*)lbl_1_bss_3DAE0 = 1;
        }
        u32 colors[2];
        colors[0] = U32AT(self, 0x90);
        colors[1] = U32AT(self, 0x94);
        f32 alpha = (f32)(s32)(colors[0] >> 24) / lbl_1_rodata_15AAC -
                    lbl_1_rodata_15A60 * *(f32*)lbl_1_bss_3DADC *
                        (f32)S32AT(PAT(lbl_1_bss_84C0, 4), 8);
        if (alpha <= lbl_1_rodata_15A88) {
            ((Elem*)self)->v2C(0);
            U8AT(self, 0xB0) = 1;
            alpha = lbl_1_rodata_15A70;
        }
        u32 a = (u32)(s32)(lbl_1_rodata_15AAC * alpha) << 24;
        colors[0] = a | (colors[0] & 0xFFFFFF);
        colors[1] = a | (colors[1] & 0xFFFFFF);
        fn_1_EE140(self, colors);
    }
    if (kart != 0) {
        char* obj = PAT(kart, 8);
        f32 timer = F32AT(obj, 0xBC);
        u32 bit = (U32AT(PAT(obj, 0x88), 4) >> 9) & 1;
        u8 on = 0;
        switch (S32AT(self, 0xB4)) {
        case 0:
            on = lbl_1_rodata_15A70 == timer && !bit;
            break;
        case 1:
            on = bit;
            break;
        }
        if (on) {
            if (U8AT(self, 0xA8) == 0) {
                U8AT(self, 0xA8) = 1;
                S32AT(self, 0xAC) = 1000;
                U8AT(self, 0xB0) = 0;
            }
            ((Elem*)self)->v2C(U8AT(self, 0xB0) == 0);
        } else {
            U8AT(self, 0xA8) = 0;
            if (S32AT(self, 0xB4) == 0 && bit) {
                S32AT(self, 0xAC) = 0;
                ((Elem*)self)->v2C(0);
                U8AT(self, 0xB0) = 1;
                u32 white[2];
                white[0] = 0xFFFFFFFF;
                white[1] = 0xFFFFFFFF;
                fn_1_EE140(self, white);
            }
        }
    } else {
        ((Elem*)self)->v2C(0);
    }
}
