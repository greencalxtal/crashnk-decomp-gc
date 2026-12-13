// REL unit .text 0x217A8C..0x218064: fn_1_217A8C tests the +0x54
// object's +8; fn_1_217AA0 computes distance/pan/gain outputs from
// the AD8E4 vector (frsqrte normalization, clamp to the arg0 range,
// doppler-style ratio); fn_1_217DF8 releases the channel at +0x4C
// under interrupt lock; fn_1_217E6C initializes a voice state from
// arg2's u16 fields; fn_1_218064 frees it.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern "C" {
void AXFreeVoice(u32 channel);
void MIXReleaseChannel(u32 channel);
s32 OSDisableInterrupts();
void OSRestoreInterrupts(u8 level);
void* fn_1_215A04(void* buf, void** holder);
void fn_1_215A34(void* buf, s32 id);
void fn_80058A30(void* arg0);
f64 fn_80082228(f32 v);
void fn_800AD8E4(f32* out, void* a, void* b);
extern void* lbl_1_bss_5D550;
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" s32 fn_1_217A8C(void* arg0) {
    return *(s32*)(*(char**)((char*)arg0 + 0x54) + 8) != 0;
}

extern "C" void fn_1_217AA0(void* arg0_, void* arg1_, s32* arg2, s32* arg3, s32* arg4, f32* arg5) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 vec[3];
    fn_800AD8E4(vec, arg0 + 0x24, arg1 + 0x64);
    f32 lenSq = vec[2] * vec[2] + vec[0] * vec[0] + vec[1] * vec[1];
    f32 len = lenSq;
    if (lenSq > 0.0f) {
        len = sqrtApprox(lenSq);
    }
    f32 lo = *(f32*)(arg0 + 0x3C);
    f32 hi = *(f32*)(arg0 + 0x40);
    f32 clamped;
    if (len > lo) {
        clamped = len;
    } else {
        clamped = lo;
    }
    f32 clamped2;
    if (clamped < hi) {
        if (len > lo) {
            clamped2 = len;
        } else {
            clamped2 = lo;
        }
    } else {
        clamped2 = hi;
    }
    f32 scale = ((hi - clamped2) * (*(f32*)(arg0 + 0x10) * *(f32*)(arg0 + 0x14) * *(f32*)(*(char**)(arg0 + 8) + 0x10))) / (hi - lo);
    if (scale <= 0.00001f) {
        scale = 0.00001f;
    }
    *arg2 = (s32)(200.0f * (f32)fn_80082228(scale));
    *arg3 = 0x40;
    *arg4 = 0x40;
    f32 len2Sq = vec[0] * vec[0] + vec[1] * vec[1];
    f32 len2 = len2Sq;
    if (len2Sq > 0.0f) {
        len2 = sqrtApprox(len2Sq);
    }
    if (len2 > 0.001f) {
        f32 inv = 1.0f / len2;
        *arg3 = (s32)((63.5f * (vec[0] * inv)) + 63.5f);
        *arg4 = (s32)((63.5f * (vec[1] * inv)) + 63.5f);
    }
    f32 gain = *(f32*)(arg0 + 0x1C);
    if (len > 0.001f) {
        f32 inv = 1.0f / len;
        f32 nx = vec[0] * inv;
        f32 ny = vec[1] * inv;
        f32 nz = vec[2] * inv;
        f32 denom = 343.0f + (((nz * *(f32*)(arg0 + 0x38)) + ((nx * *(f32*)(arg0 + 0x30)) + (ny * *(f32*)(arg0 + 0x34)))) * *(f32*)(arg1 + 0x5C));
        f32 numer = 343.0f - (((nz * *(f32*)(arg1 + 0x54)) + ((nx * *(f32*)(arg1 + 0x4C)) + (ny * *(f32*)(arg1 + 0x50)))) * *(f32*)(arg1 + 0x5C));
        gain *= numer / denom;
    }
    f32 scaled = gain * *(f32*)(*(char**)(arg0 + 0x54) + 0x5C);
    f32 result;
    if (scaled < 4.0f) {
        result = scaled > 0.0f ? scaled : 0.0f;
    } else {
        result = 4.0f;
    }
    *arg5 = result;
}

extern "C" void fn_1_217DF8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    u32 channel = *(u32*)(arg0 + 0x4C);
    u8 level = OSDisableInterrupts() != 0;
    if (channel != 0) {
        MIXReleaseChannel(channel);
        AXFreeVoice(*(u32*)(arg0 + 0x4C));
        *(u32*)(arg0 + 0x4C) = 0;
    }
    OSRestoreInterrupts(level);
    fn_80058A30(arg0_);
}

extern "C" s32 fn_1_217E6C(void* arg0_, s32 arg1, void* arg2_, u8 arg3) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    void* holder = lbl_1_bss_5D550;
    *(u32*)(arg0 + 8) = (u32)fn_1_215A04((char*)holder + 0x2C, &lbl_1_bss_5D550);
    if (*(u32*)(arg0 + 8) == 0) {
        return 0;
    }
    *(s32*)(arg0 + 0xC) = arg1;
    *(f32*)(arg0 + 0x5C) = (f32)(*(s32*)(arg2 + 8) / 32000.0f);
    *(u16*)(arg0 + 0x10) = (u16)arg3;
    *(s16*)(arg0 + 0x12) = *(s16*)(arg2 + 0xE);
    u32 v0 = *(u16*)(arg0 + 0x10) != 0 ? *(u32*)(arg0 + 8) : *(u32*)((char*)holder + 0x28);
    u32 t6 = v0 * 2 + 2;
    *(u32*)(arg0 + 0x14) = t6;
    u32 t7 = *(u32*)(arg2 + 0x14) + *(u32*)(arg0 + 8) * 2;
    *(u32*)(arg0 + 0x18) = t7;
    u32 t24 = *(u32*)(arg0 + 8) * 2 + 2;
    *(u32*)(arg0 + 0x1C) = t24;
    *(u16*)(arg0 + 0x20) = *(u16*)(arg2 + 0x1C);
    *(u16*)(arg0 + 0x22) = *(u16*)(arg2 + 0x1E);
    *(u16*)(arg0 + 0x24) = *(u16*)(arg2 + 0x20);
    *(u16*)(arg0 + 0x26) = *(u16*)(arg2 + 0x22);
    *(u16*)(arg0 + 0x28) = *(u16*)(arg2 + 0x24);
    *(u16*)(arg0 + 0x2A) = *(u16*)(arg2 + 0x26);
    *(u16*)(arg0 + 0x2C) = *(u16*)(arg2 + 0x28);
    *(u16*)(arg0 + 0x2E) = *(u16*)(arg2 + 0x2A);
    *(u16*)(arg0 + 0x30) = *(u16*)(arg2 + 0x2C);
    *(u16*)(arg0 + 0x32) = *(u16*)(arg2 + 0x2E);
    *(u16*)(arg0 + 0x34) = *(u16*)(arg2 + 0x30);
    *(u16*)(arg0 + 0x36) = *(u16*)(arg2 + 0x32);
    *(u16*)(arg0 + 0x38) = *(u16*)(arg2 + 0x34);
    *(u16*)(arg0 + 0x3A) = *(u16*)(arg2 + 0x36);
    *(u16*)(arg0 + 0x3C) = *(u16*)(arg2 + 0x38);
    *(u16*)(arg0 + 0x3E) = *(u16*)(arg2 + 0x3A);
    *(u16*)(arg0 + 0x40) = *(u16*)(arg2 + 0x3C);
    *(u16*)(arg0 + 0x42) = *(u16*)(arg2 + 0x3E);
    *(u16*)(arg0 + 0x44) = *(u16*)(arg2 + 0x40);
    *(u16*)(arg0 + 0x46) = *(u16*)(arg2 + 0x42);
    u32 t3 = (u16)(s32)(*(f32*)(arg0 + 0x5C));
    *(u32*)(arg0 + 0x48) = t3;
    *(u32*)(arg0 + 0x4C) = 0;
    *(u16*)(arg0 + 0x50) = 0;
    *(u16*)(arg0 + 0x52) = 0;
    *(u16*)(arg0 + 0x54) = 0;
    *(u16*)(arg0 + 0x56) = *(u16*)(arg2 + 0x44);
    *(u16*)(arg0 + 0x58) = *(u16*)(arg2 + 0x46);
    *(u16*)(arg0 + 0x5A) = *(u16*)(arg2 + 0x48);
    return 1;
}

extern "C" void fn_1_218064(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(u32*)(arg0 + 8) != 0) {
        fn_1_215A34((char*)lbl_1_bss_5D550 + 0x2C, *(s32*)(arg0 + 0xC));
    }
    fn_80058A30(arg0_);
}
