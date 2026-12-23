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
    u8 pad38[0x64 - 0x38];
    PairList* src;   // 0x64
    VList* kids;     // 0x68
};

struct VvKid {
    u8 pad0[8];
    float f8;  // 0x08
};

struct VvInit {
    float pos[3];
    float color[2];
    float uv[2];
    float scale;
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
        // retail also fills a local block from self+0x38..0x4B that nothing reads
        self->kids->clear();
        for (s32 i = 0; i < self->src->count; i++) {
            VvInit init = {{0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f}, 1.0f};
            VRef kid(fn_1_21C1FC(fn_8005A8B4(self)));
            fn_1_21E5C0(kid.p, &init);
            ((VvKid*)kid.p)->f8 = self->f34;
            fn_8005B9F8(self->kids, kid.p);
        }
    }
}
