// cri unit .text 0x80199220-0x80199270: setters forwarded to the decoder.

#include "include/cri_adxd.h"

extern "C" {
void fn_8019A480(Adxb* p, int v);
void fn_8019A4A4(Adxb* p, void* sj);

void fn_80199220(Adxd* h, int v) {
    h->limit = v;
    fn_8019A480(h->adx, v);
}

void fn_80199248(Adxd* h, Sj* sj) {
    h->sji = sj;
    fn_8019A4A4(h->adx, sj);
}
}
