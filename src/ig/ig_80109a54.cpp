// ig unit .text 0x80109A54-0x80109E0C
// Multi-pass post effect draw (environment map style).
#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU8 u8;
typedef igS32 s32;

struct PassSelf {
    u8 _00[0x1C];
    void* list;   // 0x1C (element count at +8)
    u8 enabled;   // 0x20
    f32 strength; // 0x24
    u8 _28[0x40 - 0x28];
    u8 dirty;     // 0x40
};

struct PassCtx {
    u8 _00[0x20];
    void* _20;
    u8 _24[0x34 - 0x24];
    void* _34; // manager
    u8 _38[0x3C - 0x38];
    void* _3C; // device
    u8 _40[4];
    void* _44;
};

struct PassParams {
    u8 _00[0x10];
    f32 rect[4]; // 0x10
    u8 _20[0x30 - 0x20];
    double value; // 0x30
    u8 _38[4];
    s32 packed;   // 0x3C
};

extern "C" {
extern const f32 lbl_801E7BB0; // 1.0
extern u8 lbl_80217D48[];
extern u8 lbl_8023F918[0x534];
extern void* lbl_8023FE4C;
extern void* lbl_8023FE50[8];
u8 fn_80109A4C(void* self, void* arg);
void fn_80109924(void* self);
s32 fn_800AE070(void* vec, s32 format);
void fn_8012B7F0(void* a, s32 b, s32 c);
void fn_800F7A50(void* manager, void* ref);
void fn_800F7B0C(void* manager, void* ref);
void fn_8012973C(void* a, void* b);
s32 fn_801362B8(void* a, void* b);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_8012B8F8(void* a);
}

#define VT(obj, off) ((*(void***)(obj))[(off) / 4])
#define REF(off) (*(void**)(lbl_8023F918 + (off)))

static inline s32 hasCap(void* dev) {
    return ((s32 (*)(void*, s32))VT(dev, 0x88))(dev, 0x10);
}

extern "C" void fn_80109A54(PassSelf* self, PassCtx* ctx) {
    s32 count = self->list ? *(s32*)((u8*)self->list + 8) : 0;
    if (count == 0)
        return;
    if (self->enabled && self->strength > lbl_801E7BB0) {
        void* dev = ctx->_3C;
        if (lbl_80217D48[0]) {
            u8 r = fn_80109A4C(self, ctx->_20);
            lbl_80217D48[0] = 0;
            lbl_8023F918[0x4B1] = (r == 1);
        }
        if (lbl_8023F918[0x4B1]) {
            void* mgr = ctx->_34;
            if (self->dirty) {
                fn_80109924(self);
                self->dirty = 0;
            }
            f32 vec[4];
            ((void (*)(void*, f32*))VT(dev, 0x2BC))(dev, vec);
            f32 value = ((f32 (*)(void*))VT(dev, 0x2C8))(dev);
            PassParams* p = (PassParams*)REF(0x4B4);
            p->rect[0] = vec[0];
            p->rect[1] = vec[1];
            p->rect[2] = vec[2];
            p->rect[3] = vec[3];
            p->packed = fn_800AE070(vec, 1);
            ((PassParams*)REF(0x4B4))->value = value;
            fn_8012B7F0(ctx->_44, 0, 0);
            fn_800F7A50(mgr, REF(0x4BC));
            fn_800F7A50(mgr, REF(0x4C8));
            fn_8012973C(ctx->_44, mgr);
            fn_800F7A50(mgr, REF(0x4B4));
            fn_800F7A50(mgr, lbl_8023FE50[0]);
            fn_801362B8(ctx, self);
            fn_800F7B0C(mgr, lbl_8023FE50[0]);
            fn_800F7B0C(mgr, REF(0x4B4));
            fn_800F7B0C(mgr, REF(0x4C8));
            fn_800F7B0C(mgr, REF(0x4BC));
            fn_8012973C(ctx->_44, mgr);
            fn_800F7A50(mgr, lbl_8023FE50[3]);
            fn_800F7A50(mgr, REF(0x530));
            fn_800F7A50(mgr, lbl_8023FE50[4]);
            fn_8012973C(ctx->_44, mgr);
            fn_800F7A50(mgr, REF(0x4D8));
            fn_800F7A50(mgr, REF(0x4F8));
            if (hasCap(dev))
                fn_800F7A50(mgr, REF(0x52C));
            else
                fn_800F7A50(mgr, REF(0x51C));
            fn_800F7A50(mgr, REF(0x50C));
            fn_800F7A50(mgr, lbl_8023FE50[2]);
            fn_800F7A50(mgr, lbl_8023FE50[5]);
            fn_8012AF7C(ctx->_44, REF(0x4D0), mgr);
            fn_800F7B0C(mgr, lbl_8023FE50[5]);
            fn_800F7B0C(mgr, lbl_8023FE50[2]);
            fn_800F7B0C(mgr, REF(0x50C));
            if (hasCap(dev))
                fn_800F7B0C(mgr, REF(0x52C));
            else
                fn_800F7B0C(mgr, REF(0x51C));
            fn_800F7B0C(mgr, REF(0x4F8));
            fn_800F7B0C(mgr, REF(0x4D8));
            fn_800F7B0C(mgr, lbl_8023FE50[4]);
            fn_800F7B0C(mgr, REF(0x530));
            fn_800F7B0C(mgr, lbl_8023FE50[3]);
            fn_8012973C(ctx->_44, mgr);
            fn_800F7A50(mgr, lbl_8023FE4C);
            fn_801362B8(ctx, self);
            fn_800F7B0C(mgr, lbl_8023FE4C);
            fn_8012973C(ctx->_44, mgr);
            fn_8012B8F8(ctx->_44);
            return;
        }
    }
    fn_8012B7F0(ctx->_44, 0, 0);
    fn_801362B8(ctx, self);
    fn_8012B8F8(ctx->_44);
}
