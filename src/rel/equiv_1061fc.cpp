// REL unit .text 0x1061FC..0x106424 (game audio): the fade envelope of a
// sound handle. fn_1_1061FC is its destructor, fn_1_106270 the per-frame
// fade in/out step driving the sound id at +0x8 through the audio manager
// (lbl_1_bss_43CDC) and tracking the state at +0x1C.
// Every field offset and call argument was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_1061fc.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// branch structure; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" s32 lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_84C0;
extern "C" u8 lbl_1_data_15D40[];

extern "C" s32 fn_1_1031B8(s32 a, s32 b, void* pos, s32 c, s32 d, f32 scale, f32 alpha);
extern "C" void fn_1_1032D0(s32 a, s32 b, void* pos, s32 c, f32 scale, f32 alpha);
extern "C" void fn_1_103308(s32 a, ...);
extern "C" void fn_80006E00(void* a);

extern "C" void* fn_1_1061FC(void* self, s16 arg1) {
    if (self != 0) {
        P(self, 0) = lbl_1_data_15D40;
        if (S(self, 0x8) != -1)
            fn_1_103308(lbl_1_bss_43CDC, S(self, 0x8));
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_106270(void* self, u8 arg1, void* pos, s32 arg3, f32 scale) {
    s32 now = W(P(lbl_1_bss_84C0, 0x4), 0xC);
    if (arg1 != 0) {
        if (S(self, 0x8) == -1) {
            S(self, 0x8) = fn_1_1031B8(lbl_1_bss_43CDC, S(self, 0x4), pos, arg3, 1, scale, F(self, 0xC));
            S(self, 0x1C) = 2;
        } else {
            f32 t = F(self, 0xC);
            if (t < 1.0f) {
                t = F(self, 0x10) * (f32)(now - S(self, 0x20)) + t;
                F(self, 0xC) = t;
                if (F(self, 0xC) > 1.0f)
                    F(self, 0xC) = 1.0f;
                S(self, 0x1C) = 3;
            } else {
                S(self, 0x1C) = 4;
            }
            fn_1_1032D0(lbl_1_bss_43CDC, S(self, 0x8), pos, arg3, scale, F(self, 0xC));
        }
    } else if (S(self, 0x8) != -1) {
        F(self, 0xC) = -(F(self, 0x14) * (f32)(now - S(self, 0x20)) - F(self, 0xC));
        if (F(self, 0x18) > F(self, 0xC)) {
            fn_1_103308(lbl_1_bss_43CDC, S(self, 0x8));
            S(self, 0x8) = -1;
            F(self, 0xC) = F(self, 0x18);
            S(self, 0x1C) = 6;
        } else {
            fn_1_1032D0(lbl_1_bss_43CDC, S(self, 0x8), pos, arg3, scale, F(self, 0xC));
            S(self, 0x1C) = 5;
        }
    } else {
        S(self, 0x1C) = 1;
    }
    S(self, 0x20) = now;
}
