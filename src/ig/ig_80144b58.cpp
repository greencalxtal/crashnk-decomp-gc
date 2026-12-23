// Engine unit .text 0x80144B58..0x80144BA8 (fn_80144B58, 1 function): projects the
// (x, y) of a node through its matrix row at +0x08 plus two constants.
#include "ig/ig_twins.h"

extern "C" float lbl_801E7F78;
extern "C" float lbl_801E7F7C;

extern "C" void fn_80144B58(float* out, char* p) {
    float* s = *(float**)(p + 0x08);
    float k = lbl_801E7F78;
    out[0] = s[3] + k * *(float*)(p + 0x18);
    out[1] = s[4] + k * *(float*)(p + 0x1C);
    out[2] = s[5] + lbl_801E7F7C;
}
