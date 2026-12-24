// cri unit .text 0x80198508-0x801985E0: decode handle getters.

#include "include/cri_adxd.h"

extern "C" {
short fn_8019C564(void* arg0, int arg1);
short fn_8019C574(void* arg0);
int fn_8019C57C(void* arg0);

void* fn_80198508(Adxd* h) {
    return h->hdr;
}

short fn_80198510(Adxd* h, int ch) {
    if (fn_8019C57C(h->adx) > 0 && (h->stat == 2 || h->stat == 3)) {
        return fn_8019C564(h->adx, ch);
    }
    return -0x80;
}

short fn_80198580(Adxd* h) {
    if (fn_8019C57C(h->adx) > 0 && (h->stat == 2 || h->stat == 3)) {
        return fn_8019C574(h->adx);
    }
    return 0;
}
}
