// REL unit .text 0x2B06A8..0x2B0FDC (carved from auto/tu_2b06a8):
// fn_1_2B06A8 projects a 4-component point through the fixed-point matrix at
// mat+0x10 and packs the bounds for fn_1_2B07C4, a bytecode interpreter
// (segment clip tests, a 10-word context, a 16-entry register file and
// vertex pushes through fn_1_236A84).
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
#pragma use_lmw_stmw on

extern "C" {
void fn_1_2B06A8(s32 *out, u8 *mat, f32 *a, void *list);
void fn_1_2B07C4(s32 *arg0, s32 *arg1, u8 *arg2);
void *fn_1_23624C();
void fn_1_236A84(void *list, s32 n, s32 elem);
void fn_1_2380DC(void *arg0, const char *fmt, ...);
s32 fn_1_2381A0(s32);

void fn_1_2B06A8(s32 *out, u8 *mat, f32 *a, void *list) {
    s32 local[10];
    f32 s = *(f32 *)(mat + 0x1c);
    f32 px = *(f32 *)(mat + 0x10);
    f32 py = *(f32 *)(mat + 0x14);
    f32 pz = *(f32 *)(mat + 0x18);

    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f0 = (a[0] - px) * s - 0.5f;
    f1 = (a[1] - py) * s - 0.5f;
    f2 = (a[2] - pz) * s - 0.5f;
    f3 = a[3] * s - 0.5f;
    out[0] = (s32)list;
    out[4] = (s32)f0;
    out[5] = (s32)f1;
    out[6] = (s32)f2;
    out[7] = (s32)f3 + 1;
    local[0] = out[4] >> 16;
    local[1] = out[5] >> 16;
    local[2] = out[6] >> 16;
    local[3] = (out[7] >> 16) + 1;
    local[4] = 0;
    local[5] = 0;
    local[6] = 0;
    local[7] = 0;
    local[8] = 0x10;
    local[9] = 0;
    fn_1_2B07C4(out, local, mat + 0x20);
}

// The 10-word context is copied to a local shadow on the first write; the
// register opcodes index the same array past word 9 (retail's frame only
// reserves the copied words, so it writes into its own linkage area -
// modelled here with pointer stores past the array).
void fn_1_2B07C4(s32 *arg0, s32 *arg1, u8 *arg2) {
    s32 shadow[10];
    s32 *ctx = arg1;
    u8 *code = arg2;
    s32 op;
    s32 W;
    s32 a;
    s32 S;
    s32 m1;
    s32 m2;
    s32 p;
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
    s32 i;

loop_1:
    op = code[0];
    switch (op) {
    case 0x13:
        W = ctx[3];
        a = ctx[1] + ctx[2];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x14:
        W = ctx[3];
        a = ctx[1] + (0xFF - ctx[2]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x15:
        W = ctx[3];
        a = ctx[0] + ctx[2];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x16:
        W = ctx[3];
        a = ctx[0] + (0xFF - ctx[2]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x17:
        W = ctx[3];
        a = ctx[0] + ctx[1];
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x18:
        W = ctx[3];
        a = ctx[0] + (0xFF - ctx[1]);
        S = W + ((W >> 1) + 1);
        m1 = code[1] * 2;
        m2 = code[2] * 2;
        goto block_rect;
    case 0x19:
        W = ctx[3];
        a = ctx[0] + (ctx[1] + ctx[2]);
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1A:
        W = ctx[3];
        a = ctx[0] + (ctx[1] + (0xFF - ctx[2]));
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1B:
        W = ctx[3];
        a = ctx[0] + ((0xFF - ctx[1]) + ctx[2]);
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x1C:
        W = ctx[3];
        a = ctx[0] + ((0xFF - ctx[1]) + (0xFF - ctx[2]));
        S = W * 4;
        m1 = code[1] * 3;
        m2 = code[2] * 3;
        goto block_rect;
    case 0x10:
    case 0x11:
    case 0x12:
        a = ctx[op - 0x10];
        S = ctx[3];
        m1 = code[1];
        m2 = code[2];
        goto block_rect;
    block_rect:
        code += 4;
        if (a + S >= m2) {
            lim = m1 + S;
            n = code[-1];
            code += n;
            if (a <= lim) {
                fn_1_2B07C4(arg0, ctx, code - n);
            }
        }
        goto loop_1;
    case 0x20:
    case 0x21:
    case 0x22:
        p = ctx[op - 0x20];
        W = ctx[3];
        code += 3;
        if (p + W >= code[-2]) {
            lim = code[-2] + (W + 1);
            n = code[-1];
            code += n;
            if (p <= lim) {
                fn_1_2B07C4(arg0, ctx, code - n);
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
        p = ctx[op - 0x23];
        t = code[2];
        trueLen = (code[3] << 8) + code[4];
        elseLen = (code[5] << 8) + code[6];
        base = code + 7;
        if (p + W < t) {
            code = base + trueLen;
            goto loop_1;
        }
        lim = code[1] + W;
        code = base + elseLen;
        if (p <= lim) {
            fn_1_2B07C4(arg0, ctx, base + trueLen);
        }
        goto loop_1;
    }
    case 0x26:
    case 0x27:
    case 0x28:
        p = ctx[op - 0x26];
        W = ctx[3];
        if (p + W < code[1]) {
            return;
        }
        if (p > code[2] + W) {
            return;
        }
        code += 3;
        goto loop_1;
    case 0x29:
    case 0x2A:
    case 0x2B:
        p = arg0[op - 0x29];
        W = arg0[7];
        t = (code[1] << 16) + ((code[2] << 8) + code[3]);
        u = ((code[4] << 16) + ((code[5] << 8) + code[6])) + W;
        if (p + W < t) {
            return;
        }
        if (p > u) {
            return;
        }
        code += 7;
        goto loop_1;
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
        i = ctx[8] - op;
        shadow[4] = (code[1] + ctx[4]) << op;
        shadow[0] = (arg0[4] >> i) - shadow[4];
        shadow[5] = (code[2] + ctx[5]) << op;
        shadow[1] = (arg0[5] >> i) - shadow[5];
        shadow[6] = (code[3] + ctx[6]) << op;
        shadow[2] = (arg0[6] >> i) - shadow[6];
        shadow[7] = ctx[7];
        shadow[3] = (arg0[7] >> i) + 1;
        shadow[9] = ctx[9];
        shadow[8] = i;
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
            ctx = shadow;
        }
        code += 2;
        shadow[7] += n;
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
            ctx = shadow;
        }
        code += 3;
        shadow[7] += n;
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
            ctx = shadow;
        }
        code += 5;
        shadow[7] = n;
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
        x += ctx[7];
        y = ctx[9];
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
            ctx = shadow;
        }
        code += 2;
        *(shadow + 9 + (op - 0x60)) = n;
        goto loop_1;
    default:
        fn_1_2380DC((void *)((char *)fn_1_23624C() + 8), "unknown command %i\n", op);
        fn_1_2381A0((s32)(u32)((char *)fn_1_23624C() + 8));
        *(u32 *)0 = 0;
        return;
    }
}
}
