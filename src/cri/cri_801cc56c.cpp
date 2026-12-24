// cri unit .text 0x801CC56C-0x801CC6C8
// CRI ADX audio track: library init/exit, setup parameters and volume.

#include "cri_adxwork.h"

extern "C" {
extern AdxParams lbl_8027F968;
extern float lbl_801EBCA4;
extern float lbl_801EBCA8;
extern float lbl_801EBCAC;
void fn_8019E8A8(void);
void fn_8019E8C0(void);
void fn_80198214(void);
void fn_801982A4(void);
void fn_801DE318(void* dst, int val, int words);
double fn_80082208(double x);
void fn_801A2DB4(void* adxt, int a, int b);
}

extern "C" int fn_801CC56C(void) {
    fn_8019E8A8();
    fn_80198214();
    return 0;
}

extern "C" int fn_801CC594(void) {
    fn_801982A4();
    fn_8019E8C0();
    fn_801DE318(&lbl_8027F968, 0, 7);
    return 0;
}

// Sets the parameters used by the next fn_801CB82C; buffers are 32-byte aligned.
extern "C" void fn_801CC5D0(const AdxParams* p) {
    AdxParams* d = &lbl_8027F968;
    d->w[0] = p->w[0];
    d->w[1] = p->w[1];
    d->w[2] = (p->w[2] + 0x1F) & ~0x1F;
    d->w[3] = p->w[3];
    d->w[4] = p->w[4];
    d->w[5] = p->w[5];
    d->w[6] = (p->w[6] + 0x1F) & ~0x1F;
}

extern "C" void fn_801CC624(void* self, int vol) {
    float g = lbl_801EBCA4 * ((float)fn_80082208((double)vol) - lbl_801EBCA8);
    int hi = (int)(lbl_801EBCAC * g);
    int lo = (int)g;
    fn_801A2DB4(ADXWORK(self)->adxt, hi, lo - hi * 100);
}
