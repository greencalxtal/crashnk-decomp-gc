// cri unit .text 0x80198628-0x8019865C: null-safe decoder field read.

#include "include/cri_adxd.h"

extern "C" {
int fn_8019C594(void* arg0);

int fn_80198628(Adxd* h) {
    if (h == 0) {
        return 0;
    }
    return fn_8019C594(h->adx);
}
}
