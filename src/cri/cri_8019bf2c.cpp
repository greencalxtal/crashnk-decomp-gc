// cri unit .text 0x8019BF2C-0x8019BFA8
// Runs the decode step for the stream's format.

#include "include/cri_adxb.h"

extern "C" {
void fn_8019BFA8(Adxb* p);
void fn_8019A454(Adxb* p);
void fn_8019D0D0(void* p);
void fn_8019A4DC(Adxb* p);
void fn_8019B054(Adxb* p);
void fn_801995CC(Adxb* p);

void fn_8019BF2C(Adxb* p) {
    if (p->fmt == 0) {
        fn_8019BFA8(p);
    } else if (p->fmt == 10) {
        fn_8019A454(p);
    } else if (p->fmt == 2) {
        fn_8019D0D0(p);
    } else if (p->fmt == 3) {
        fn_8019A4DC(p);
    } else if (p->fmt == 4) {
        fn_8019B054(p);
    } else if (p->fmt == 1) {
        fn_801995CC(p);
    }
}
}
