// Engine unit .text 0x80144990..0x80144ABC (fn_80144990, fn_80144A04, fn_80144A50):
// small slot helpers for a node with four 16-byte vec4 slots at +0x08 and a default
// slot at +0x48. The slot index comes from flag bytes of the caller.
#include "ig/ig_twins.h"

static void copy4(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

extern "C" void fn_80144990(char* self, igU8 a, igU8 b, igU8 c, const float* v) {
    if (c != 0) {
        copy4((float*)(self + 0x48), v);
        return;
    }
    igU32 idx = (a != 0) ? 1 : 0;
    if (b != 0) idx += 2;
    copy4((float*)(self + 0x08 + idx * 16), v);
}

extern "C" void* fn_80144A04(char* self, const igU8* p) {
    if (p[0x0C] == 0) return self + 0x48;
    igU32 idx = (p[0x0D] != 0) ? 1 : 0;
    if (p[0x0F] != 0) idx += 2;
    return self + 0x08 + idx * 16;
}

extern "C" void* fn_80144A50(char* self, const igU8* p) {
    if (p[0x0C] == 0) return self + 0x48;
    igU32 idx = (p[0x0D] != 0) ? 1 : 0;
    igU32 flag = (p[0x0F] != 0 && p[0x0D] != 0) ? 1 : 0;
    if (p[0x24] != flag) idx += 2;
    return self + 0x08 + idx * 16;
}
