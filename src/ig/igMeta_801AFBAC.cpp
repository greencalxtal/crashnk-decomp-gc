// Engine unit .text 0x801AFBAC..0x801B0964: CRI DCT/GC codec helpers
// (retail version string at lbl_801EB7F8: "CRI DCT/GC Ver.1.803 ...").
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The paired-single transform in fn_801B00B0 is written
// lane by lane in scalar C (same operations, one lane at a time), and the
// GQR7 s16 quantize stores become a truncating cast after the +/-0.5
// rounding bias, so this unit is Equivalent, not Matching.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igF64 f64;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;
typedef igS8 s8;
typedef igS16 s16;

extern "C" {
extern void* memset(void* dst, int value, unsigned long size);
extern double cos(double x);

// 8x8 DCT matrix (row major) followed by its transpose, plus a pointer
// slot at +0x400 that fn_801AFE88 fills with the version string address
// (retail object is 0x408 bytes: 128 doubles + that slot).
extern double lbl_80279770[129];
extern void* lbl_80279B78;
extern s32 lbl_80279B80;
// Inverse-transform table built by fn_801B046C: 64 doubles in, 4096 floats out.
extern double lbl_80279B88[64];
extern float lbl_80279D88[4096];
// Retail rodata (owned by the auto rodata unit, not defined here).
extern const char lbl_801EB7F8[];
extern const double lbl_801EB850[8];

extern const char* fn_801AFF88(void);
}

// ---------------------------------------------------------------------------
// Index shuffle shared by fn_801AFF9C, fn_801B046C and fn_801B06E4.
// Retail inlines the compiler's divmod-by-8 sequence for one expression;
// spelled out, for v >= 0 (every in-unit caller): with q = v/8 and
// r = v%8, the result is q*8 + (r == 0 ? 0 : 2*(8-r)) when q is even and
// (q-1)*8 + (r == 0 ? 1 : 2*(8-r)+1) when q is odd -- a permutation of
// 0..63 for v in 0..63. The code below follows the retail instruction
// sequence step for step (including the srawi carry into addze), and the
// retail trap loop when the result leaves [0, 256).
static s32 dct_index(s32 v) {
    u32 uv = (u32)v;
    s32 sign = (v < 0) ? 1 : 0;
    // Arithmetic >>3, then addze of the srawi carry (sign bit AND the
    // last bit shifted out, bit 2).
    s32 q = (v >= 0) ? v / 8 : -((s32)(0u - uv) + 7) / 8;
    s32 r8 = q + ((sign && (uv & 4u)) ? 1 : 0);
    // sign - (v << 29), rotated left 3.
    u32 x = (u32)sign - (uv << 29);
    x = (x << 3) | (x >> 29);
    s32 r5 = (x & 0x80000000u) ? (s32)((long long)x - 4294967296ll) : (s32)x;
    r5 += sign;
    if ((r8 & 1) == 0) {
        r5 <<= 1;
    } else {
        r5 = (r5 << 1) + 1;
        r8 -= 1;
    }
    s32 res = r5 + (r8 << 3);
    if (res < 0 || res >= 256) {
        for (;;) {
        }
    }
    return res;
}

// Truncating float -> s16 with saturation, as the GQR7 psq_st stores do
// (after the caller adds the +/-0.5 rounding bias).
static s16 quantize_s16(f32 x) {
    if (x > 32767.0f) {
        return 32767;
    }
    if (x < -32768.0f) {
        return -32768;
    }
    return (s16)x;
}

// ---------------------------------------------------------------------------
// fn_801AFBAC: out = (a * mat) then a second multiply by mat, the second
// result stored transposed. mat is the 8x8 matrix built by fn_801AFE88.
extern "C" void fn_801AFBAC(const double* a, double* out, const double* mat) {
    double tmp[64];
    s32 i, j, k;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            double acc = 0.0;
            for (k = 0; k < 8; k++) {
                acc += mat[k * 8 + j] * a[i * 8 + k];
            }
            tmp[i * 8 + j] = acc;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            double acc = 0.0;
            for (k = 0; k < 8; k++) {
                acc += mat[k * 8 + j] * tmp[k * 8 + i];
            }
            out[j * 8 + i] = acc;
        }
    }
}

// fn_801AFE60: same multiply with the built-in matrix.
extern "C" void fn_801AFE60(double* a, double* out) {
    fn_801AFBAC(a, out, lbl_80279770);
}

// fn_801AFE88: build the 8x8 DCT matrix and its transpose at
// lbl_80279770. Row scale is sqrt(2)/4 for row 0 and 0.5 otherwise;
// entry (i, j) is scale * cos(i * (pi/8) * (j + 0.5)).
extern "C" void fn_801AFE88(void) {
    double* mat = lbl_80279770;
    double* matT = lbl_80279770 + 64;
    s32 i, j;
    *(void**)((char*)lbl_80279770 + 0x400) = (void*)fn_801AFF88();
    for (i = 0; i < 8; i++) {
        double scale = (i == 0) ? 0.3535533905932738 : 0.5;
        double angle = 0.39269908169872414 * (double)i;
        for (j = 0; j < 8; j++) {
            double v = scale * cos(angle * (0.5 + (double)j));
            mat[i * 8 + j] = v;
            matT[j * 8 + i] = v;
        }
    }
}

// fn_801AFF88: publish the version string address and return it.
// Retail calls it (fn_801AFE88, fn_801B07E8); keep the call.
#pragma dont_inline on
extern "C" const char* fn_801AFF88(void) {
    const char* s = lbl_801EB7F8;
    lbl_80279B78 = (void*)s;
    return s;
}
#pragma dont_inline reset

// fn_801AFF9C: rewrite 32 byte pairs (64 bytes) through dct_index.
extern "C" void fn_801AFF9C(const u8* src, u8* dst) {
    s32 i;
    for (i = 0; i < 64; i++) {
        dst[i] = (u8)dct_index((s8)src[i]);
    }
}

// ---------------------------------------------------------------------------
// Channel work block consumed by fn_801B00B0 (offsets traced in the asm).
struct CriDctWork {
    s8 flags[6];
    u8 pad0[0x28 - 6];
    s32 channelMask;
    float* input;
    s16** outputs;
    u8 pad1[0x48 - 0x34];
    float* temp;
};

// First paired stage of fn_801B00B0: 64 input floats -> 64 temp floats,
// in blocks of 16 (8 pairs). Constants are the retail .data pairs at
// lbl_8022D7C8: sqrt(2), 2.6131260..., 1.0823922..., 0.7653668...
static void dct_stage1(const float* in, float* out) {
    s32 block, lane;
    for (block = 0; block < 64; block += 16) {
        for (lane = 0; lane < 2; lane++) {
            float f0 = in[block + 0 + lane];
            float f7 = in[block + 2 + lane];
            float f8 = in[block + 4 + lane];
            float f9 = in[block + 6 + lane];
            float f10 = in[block + 8 + lane];
            float f11 = in[block + 10 + lane];
            float f12 = in[block + 12 + lane];
            float f13 = in[block + 14 + lane];
            float t;
            float f31 = f8 - f12;
            f12 = f8 + f12;
            f8 = f0 - f10;
            t = f31 * 1.4142135381698608f;
            f31 = t;
            f10 = f0 + f10;
            f31 = f31 - f12;
            f0 = f10 - f12;
            f12 = f10 + f12;
            f10 = f8 - f31;
            f31 = f8 + f31;
            f8 = f11 - f9;
            f9 = f11 + f9;
            f11 = f7 - f13;
            f13 = f7 + f13;
            f7 = f13 - f9;
            f9 = f13 + f9;
            f13 = f8 - f11;
            t = f11 * 1.0823922157287598f;
            f11 = t;
            t = f8 * 2.613126039505005f;
            f8 = t;
            t = f13 * 0.7653668522834778f;
            f13 = t;
            t = f7 * 1.4142135381698608f;
            f7 = t;
            f11 = f11 - f13;
            f8 = f8 - f13;
            f13 = f12 - f9;
            f11 = f11 - f9;
            f9 = f12 + f9;
            f7 = f7 - f11;
            f12 = f31 - f11;
            f11 = f31 + f11;
            f8 = f8 - f7;
            f31 = f0 - f8;
            f8 = f0 + f8;
            f0 = f10 - f7;
            f7 = f10 + f7;
            out[block + lane * 8 + 0] = f9;
            out[block + lane * 8 + 1] = f11;
            out[block + lane * 8 + 2] = f7;
            out[block + lane * 8 + 3] = f8;
            out[block + lane * 8 + 4] = f31;
            out[block + lane * 8 + 5] = f0;
            out[block + lane * 8 + 6] = f12;
            out[block + lane * 8 + 7] = f13;
        }
    }
}

// Second stage: 64 temp floats -> 64 s16 samples. Loads stride 8 floats
// from a base that steps 2 floats per block; each result gets the
// +/-0.5 rounding bias (ps_sel on the sign) before the s16 store.
static void dct_stage2(const float* in, s16* out) {
    s32 block, lane;
    for (block = 0; block < 8; block += 2) {
        for (lane = 0; lane < 2; lane++) {
            float f0 = in[block + 0 + lane];
            float f11 = in[block + 8 + lane];
            float f12 = in[block + 16 + lane];
            float f9 = in[block + 24 + lane];
            float f31 = in[block + 32 + lane];
            float f8 = in[block + 40 + lane];
            float f13 = in[block + 48 + lane];
            float f7 = in[block + 56 + lane];
            float t;
            float f10 = f12 - f13;
            f13 = f12 + f13;
            f12 = f0 - f31;
            t = f10 * 1.4142135381698608f;
            f10 = t;
            f31 = f0 + f31;
            f10 = f10 - f13;
            f0 = f31 - f13;
            f13 = f31 + f13;
            f31 = f12 - f10;
            f10 = f12 + f10;
            f12 = f8 - f9;
            f9 = f8 + f9;
            f8 = f11 - f7;
            f7 = f11 + f7;
            f11 = f7 - f9;
            f9 = f7 + f9;
            f7 = f12 - f8;
            t = f8 * 1.0823922157287598f;
            f8 = t;
            t = f12 * 2.613126039505005f;
            f12 = t;
            t = f7 * 0.7653668522834778f;
            f7 = t;
            t = f11 * 1.4142135381698608f;
            f11 = t;
            f8 = f8 - f7;
            f12 = f12 - f7;
            f7 = f13 - f9;
            f8 = f8 - f9;
            f9 = f13 + f9;
            f11 = f11 - f8;
            f13 = f10 - f8;
            f8 = f10 + f8;
            f12 = f12 - f11;
            f10 = f0 - f12;
            f12 = f0 + f12;
            f0 = f31 - f11;
            f11 = f31 + f11;
            out[block + 0 + lane] = quantize_s16(f9 + ((f9 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 8 + lane] = quantize_s16(f8 + ((f8 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 16 + lane] = quantize_s16(f11 + ((f11 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 24 + lane] = quantize_s16(f12 + ((f12 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 32 + lane] = quantize_s16(f10 + ((f10 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 40 + lane] = quantize_s16(f0 + ((f0 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 48 + lane] = quantize_s16(f13 + ((f13 >= 0.0f) ? 0.5f : -0.5f));
            out[block + 56 + lane] = quantize_s16(f7 + ((f7 >= 0.0f) ? 0.5f : -0.5f));
        }
    }
}

// fn_801B00B0: decode up to 6 channels. channelMask is doubled each
// channel and a channel runs only while it is still negative (the
// -1 caller therefore processes all six). A zero flag byte fills the
// channel output with one rounded sample; otherwise the two-stage
// transform above runs from the channel's 64 input floats.
extern "C" void fn_801B00B0(CriDctWork* work, s32 channelMask) {
    s32 ch;
    for (ch = 0; ch < 6; ch++) {
        if (channelMask < 0) {
            s16* out = work->outputs[ch];
            float* in = work->input + ch * 64;
            if (work->flags[ch] == 0) {
                float v = in[0];
                s16 s = quantize_s16(v + ((v < 0.0f) ? -0.5f : 0.5f));
                s32 i;
                for (i = 0; i < 64; i++) {
                    out[i] = s;
                }
            } else {
                dct_stage1(in, work->temp);
                dct_stage2(work->temp, out);
            }
        }
        channelMask <<= 1;
    }
}

// fn_801B008C: decode with the mask stored in the work block.
// Retail wrappers are thin calls; keep the transform out of them.
#pragma dont_inline on
extern "C" void fn_801B008C(CriDctWork* work) {
    fn_801B00B0(work, work->channelMask);
}

// fn_801B0438: decode all channels.
extern "C" void fn_801B0438(CriDctWork* work) {
    fn_801B00B0(work, -1);
}
#pragma dont_inline reset

// fn_801B045C: GQR7 = s16 quantize (type 7 in both fields), used by the
// psq_st stores in retail fn_801B00B0. Scalar builds quantize in C.
extern "C" void fn_801B045C(void) {
#if defined(__MWERKS__)
    asm {
        li r0, 7
        oris r0, r0, 7
        mtspr GQR7, r0
    }
#endif
}

// fn_801B046C: build the float inverse table at lbl_80279D88. For each
// v in 0..63 a diagonal vector (1/table[v] at v, else 0) is multiplied
// through fn_801AFE60 and the 64 results are stored, as floats, in the
// dct_index(v) row of the table.
extern "C" void fn_801B046C(void) {
    double diag[64];
    double result[64];
    s32 v, i;
    memset(lbl_80279D88, 0, 0x4000);
    fn_801AFE88();
    for (v = 0; v < 64; v++) {
        float* row;
        for (i = 0; i < 64; i++) {
            diag[i] = (i == v) ? 1.0 / lbl_80279B88[i] : 0.0;
        }
        fn_801AFE60(diag, result);
        row = lbl_80279D88 + dct_index(v) * 64;
        for (i = 0; i < 64; i++) {
            row[i] = (float)result[i];
        }
    }
}

// fn_801B06BC: zero 0x54 bytes at the argument.
extern "C" void fn_801B06BC(void* dst) {
    memset(dst, 0, 0x54);
}

// fn_801B06E4: scatter the 64-entry double table to floats at
// dct_index(i) positions of out.
extern "C" void fn_801B06E4(float* out) {
    s32 i;
    for (i = 0; i < 64; i++) {
        out[dct_index(i)] = (float)lbl_80279B88[i];
    }
}

// fn_801B07E8: publish the version string, fill lbl_80279B88 with the
// outer product of the DCT row constants (lbl_801EB850) against
// themselves in 16-entry blocks, then build the inverse table.
extern "C" void fn_801B07E8(void) {
    const double* src = lbl_801EB850;
    s32 i, j;
    lbl_80279B80 = (s32)(u32)(unsigned long)(const void*)fn_801AFF88();
    for (i = 0; i < 4; i++) {
        double a = src[i * 2];
        double b = src[i * 2 + 1];
        for (j = 0; j < 8; j++) {
            lbl_80279B88[i * 16 + j] = a * src[j];
        }
        for (j = 0; j < 8; j++) {
            lbl_80279B88[i * 16 + 8 + j] = b * src[j];
        }
    }
    fn_801B046C();
}
