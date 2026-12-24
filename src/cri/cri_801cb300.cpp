// cri unit .text 0x801CB300-0x801CB3D0
// CRI ADX audio track: start playback once the stream header is known.

#include "cri_adxwork.h"

extern "C" {
void fn_8019E700(void* obj, int a, int b, int c);
void fn_801A2C44(void* adxt, int v);
void fn_801CBBF0(void* self, char* data, int size, int* consumed);
}

extern "C" int fn_801CB300(void* self) {
    AdxWork* w = ADXWORK(self);
    AdxInfo* info = adxInfo(self);
    if (info == 0) return 0;
    void* adxt = w->adxt;
    if (w->started != 0) return 0;
    if (info->valid == 0) return 0;
    fn_8019E700(adxt, info->nch, info->sfreq, info->nsmpl);
    fn_801A2C44(adxt, 0);
    w->started = 1;
    w->supply = fn_801CBBF0;
    return 0;
}
