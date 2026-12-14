// REL unit .text 0x2AFAD4..0x2B0678 (carved from auto/tu_2afad4):
// fn_1_2AFAD4 projects two points through the fixed-point matrix at
// mat+0x10 and packs the bounds for fn_1_2AFC68, a bytecode interpreter
// (segment clip tests, a 14-word context plus a 16-entry register file,
// vertex pushes through fn_1_236A84).  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

// Retail rounds the multiply and the -0.5 subtraction separately.
#pragma fp_contract off

extern "C" {
void fn_1_2AFAD4(s32 *out, u8 *mat, f32 *a, f32 *b, void *list, f32 w);
void fn_1_2AFC68(s32 *arg0, s32 *arg1, u8 *arg2);
void *fn_1_23624C();
void fn_1_236A84(void *list, s32 n, s32 elem);
void fn_1_2380DC(void *arg0, const char *fmt, ...);
s32 fn_1_2381A0(s32);

void fn_1_2AFAD4(s32 *out, u8 *mat, f32 *a, f32 *b, void *list, f32 w) {
    s32 local[14];
    f32 s = *(f32 *)(mat + 0x1c);
    f32 px = *(f32 *)(mat + 0x10);
    f32 py = *(f32 *)(mat + 0x14);
    f32 pz = *(f32 *)(mat + 0x18);

    out[0] = (s32)list;
    out[4] = (s32)((a[0] - px) * s - 0.5f);
    out[5] = (s32)((a[1] - py) * s - 0.5f);
    out[6] = (s32)((a[2] - pz) * s - 0.5f);
    out[8] = (s32)((b[0] - px) * s - 0.5f);
    out[9] = (s32)((b[1] - py) * s - 0.5f);
    out[10] = (s32)((b[2] - pz) * s - 0.5f);
    out[7] = (s32)(w * s - 0.5f);
    local[0] = out[4] >> 16;
    local[1] = out[5] >> 16;
    local[2] = out[6] >> 16;
    local[4] = out[8] >> 16;
    local[5] = out[9] >> 16;
    local[6] = out[10] >> 16;
    local[3] = (out[7] >> 16) + 1;
    local[7] = 0;
    local[8] = 0;
    local[9] = 0;
    local[10] = 0;
    local[11] = 0;
    local[12] = 0;
    local[13] = 0;
    fn_1_2AFC68(out, local, mat + 0x20);
}

// The 14-word context is copied to a local shadow on the first write; the
// register opcodes index the same array past word 13 (retail's frame only
// reserves the copied 14 words, so it writes into its own linkage area -
// modelled here with a large enough array).
void fn_1_2AFC68(s32 *arg0, s32 *arg1, u8 *arg2) {
    s32 shadow[29];
    s32 *ctx = arg1;
    u8 *code = arg2;
    s32 i;
    s32 op;
    s32 W;
    s32 a;
    s32 b;
    s32 S;
    s32 m1;
    s32 m2;
    s32 p;
    s32 q;
    s32 t;
    s32 u;
    s32 lim;
    s32 n;
    s32 x;
    s32 y;
    s32 *list;
    s32 count;
    s32 cap;
    s32 *slot;

loop_1:
    op = code[0];
    switch (op) {
    case 0x13:
        W = ctx[3];
        a = ctx[1] + ctx[2];
        b = ctx[5] + ctx[6];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x14:
        W = ctx[3];
        a = ctx[1] + (0xFF - ctx[2]);
        b = ctx[5] + (0xFF - ctx[6]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x15:
        W = ctx[3];
        a = ctx[0] + ctx[2];
        b = ctx[4] + ctx[6];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x16:
        W = ctx[3];
        a = ctx[0] + (0xFF - ctx[2]);
        b = ctx[4] + (0xFF - ctx[6]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x17:
        W = ctx[3];
        a = ctx[0] + ctx[1];
        b = ctx[4] + ctx[5];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x18:
        W = ctx[3];
        a = ctx[0] + (0xFF - ctx[1]);
        b = ctx[4] + (0xFF - ctx[5]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x19:
        W = ctx[3];
        a = ctx[0] + (ctx[1] + ctx[2]);
        b = ctx[4] + (ctx[5] + ctx[6]);
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1A:
        W = ctx[3];
        a = ctx[0] + (ctx[1] + (0xFF - ctx[2]));
        b = ctx[4] + (ctx[5] + (0xFF - ctx[6]));
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1B:
        W = ctx[3];
        a = ctx[0] + ((0xFF - ctx[1]) + ctx[2]);
        b = ctx[4] + ((0xFF - ctx[5]) + ctx[6]);
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1C:
        W = ctx[3];
        a = ctx[0] + ((0xFF - ctx[1]) + (0xFF - ctx[2]));
        b = ctx[4] + ((0xFF - ctx[5]) + (0xFF - ctx[6]));
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x10:
    case 0x11:
    case 0x12:
        a = ctx[op - 16];
        b = ctx[op - 12];
        S = ctx[3];
        m1 = code[1];
        m2 = code[2];
        goto block_rect;
    block_rect:
        code += 4;
        if (b + S >= m2 || a + S >= m2) {
            lim = m1 + S;
            n = code[-1];
            code += n;
            if (a <= lim || b <= lim) {
                fn_1_2AFC68(arg0, ctx, code - n);
            }
        }
        goto loop_1;
    case 0x20:
    case 0x21:
    case 0x22:
        W = ctx[3];
        p = ctx[op - 32];
        q = ctx[op - 28];
        t = code[1];
        code += 3;
        if (q + W >= t || p + W >= t) {
            lim = t + (W + 1);
            n = code[-1];
            code += n;
            if (p <= lim || q <= lim) {
                fn_1_2AFC68(arg0, ctx, code - n);
            }
        }
        goto loop_1;
    case 0x23:
    case 0x24:
    case 0x25: {
        s32 trueLen;
        s32 elseLen;
        u8 *base;
        W = ctx[3];
        p = ctx[op - 35];
        q = ctx[op - 31];
        t = code[2];
        trueLen = (code[3] << 8) + code[4];
        elseLen = (code[5] << 8) + code[6];
        base = code + 7;
        if (q + W < t && p + W < t) {
            code = base + trueLen;
        } else {
            lim = code[1] + W;
            code = base + elseLen;
            if (p <= lim || q <= lim) {
                fn_1_2AFC68(arg0, ctx, base + trueLen);
            }
        }
        goto loop_1;
    }
    case 0x26:
    case 0x27:
    case 0x28:
        W = ctx[3];
        p = ctx[op - 38];
        q = ctx[op - 34];
        t = code[1];
        u = code[2] + W;
        if ((q + W >= t || p + W >= t) && (p <= u || q <= u)) {
            code += 3;
            goto loop_1;
        }
        return;
    case 0x29:
    case 0x2A:
    case 0x2B:
        W = ctx[3];
        p = arg0[op - 37];
        q = arg0[op - 33];
        t = (code[1] << 16) + ((code[2] << 8) + code[3]);
        u = ((code[4] << 16) + ((code[5] << 8) + code[6])) + W;
        if ((q + W >= t || p + W >= t) && (p <= u || q <= u)) {
            code += 7;
            goto loop_1;
        }
        return;
    case 0x5:
        code = code + 2 + code[1];
        goto loop_1;
    case 0x6:
        code = code + 3 + (code[1] << 8) + code[2];
        goto loop_1;
    case 0x7:
        code = code + 4 + (code[1] << 16) + (code[2] << 8) + code[3];
        goto loop_1;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
        shadow[8] = (code[1] + ctx[8]) << op;
        shadow[9] = (code[2] + ctx[9]) << op;
        shadow[10] = (code[3] + ctx[10]) << op;
        shadow[11] = ctx[11] + op;
        i = 0x10 - shadow[11];
        shadow[0] = (arg0[4] >> i) - shadow[8];
        shadow[1] = (arg0[5] >> i) - shadow[9];
        shadow[2] = (arg0[6] >> i) - shadow[10];
        shadow[4] = (arg0[8] >> i) - shadow[8];
        shadow[5] = (arg0[9] >> i) - shadow[9];
        shadow[6] = (arg0[10] >> i) - shadow[10];
        shadow[3] = (arg0[7] >> i) + 1;
        shadow[12] = ctx[12];
        ctx = shadow;
        code += 4;
        goto loop_1;
    case 0x9:
        n = code[1];
        if (ctx != shadow) {
            shadow[0] = ctx[0];
            shadow[1] = ctx[1];
            shadow[2] = ctx[2];
            shadow[3] = ctx[3];
            shadow[4] = ctx[4];
            shadow[5] = ctx[5];
            shadow[6] = ctx[6];
            shadow[7] = ctx[7];
            shadow[8] = ctx[8];
            shadow[9] = ctx[9];
            shadow[10] = ctx[10];
            shadow[11] = ctx[11];
            shadow[12] = ctx[12];
            shadow[13] = ctx[13];
            ctx = shadow;
        }
        code += 2;
        shadow[12] += n;
        goto loop_1;
    case 0xA:
        n = (code[1] << 8) + code[2];
        if (ctx != shadow) {
            shadow[0] = ctx[0];
            shadow[1] = ctx[1];
            shadow[2] = ctx[2];
            shadow[3] = ctx[3];
            shadow[4] = ctx[4];
            shadow[5] = ctx[5];
            shadow[6] = ctx[6];
            shadow[7] = ctx[7];
            shadow[8] = ctx[8];
            shadow[9] = ctx[9];
            shadow[10] = ctx[10];
            shadow[11] = ctx[11];
            shadow[12] = ctx[12];
            shadow[13] = ctx[13];
            ctx = shadow;
        }
        code += 3;
        shadow[12] += n;
        goto loop_1;
    case 0xB:
        n = (s32)(((u32)code[1] << 24) | ((u32)code[2] << 16) | ((u32)code[3] << 8) | (u32)code[4]);
        if (ctx != shadow) {
            shadow[0] = ctx[0];
            shadow[1] = ctx[1];
            shadow[2] = ctx[2];
            shadow[3] = ctx[3];
            shadow[4] = ctx[4];
            shadow[5] = ctx[5];
            shadow[6] = ctx[6];
            shadow[7] = ctx[7];
            shadow[8] = ctx[8];
            shadow[9] = ctx[9];
            shadow[10] = ctx[10];
            shadow[11] = ctx[11];
            shadow[12] = ctx[12];
            shadow[13] = ctx[13];
            ctx = shadow;
        }
        code += 5;
        shadow[12] = n;
        goto loop_1;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
        n = code[1];
        if (ctx != shadow) {
            shadow[0] = ctx[0];
            shadow[1] = ctx[1];
            shadow[2] = ctx[2];
            shadow[3] = ctx[3];
            shadow[4] = ctx[4];
            shadow[5] = ctx[5];
            shadow[6] = ctx[6];
            shadow[7] = ctx[7];
            shadow[8] = ctx[8];
            shadow[9] = ctx[9];
            shadow[10] = ctx[10];
            shadow[11] = ctx[11];
            shadow[12] = ctx[12];
            shadow[13] = ctx[13];
            ctx = shadow;
        }
        code += 2;
        shadow[13 + (op - 0x60)] = n;
        goto loop_1;
    case 0x50:
        x = code[1];
        goto block_push;
    case 0x51:
        x = (code[1] << 8) + code[2];
        goto block_push;
    case 0x52:
        x = (code[1] << 16) + ((code[2] << 8) + code[3]);
        goto block_push;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
        x = op - 0x30;
        goto block_push;
    block_push:
        x += ctx[12];
        y = ctx[13];
        list = (s32 *)arg0[0];
        count = list[1];
        cap = list[2];
        if (count == (cap & 0x7FFFFFFF)) {
            fn_1_236A84(list, count != 0 ? count * 2 : 1, 8);
        }
        count = list[1];
        slot = (s32 *)list[0] + count * 2;
        list[1] = count + 1;
        slot[0] = x;
        slot[1] = y;
        return;
    default:
        fn_1_2380DC((void *)((char *)fn_1_23624C() + 8), "unknown command %i\n", op);
        fn_1_2381A0((s32)(u32)((char *)fn_1_23624C() + 8));
        *(u32 *)0 = 0;
        break;
    }
}
}
