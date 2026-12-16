// REL unit .text 0x21736C..0x217A8C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// AX voice state machine for one sound handle. arg0 carries a state at +0x44,
// an AX voice at +0x4C, a sound-info object at +0x54 and a 32-bit source ratio
// at +0x50. State 4/1 (re)acquires the voice, fills its parameter block from
// the sound info and sets the source ratio; 5/2 releases it; 3 updates the
// ratio; the default path feeds input/pan/span/ratio only when the channel or
// mixer flags ask for it. Names are local placeholders: only offsets, call
// targets and the field layout are verified from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32 enabled);
void MIXReleaseChannel(void* channel);
void MIXSetInput(void* channel, s32 input);
void MIXSetPan(void* channel, s32 pan);
void MIXSetSPan(void* channel, s32 span);
void AXFreeVoice(void* voice);
void* AXAcquireVoice(u32 priority, void (*callback)(), void* context);
void AXSetVoiceSrcRatio(void* voice, f32 ratio);
void MIXInitChannel(void* voice, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void fn_1_216FD8();
void fn_1_217AA0(void* self, void* info, s32* out0, s32* out1, s32* out2,
                f32* out3);
f32 fn_80082228(f32 value);
}

struct Inner {
    u8 pad00[8];
    u32 f08;  // 0x08
};

struct Global {
    u8 pad00[0x10];
    Inner* f10;  // 0x10
};

extern Global* lbl_1_bss_5D550;

struct Source {
    u8 pad00[0x0C];
    u8 f0C;   // 0x0C
    u8 pad0D[3];
    f32 f10;  // 0x10
};

struct Voice {
    u8 pad00[0x1C];
    u32 f1C;   // 0x1C
    u8 pad20[0x120];
    u16 f140;  // 0x140
    u8 pad142[4];
    u16 f146;  // 0x146
    u16 f148;  // 0x148
    u8 pad14A[0x24];
    u16 f16E;  // 0x16E
    u8 pad170[0x36];
    u16 f1A6;  // 0x1A6
    u16 f1A8;  // 0x1A8
    u16 f1AA;  // 0x1AA
    u16 f1AC;  // 0x1AC
    u16 f1AE;  // 0x1AE
    u16 f1B0;  // 0x1B0
    u16 f1B2;  // 0x1B2
    u16 f1B4;  // 0x1B4
    u8 pad1B6[0x20];
    u16 f1D6;  // 0x1D6
    u16 f1D8;  // 0x1D8
    u16 f1DA;  // 0x1DA
    u16 f1DC;  // 0x1DC
    u16 f1DE;  // 0x1DE
    u16 f1E0;  // 0x1E0
    u16 f1E2;  // 0x1E2
    u32 f1E4;  // 0x1E4
    u32 f1E8;  // 0x1E8
    u16 f1EC;  // 0x1EC
    u16 f1EE;  // 0x1EE
    u16 f1F0;  // 0x1F0
};

struct Info {
    u8 pad00[8];
    s32 f08;  // 0x08
    s32 f0C;  // 0x0C
    u16 f10;  // 0x10
    u16 f12;  // 0x12
    u16 f14;  // 0x14
    u16 f16;  // 0x16
    u16 f18;  // 0x18
    u16 f1A;  // 0x1A
    u16 f1C;  // 0x1C
    u16 f1E;  // 0x1E
    u32 f20;  // 0x20
    u32 f24;  // 0x24
    u32 f28;  // 0x28
    u32 f2C;  // 0x2C
    u32 f30;  // 0x30
    u32 f34;  // 0x34
    u32 f38;  // 0x38
    u32 f3C;  // 0x3C
    u16 f40;  // 0x40
    u16 f42;  // 0x42
    u16 f44;  // 0x44
    u16 f46;  // 0x46
    u16 f48;  // 0x48
    u16 f4A;  // 0x4A
    u16 f4C;  // 0x4C
    u8 pad4E[4];  // 0x4E
    u8 pad52[4];  // 0x52
    u16 f56;  // 0x56
    u16 f58;  // 0x58
    u16 f5A;  // 0x5A
    f32 f5C;  // 0x5C
};

struct Sound {
    u8 pad00[8];
    Source* f08;  // 0x08
    u32 f0C;      // 0x0C
    f32 f10;      // 0x10
    f32 f14;      // 0x14
    u32 f18;      // 0x18
    f32 f1C;      // 0x1C
    f32 f20;      // 0x20
    u8 pad24[0x20];
    s32 f44;  // 0x44
    u8 pad48[4];
    Voice* f4C;  // 0x4C
    u32 f50;     // 0x50
    Info* f54;   // 0x54
};

extern "C" s32 fn_1_21736C(Sound* self) {
    Global* global = lbl_1_bss_5D550;
    if (self->f18 & 0x10) {
        self->f18 &= ~0x10;
        return 0;
    }
    switch (self->f44) {
    case 4:
        self->f50 = self->f54->f08 * 2 + 2;
        // fallthrough
    case 1: {
        u8 enabled;
        s32 in;
        s32 pan;
        s32 span;
        f32 ratio;
        enabled = OSDisableInterrupts() != 0;
        if (self->f4C != 0) {
            MIXReleaseChannel(self->f4C);
            AXFreeVoice(self->f4C);
            self->f4C = 0;
        }
        OSRestoreInterrupts(enabled);
        self->f4C = (Voice*)AXAcquireVoice(((self->f18 >> 1) & 1) + 0x1D,
                                          fn_1_216FD8, self);
        if (self->f4C == 0) {
            return 0;
        }
        if (self->f18 & 1) {
            fn_1_217AA0(self, global->f10, &in, &pan, &span, &ratio);
            in -= 0x3C;
        } else {
            f32 value = self->f10 * self->f14 * self->f08->f10;
            if (!(value > 0.00001f)) {
                value = 0.00001f;
            }
            in = (s32)(200.0f * (f32)fn_80082228(value));
            span = 0x7F;
            pan = (s32)(63.5f * self->f20 + 63.5f);
            f32 scale = self->f1C * self->f54->f5C;
            f32 limit = 4.0f;
            if (scale < 4.0f) {
                limit = scale;
            }
            if (limit > 0.0f) {
                if (!(scale < 4.0f)) {
                    scale = 4.0f;
                }
            } else {
                scale = 0.0f;
            }
            ratio = scale;
        }
        enabled = OSDisableInterrupts() != 0;
        MIXInitChannel(self->f4C, 0, in, -0x3C0, -0x3C0, pan, span, 0);
        Voice* voice = self->f4C;
        voice->f1C |= 0x160000 | 0x102D;
        self->f4C->f140 = 1;
        self->f4C->f146 = 1;
        self->f4C->f148 = 0;
        Info* info = self->f54;
        Voice* dst = self->f4C;
        dst->f1A6 = info->f10;
        dst->f1A8 = info->f12;
        dst->f1AA = info->f14;
        dst->f1AC = info->f16;
        dst->f1AE = info->f18;
        dst->f1B0 = info->f1A;
        dst->f1B2 = info->f1C;
        dst->f1B4 = info->f1E;
        u32* d = (u32*)((u8*)dst + 0x1B2);
        u32* s = (u32*)((u8*)info + 0x1C);
        for (s32 i = 0; i < 4; i++) {
            d[1] = s[1];
            d[2] = s[2];
            d += 2;
            s += 2;
        }
        dst->f1D6 = info->f40;
        dst->f1D8 = info->f42;
        dst->f1DA = info->f44;
        dst->f1DC = info->f46;
        dst->f1DE = info->f48;
        dst->f1E0 = info->f4A;
        dst->f1E2 = info->f4C;
        dst->f1E4 = *(u32*)((u8*)info + 0x4E);
        dst->f1E8 = *(u32*)((u8*)info + 0x52);
        dst->f1EC = info->f56;
        dst->f1EE = info->f58;
        dst->f1F0 = info->f5A;
        self->f4C->f16E = 0;
        AXSetVoiceSrcRatio(self->f4C, ratio);
        self->f4C->f1B2 = self->f50 >> 16;
        self->f4C->f1B4 = self->f50;
        OSRestoreInterrupts(enabled);
        return 1;
    }
    case 5:
        self->f50 = self->f54->f08 * 2 + 2;
        // fallthrough
    case 2: {
        u8 enabled = OSDisableInterrupts() != 0;
        if (self->f4C == 0) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (self->f44 == 2) {
            self->f50 = (self->f4C->f1B2 << 16) | self->f4C->f1B4;
        }
        self->f4C->f146 = 0;
        self->f4C->f1C |= 4;
        MIXReleaseChannel(self->f4C);
        AXFreeVoice(self->f4C);
        self->f4C = 0;
        OSRestoreInterrupts(enabled);
        return 0;
    }
    case 3: {
        self->f50 = self->f54->f08 * 2 + 2;
        s32 enabled = OSDisableInterrupts();
        if (self->f4C == 0) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        self->f4C->f1B2 = self->f50 >> 16;
        self->f4C->f1B4 = self->f50;
        self->f4C->f1C |= 0x10000;
        OSRestoreInterrupts(enabled);
    }
        // fallthrough
    default: {
        u8 enabled = OSDisableInterrupts() != 0;
        if (self->f4C == 0) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (self->f4C->f146 != 1) {
            MIXReleaseChannel(self->f4C);
            AXFreeVoice(self->f4C);
            self->f4C = 0;
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (self->f18 & 1) {
            u32 flags = self->f0C;
            u8 ok = 1;
            u8 go = 1;
            if (!(flags & 1) && !(flags & 2)) {
                ok = 0;
            }
            if (ok == 0 && self->f08->f0C == 0) {
                go = 0;
            }
            if (go != 0 || (flags & 4) || (flags & 0x10) || (flags & 0x20) ||
                (flags & 0x40) || (flags & 0x80) ||
                (global->f10->f08 & 1) || (global->f10->f08 & 2)) {
                s32 in, pan, span;
                f32 ratio;
                fn_1_217AA0(self, global->f10, &in, &pan, &span, &ratio);
                MIXSetInput(self->f4C, in - 0x3C);
                MIXSetPan(self->f4C, pan);
                MIXSetSPan(self->f4C, span);
                AXSetVoiceSrcRatio(self->f4C, ratio);
            }
        } else {
            u32 flags = self->f0C;
            u8 ok = 1;
            u8 go = 1;
            if (!(flags & 1) && !(flags & 2)) {
                ok = 0;
            }
            if (ok == 0 && self->f08->f0C == 0) {
                go = 0;
            }
            if (go != 0) {
                f32 value = self->f10 * self->f14 * self->f08->f10;
                if (!(value > 0.00001f)) {
                    value = 0.00001f;
                }
                MIXSetInput(self->f4C, (s32)(200.0f * (f32)fn_80082228(value)));
            }
            if (self->f0C & 8) {
                MIXSetPan(self->f4C, (s32)(63.5f * self->f20 + 63.5f));
            }
            f32 scale = self->f1C * self->f54->f5C;
            f32 limit = 4.0f;
            if (scale < 4.0f) {
                limit = scale;
            }
            if (limit > 0.0f) {
                if (!(scale < 4.0f)) {
                    scale = 4.0f;
                }
            } else {
                scale = 0.0f;
            }
            AXSetVoiceSrcRatio(self->f4C, scale);
        }
        OSRestoreInterrupts(enabled);
        return 1;
    }
    }
}
