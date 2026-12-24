// cri unit .text 0x801CB470-0x801CB648
// CRI ADX audio track: pause / resume / stop.

#include "cri_adxwork.h"

extern "C" {
void ADXT_Pause(void* adxt, int sw);
void ADXT_Stop(void* adxt);
int ADXT_GetStat(void* adxt);
int ADXT_GetSfreq(void* adxt);
void fn_801D8EA0(void* self, int* num, int* den);
int fn_801DE390(int a, int b, int c);
int fn_801A2C4C(void* adxt, int n);
void fn_801DB820(void* self, const void* arg);
void fn_801DB8A8(void* self, int sw);
}

extern "C" int fn_801CB470(void* self, int cmd) {
    AdxWork* w = ADXWORK(self);
    void* adxt = w->adxt;
    switch (cmd) {
    case 0: {
        w->discard = 0;
        AdxWork* cur = ADXWORK(self);
        if (cur->paused != 1) {
            ADXT_Pause(cur->adxt, 0);
            fn_801DB8A8((char*)self + 0xF60, 0);
        }
        break;
    }
    case 1:
        ADXT_Pause(adxt, 1);
        fn_801DB8A8((char*)self + 0xF60, 1);
        break;
    case 2: {
        int stat = ADXT_GetStat(adxt);
        if (stat != 0 && stat != 1) {
            int sfreq = ADXT_GetSfreq(adxt);
            int num, den;
            fn_801D8EA0(self, &num, &den);
            int n = fn_801DE390(sfreq, num, den);
            int target = n + w->discard;
            w->discard = target - fn_801A2C4C(adxt, target);
            long long t[2];
            t[0] = n;
            t[1] = sfreq;
            fn_801DB820((char*)self + 0xF60, t);
        }
        break;
    }
    }
    return 0;
}

extern "C" int fn_801CB5BC(void* self) {
    ADXT_Stop(ADXWORK(self)->adxt);
    return 0;
}

extern "C" int fn_801CB5E8(void* self) {
    char* clk = (char*)self + 0xF60;
    AdxWork* w = ADXWORK(self);
    void* adxt = w->adxt;
    w->paused = 0;
    if (FI(self, 0x50) != 1) {
        ADXT_Pause(adxt, 0);
        fn_801DB8A8(clk, 0);
    }
    return 0;
}
