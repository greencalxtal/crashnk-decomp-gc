// ig unit .text 0x80109924-0x80109A4C
// Camera-like object: derives the missing field of view from the aspect and
// builds the two projection matrices.
#include "ig/ig_types.h"
#include "ig/ig_vtable_header.h"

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

// 27 dummies put setMatrix at vtable offset 0x74 (8 + 4 * 27).
struct VtSetMatrix {
    IG_MWCC_VT_HEADER();
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void setMatrix(void* m);
};

static inline void setMatrix(void* obj, void* m) {
    ((VtSetMatrix*)obj)->setMatrix(m);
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
