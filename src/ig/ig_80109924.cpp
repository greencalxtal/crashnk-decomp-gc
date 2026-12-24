// ig unit .text 0x80109924-0x80109A4C
// Camera-like object: derives the missing field of view from the aspect and
// builds the two projection matrices.
#include "ig/ig_types.h"

typedef igF32 f32;

struct ProjView {
    igU8 _00[0x24];
    f32 _24;
    f32 nearZ;  // 0x28
    f32 fovX;   // 0x2C
    f32 fovY;   // 0x30
    f32 _34;
    f32 _38;
    f32 aspect; // 0x3C
};

extern "C" {
extern const f32 lbl_801E7BB4; // -1
extern const f32 lbl_801E7BB8; // degrees to radians
extern const f32 lbl_801E7BBC; // 0.01
extern void* lbl_8023FE4C;
extern void* lbl_8023FE50[8];
void fn_800A66FC(void* m);
void fn_800A7A00(void* m, f32 a, f32 b, f32 c, f32 d, f32 e);
}

static inline void setMatrix(void* obj, void* m) {
    ((void (*)(void*, void*))(*(void***)obj)[0x74 / 4])(obj, m);
}

extern "C" void fn_80109924(ProjView* self) {
    if (lbl_801E7BB4 == self->fovX)
        self->fovX = self->fovY * self->aspect;
    else if (lbl_801E7BB4 == self->fovY)
        self->fovY = self->fovX / self->aspect;

    f32 m1[16];
    fn_800A66FC(m1);
    fn_800A7A00(m1, lbl_801E7BB8 * self->fovX, lbl_801E7BB8 * self->fovY, self->fovX / self->fovY, self->_34,
                self->_24 * (lbl_801E7BBC * (self->nearZ - self->_34)) + self->nearZ);
    setMatrix(lbl_8023FE4C, m1);

    f32 m2[16];
    fn_800A66FC(m2);
    fn_800A7A00(m2, lbl_801E7BB8 * self->fovX, lbl_801E7BB8 * self->fovY, self->fovX / self->fovY, self->nearZ,
                self->_38);
    setMatrix(lbl_8023FE50[0], m2);
}
