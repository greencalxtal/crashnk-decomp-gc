// Dolphin SDK: MTX helpers at 0x8016D468..0x8016D79C (PSMTX* and C_MTXOrtho).
//
// Equivalent unit: retail implements these with paired-singles code (psq_l /
// psq_st, ps_madds, fres plus one Newton step in PSMTXInverse). This C does the
// same arithmetic and produces the same values, but not the same instruction
// stream, so it does not byte-match. Constants were read from the retail
// .sdata2 (1.0, 0.0, 2.0, -1.0 for C_MTXOrtho).
//
// Retail reads every source element before it writes, so PSMTXConcat and
// PSMTXInverse are safe when the output aliases an input.
#include <dolphin/mtx.h>

void PSMTXIdentity(Mtx m)
{
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
}

void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab)
{
    Mtx tmp;
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
        tmp[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
        tmp[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
        tmp[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3];
    }

    for (i = 0; i < 3; i++) {
        ab[i][0] = tmp[i][0];
        ab[i][1] = tmp[i][1];
        ab[i][2] = tmp[i][2];
        ab[i][3] = tmp[i][3];
    }
}

void PSMTXTranspose(const Mtx src, Mtx xPose)
{
    xPose[0][0] = src[0][0]; xPose[0][1] = src[1][0]; xPose[0][2] = src[2][0]; xPose[0][3] = 0.0f;
    xPose[1][0] = src[0][1]; xPose[1][1] = src[1][1]; xPose[1][2] = src[2][1]; xPose[1][3] = 0.0f;
    xPose[2][0] = src[0][2]; xPose[2][1] = src[1][2]; xPose[2][2] = src[2][2]; xPose[2][3] = 0.0f;
}

// Returns 1 and writes the inverse, or 0 and leaves inv untouched when the
// 3x3 part is singular (retail: `ps_cmpo0` against zero, then `li r3,0`).
// Retail refines fres with one Newton step; 1.0f / det is used here, so the
// last bit can differ.
u32 PSMTXInverse(const Mtx src, Mtx inv)
{
    f32 s00 = src[0][0], s01 = src[0][1], s02 = src[0][2], s03 = src[0][3];
    f32 s10 = src[1][0], s11 = src[1][1], s12 = src[1][2], s13 = src[1][3];
    f32 s20 = src[2][0], s21 = src[2][1], s22 = src[2][2], s23 = src[2][3];
    f32 det;
    f32 invDet;
    f32 r00, r01, r02, r10, r11, r12, r20, r21, r22;

    det = s00 * (s11 * s22 - s12 * s21)
        + s01 * (s12 * s20 - s10 * s22)
        + s02 * (s10 * s21 - s11 * s20);
    if (det == 0.0f) {
        return 0;
    }
    invDet = 1.0f / det;

    // inverse 3x3 = adjugate / det
    r00 = (s11 * s22 - s12 * s21) * invDet;
    r01 = (s02 * s21 - s01 * s22) * invDet;
    r02 = (s01 * s12 - s02 * s11) * invDet;
    r10 = (s12 * s20 - s10 * s22) * invDet;
    r11 = (s00 * s22 - s02 * s20) * invDet;
    r12 = (s02 * s10 - s00 * s12) * invDet;
    r20 = (s10 * s21 - s11 * s20) * invDet;
    r21 = (s01 * s20 - s00 * s21) * invDet;
    r22 = (s00 * s11 - s01 * s10) * invDet;

    inv[0][0] = r00; inv[0][1] = r01; inv[0][2] = r02;
    inv[1][0] = r10; inv[1][1] = r11; inv[1][2] = r12;
    inv[2][0] = r20; inv[2][1] = r21; inv[2][2] = r22;

    // translation column: -(inv3x3 * t)
    inv[0][3] = -(r00 * s03 + r01 * s13 + r02 * s23);
    inv[1][3] = -(r10 * s03 + r11 * s13 + r12 * s23);
    inv[2][3] = -(r20 * s03 + r21 * s13 + r22 * s23);

    return 1;
}

void PSMTXTrans(Mtx m, f32 xT, f32 yT, f32 zT)
{
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = xT;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = yT;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = zT;
}

void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS)
{
    m[0][0] = xS;   m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = yS;   m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = zS;   m[2][3] = 0.0f;
}

// Orthographic projection (retail name C_MTXOrtho; the address had no name
// before this unit). The z row is the retail arithmetic as read from the asm:
// m[2][2] = -1/(f-n) and m[2][3] = -f/(f-n), not the textbook -(f+n)/(f-n).
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f)
{
    f32 rl = 1.0f / (r - l);
    f32 tb = 1.0f / (t - b);
    f32 fn = 1.0f / (f - n);

    m[0][0] = 2.0f * rl;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = -(r + l) * rl;

    m[1][0] = 0.0f;
    m[1][1] = 2.0f * tb;
    m[1][2] = 0.0f;
    m[1][3] = -(t + b) * tb;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f * fn;
    m[2][3] = -f * fn;

    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}
