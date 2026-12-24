// cri unit .text 0x8019C668-0x8019C750
// Picks the header reader for the data's format.

#include "include/cri_adxb.h"

#pragma optimize_for_size off

extern "C" {
int fn_8019C750(Adxb* p, unsigned char* data, int len);
int fn_8019D09C(void* data);
int fn_8019D3A8(void* p, void* data, int len);
int fn_80199618(void* data);
int fn_8019A100(void* p, void* data, int len);
int fn_8019AD7C(void* data);
int fn_8019ABF8(void* p, void* data, int len);
int fn_8019BCBC(void* data);
int fn_8019BB44(void* p, void* data, int len);

int fn_8019C668(Adxb* p, unsigned short* data, int len) {
    if (data[0] == 0x8000) {
        return fn_8019C750(p, (unsigned char*)data, len);
    }
    if (fn_8019D09C(data)) {
        return fn_8019D3A8(p, data, len);
    }
    if (fn_80199618(data)) {
        return fn_8019A100(p, data, len);
    }
    if (fn_8019AD7C(data)) {
        return fn_8019ABF8(p, data, len);
    }
    if (fn_8019BCBC(data)) {
        return fn_8019BB44(p, data, len);
    }
    return -1;
}
}
