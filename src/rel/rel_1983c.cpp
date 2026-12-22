// REL unit .text 0x1983C..0x19AC0 (Camera): field of view.
//
// fn_1_1983C widens the FOV (0x144) towards cfg->0x1A4 while one of the two
// boost conditions holds, otherwise falls back to the default FOV, smoothing
// only when the difference exceeds cfg->0x1B0.
// Names are local placeholders: only offsets, constants and calls are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" {
extern char* lbl_1_bss_84C0;
extern void* lbl_1_bss_4AD4;
extern f32 lbl_1_bss_557C; // function-local static: rate scale
extern s8 lbl_1_bss_5580;  // its init guard

void* fn_1_13EA0(void* cameras);
void fn_1_13B8C(void* cameras, s32 player, s32 mode, f32 fov);
}

static inline void blendFov(void* self, f32 k, const f32& target) {
    if (AT(u8, AT(char*, self, 0xC), 0x5C)) {
        f32 step = 0.001f * AT(u32, AT(char*, lbl_1_bss_84C0, 4), 8);
        if (!lbl_1_bss_5580) {
            lbl_1_bss_5580 = 1;
            lbl_1_bss_557C = 150.0f;
        }
        k *= step * lbl_1_bss_557C;
        k = k < 1.0f ? k : 1.0f;
    }
    AT(f32, self, 0x144) += (target - AT(f32, self, 0x144)) * k;
    fn_1_13B8C(lbl_1_bss_4AD4, AT(s32, self, 8), -1, AT(f32, self, 0x144));
}

extern "C" void fn_1_1983C(void* self, u8 a, u8 b) {
    if (AT(u8, self, 0x148))
        return;

    char* defaults = AT(char*, fn_1_13EA0(lbl_1_bss_4AD4), 0x140);
    AT(u8, self, 0x140) = 0;
    char* cfg = AT(char*, self, 0xC);
    if ((AT(u8, cfg, 0x1A1) && a) || (AT(u8, cfg, 0x1A0) && b)) {
        AT(u8, self, 0x140) = 1;
    }

    if (AT(u8, self, 0x140)) {
        cfg = AT(char*, self, 0xC);
        blendFov(self, AT(f32, cfg, 0x1A8), AT(f32, cfg, 0x1A4));
    } else if (AT(f32, self, 0x144) - AT(f32, defaults, 8) >
               AT(f32, AT(char*, self, 0xC), 0x1B0)) {
        AT(u8, self, 0x140) = 1;
        blendFov(self, AT(f32, AT(char*, self, 0xC), 0x1AC), AT(f32, defaults, 8));
    } else {
        AT(f32, self, 0x144) = AT(f32, defaults, 8);
    }
}
