// cri unit .text 0x8019C3AC-0x8019C4C4
// Small accessors and state changes of the ADX header decoder.

#include "include/cri_adxb.h"

extern "C" {
void fn_801A5270(void* dec);
void fn_801A5288(void* dec);

int fn_8019C3AC(Adxb* p) {
    return p->x90;
}

int fn_8019C3B4(Adxb* p) {
    return p->x94;
}

void fn_8019C3BC(Adxb* p) {
    if (p->state == 3) {
        fn_801A5270(p->dec);
        p->x8C = 0;
        p->state = 0;
    }
}

void fn_8019C404(Adxb* p) {
    fn_801A5288(p->dec);
    p->state = 0;
}

void fn_8019C43C(Adxb* p) {
    if (p->state == 0) {
        p->state = 1;
    }
}

void fn_8019C454(Adxb* p, const signed char* src, int size) {
    if (p->fmt == 0) {
        p->src = src;
        p->x4C = size / p->blk;
        p->x74 = 0;
        p->x90 = 0;
        p->x94 = 0;
    } else {
        p->src = src;
        p->x4C = size / (p->bits / 8 * p->ch);
        p->x74 = 0;
        p->x90 = 0;
        p->x94 = 0;
    }
}
}
