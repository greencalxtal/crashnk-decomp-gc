// REL unit .text 0x21F6EC..0x21F998: fn_1_21F6EC, the load fixup of a VV
// effect object. When the flag is clear it byte-reverses every 8-byte entry of
// list 0x64 and rebuilds one child object per entry into list 0x68.
#include "rel/vv_ref.h"

struct Pair {
    u32 a;
    u32 b;
};

struct PairList {
    u8 pad0[8];
    s32 count;   // 0x08
    u8 padC[4];
    Pair* data;  // 0x10

    void set(s32 i, const Pair& v) {
        if (count != 0 && i >= 0 && i < count) data[i] = v;
    }
};

struct VvEffect {
    u8 pad0[0x34];
    float f34;       // 0x34
    u32 f38;         // 0x38
    u32 f3C;         // 0x3C
    float f40;       // 0x40
    float f44;       // 0x44
    float f48;       // 0x48
    u8 pad4C[0x64 - 0x4C];
    PairList* src;   // 0x64
    VList* kids;     // 0x68
};

struct VvKid {
    u8 pad0[8];
    float f8;  // 0x08
};

// same layout as VvKeyInit in rel_21e5c0.cpp
struct VvInit {
    float start[4];  // 0x00
    float end[4];    // 0x10
    s32 count;       // 0x20
    void* owner;     // 0x24
    float f28;       // 0x28
    float f2C;       // 0x2C
    float f30;       // 0x30
    u32 f34;         // 0x34
    u32 f38;         // 0x38
};

extern "C" {
void fn_1_220C20(void* self, u8 flag);
void* fn_8005A8B4(void* self);
FRt* fn_1_21C1FC(void* pool);
void fn_1_21E5C0(FRt* obj, VvInit* init);
void fn_8005B9F8(void* list, void* obj);
}

// the file stores both words in the other byte order
static inline void swapWord(u32* word) {
    u8* p = (u8*)word;
    for (int i = 0, j = 3; j > i; i++, j--) {
        u8 t = p[i];
        p[i] = p[j];
        p[j] = t;
    }
}

extern "C" void fn_1_21F6EC(VvEffect* self, u8 flag) {
    fn_1_220C20(self, flag);
    if (!flag) {
        for (s32 i = 0; i < self->src->count; i++) {
            Pair v = self->src->data[i];
            swapWord(&v.a);
            swapWord(&v.b);
            self->src->set(i, v);
        }
    }
    if (!flag) {
        VvInit init;
        init.count = 1;
        init.owner = self;
        init.f34 = self->f38;
        init.f38 = self->f3C;
        init.f28 = self->f40;
        init.f2C = self->f44;
        init.f30 = self->f48;
        self->kids->clear();
        for (s32 i = 0; i < self->src->count; i++) {
            init.start[0] = 0.0f;
            init.start[1] = 0.0f;
            init.start[2] = 0.0f;
            init.start[3] = 1.0f;
            init.end[0] = 1.0f;
            init.end[1] = 0.0f;
            init.end[2] = 0.0f;
            init.end[3] = 1.0f;
            VRef kid(fn_1_21C1FC(fn_8005A8B4(self)));
            fn_1_21E5C0(kid.p, &init);
            ((VvKid*)kid.p)->f8 = self->f34;
            fn_8005B9F8(self->kids, kid.p);
        }
    }
}
