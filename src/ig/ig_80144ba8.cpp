// Engine unit .text 0x80144BA8..0x80144DD4 (fn_80144BA8, 1 function): builds a Mtx44
// from a point and the node's mode (self+0x14), then hands it to a virtual method
// of the child at +0x10 (or of the parent at +0x8 in mode 3).
#include "ig/ig_twins.h"

extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A6EE0(void* m, const float* t);
extern "C" float lbl_801E7F78;
extern "C" float lbl_801E7F7C;
extern "C" float lbl_801E7F80;

typedef void (*VCallArg)(void* self, void* arg);
typedef void (*VCall0)(void* self);

static void vcall(void* obj, igU32 slot, void* arg) {
    VCallArg fn = *(VCallArg*)(*(char**)obj + slot);
    fn(obj, arg);
}

extern "C" void fn_80144BA8(char* self, float* p) {
    float m[16];
    fn_800A66FC(m);

    char* node = *(char**)(self + 0x08);
    float f30 = (p[1] - *(float*)(node + 0x10)) * lbl_801E7F80;
    float f31 = *(float*)(node + 0x0C);
    void* child = *(void**)(self + 0x10);
    igS32 mode = *(igS32*)(self + 0x14);

    if (mode == 0) {
        float t[3] = {*(float*)(self + 0x18), f30, lbl_801E7F7C};
        fn_800A6EE0(m, t);
        vcall(child, 0x88, m);
    } else if (mode == 1) {
        float t[3] = {(p[0] - f31) * lbl_801E7F80, f30, lbl_801E7F7C};
        fn_800A6EE0(m, t);
        vcall(child, 0x88, m);
    } else if (mode == 2) {
        float t[3] = {p[0] - f31, f30, lbl_801E7F7C};
        fn_800A6EE0(m, t);
        vcall(child, 0x88, m);
    } else if (mode == 3) {
        float t[3] = {*(float*)(self + 0x18), *(float*)(self + 0x1C), lbl_801E7F7C};
        fn_800A6EE0(m, t);
        vcall(child, 0x88, m);

        float k = lbl_801E7F78;
        float v[3];
        v[0] = p[0] - k * *(float*)(self + 0x18);
        v[1] = p[1] - k * *(float*)(self + 0x1C);
        v[2] = p[2];
        vcall(*(void**)(self + 0x08), 0x50, v);
    }
}
