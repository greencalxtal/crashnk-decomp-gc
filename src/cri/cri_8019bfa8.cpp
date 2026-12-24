// cri unit .text 0x8019BFA8-0x8019C3AC
// One ADX decode step: start the decoder (state 1), then collect its output (state 2).

#include "include/cri_adxb.h"

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
int fn_801A5348(void* dec);
void fn_801A52DC(void* dec, const signed char* in, int nblk, short* outL, short* outR);
void fn_801A5310(void* dec, const signed char* in, int nblk, short* outL);
void fn_801A52BC(void* dec);
void fn_801A5170(void* dec);
int fn_801A5268(void* dec);
void fn_801A5270(void* dec);

static inline void copy(short* dst, const short* src, int n) {
    for (int i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

void fn_8019BFA8(Adxb* p) {
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        p->cb1(p->cb1Arg, &p->x68, &p->x6C, &p->x70);
        int spb = p->x58;
        int last = p->x70 + spb - 1;
        int a = last / spb;
        int b = (p->x60 - p->x68 - 1 + spb) / spb;
        int rem = (spb - 1) - (last - a * spb);
        int n = p->x4C / p->x50;
        int room = p->x6C;
        if (a < b && p->x68 + b * spb - rem < p->x60) {
            b++;
        }
        if (p->x70 < room) {
            room += rem;
        }
        if (n > room / spb) {
            n = room / spb;
        }
        if (n > a) {
            n = a;
        }
        if (n > b) {
            n = b;
        }
        if (p->x50 == 2) {
            fn_801A52DC(p->dec, p->src, n * 2, p->x5C + p->x68, p->x5C + p->x68 + p->x64);
            fn_801A52BC(p->dec);
        } else {
            fn_801A5310(p->dec, p->src, n, p->x5C + p->x68);
            fn_801A52BC(p->dec);
        }
        p->state = 2;
    }
    if (p->state == 2) {
        fn_801A5170(p->dec);
        if (fn_801A5348(p->dec) == 3) {
            int spb = p->x58;
            int last = p->x70 + spb - 1;
            int bsize = p->x54;
            int pos = p->x68;
            short* base = p->x5C;
            int size = p->x40;
            int second = p->x44;
            int rem = (spb - 1) - (last - last / spb * spb);
            int q = fn_801A5268(p->dec);
            int out = q * spb / p->x50;
            if (last / spb * p->x50 <= q) {
                out -= rem;
            }
            p->x90 = out;
            pos += out;
            p->x94 = q * bsize;
            if (pos >= size) {
                int over = pos - size;
                if (p->x50 == 2) {
                    copy(base, base + size, over);
                    copy(base + second, base + (second + size), over);
                } else {
                    copy(base, base + size, over);
                }
            }
            fn_801A5270(p->dec);
            p->cb2(p->cb2Arg, p->x94, p->x90);
            p->state = 3;
        }
    }
}
}
