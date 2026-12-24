// cri unit .text 0x8019DE44-0x8019E02C
// ADX prediction coefficients (4.12 fixed point) for a high-pass cutoff and sample rate.

#include "include/fake_tgmath.h"

extern "C" {
void fn_8019DE44(int cutoff, int rate, short* c0, short* c1) {
    float z = cos(6.2831855f * cutoff / rate);
    float a = sqrtf(2.0f) - z;
    float b = sqrtf(2.0f) - 1.0f;
    float c = (a - sqrtf((a + b) * (a - b))) / b;
    *c0 = 4096.0f * (2.0f * c);
    *c1 = 4096.0f * (-c * c);
}
}
