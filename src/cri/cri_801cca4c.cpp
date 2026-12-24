// cri unit .text 0x801CCA4C-0x801CCB4C
// CRI player: audio table select and end-of-stream flags.

#include "cri_adxwork.h"

extern "C" {
int fn_801D862C(void* self, int k);
int fn_801DA0C0(void* self, int code);
void fn_801DA0D0(void* self, int code, int v);
int fn_801DA0E0(void* self, int k);
void fn_801DA0F0(void* self, int code, int v);
int fn_801CCEA4(void* self, int idx);
int fn_801CCEC4(void* self, int idx);
}

extern "C" int fn_801CCA4C(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    FP(self, 0x1C84) = (char*)self + 0x28B8;
    return 0;
}

extern "C" int fn_801CCA98(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    if (fn_801DA0E0(self, 7) != 1 && fn_801CCEC4(self, FI(self, 0x1C8C)) == 1) {
        fn_801DA0F0(self, 7, 1);
    }
    if (fn_801DA0C0(self, 7) != 1 && fn_801CCEA4(self, FI(self, 0x1C8C)) == 1) {
        fn_801DA0D0(self, 7, 1);
    }
    return 0;
}
