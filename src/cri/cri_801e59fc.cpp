extern "C" {

extern const float lbl_801EDC78;

// inverse of a 3x3 row-major matrix
void fn_801E59FC(const float* m, float* out) {
    float m00 = m[0], m01 = m[1], m02 = m[2];
    float m10 = m[3], m11 = m[4], m12 = m[5];
    float m20 = m[6], m21 = m[7], m22 = m[8];
    float det = (m00 * m11 * m22 + m01 * m12 * m20 + m02 * m10 * m21)
              - (m00 * m12 * m21 + m01 * m10 * m22 + m02 * m11 * m20);
    float c0 = (m11 * m22 - m12 * m21) / det;
    float c1 = (m02 * m21 - m01 * m22) / det;
    float c2 = (m01 * m12 - m02 * m11) / det;
    float c3 = (m12 * m20 - m10 * m22) / det;
    float c4 = (m00 * m22 - m02 * m20) / det;
    float c5 = (m02 * m10 - m00 * m12) / det;
    float c6 = (m10 * m21 - m11 * m20) / det;
    float c7 = (m01 * m20 - m00 * m21) / det;
    float c8 = (m00 * m11 - m01 * m10) / det;
    out[0] = lbl_801EDC78 * c0;
    out[1] = lbl_801EDC78 * c1;
    out[2] = lbl_801EDC78 * c2;
    out[3] = lbl_801EDC78 * c3;
    out[4] = lbl_801EDC78 * c4;
    out[5] = lbl_801EDC78 * c5;
    out[6] = lbl_801EDC78 * c6;
    out[7] = lbl_801EDC78 * c7;
    out[8] = lbl_801EDC78 * c8;
}

#pragma optimize_for_size off
// builds the three 256-entry conversion curves
void fn_801E5B84(unsigned char* a, unsigned char* b, unsigned char* c) {
    int i;
    int j;
    int k;
    int v = 0;
    for (i = 0; i < 0x10; i += 2) {
        a[i] = v;
        v++;
        a[i + 1] = v;
        v += 2;
    }
    for (; i < 0xb0; i += 2) {
        a[i] = v;
        a[i + 1] = v;
        v++;
    }
    for (; i < 0xc0; i++) {
        a[i] = v;
        v++;
    }
    for (; i < 0x100; i++) {
        a[i] = v < 0xff ? v : 0xff;
        v += 2;
    }

    i = 0x80;
    v = 0x80;
    for (j = 0; j < 8; j++) {
        for (k = 0; k < 3; k++) {
            b[i] = c[i] = v;
            i--;
        }
        v--;
    }
    int acc = i * v;
    for (k = i; k >= 0; k--) {
        b[k] = c[k] = acc / i;
        acc -= v;
    }

    i = 0x80;
    v = 0x80;
    for (j = 0; j < 8; j++) {
        for (k = 0; k < 3; k++) {
            b[i] = c[i] = v;
            i++;
        }
        v++;
    }
    for (k = i; k <= 0xff; k++) {
        b[k] = c[k] = v + (0xff - v) * (k - i) / (0xff - i);
    }
}

}
