// REL unit .text 0x220724..0x220934: fn_1_220724 (appends a pair to the list at
// +0x64 and spawns a child object into the list at +0x68), fn_1_22085C (stores
// the float at +0x34 into every child of list +0x68) and fn_1_220908 (forwards
// to fn_1_21EA98 with the field at +0x58).
#include "rel/vv_ref.h"

struct Pair {
    u32 a;
    u32 b;
};

struct PairVec {
    u8 pad0[8];
    s32 count;   // 0x08
    s32 cap;     // 0x0C
    Pair* data;  // 0x10
};

struct VvEffect {
    u8 pad0[0x34];
    float f34;       // 0x34
    u8 pad38[0x58 - 0x38];
    void* f58;       // 0x58
    u8 pad5C[0x64 - 0x5C];
    PairVec* src;    // 0x64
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
FRt* fn_1_21C1FC(void* pool);
void fn_1_21E5C0(FRt* obj, VvInit* init);
u32 fn_1_21EA98(void* a, void* b, void* c);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_8005B9F8(void* list, void* obj);
}

extern "C" void fn_1_220724(VvEffect* self, u32 a, u32 b) {
    PairVec* list = self->src;
    s32 n = list->count;
    if (n < list->cap) {
        list->count = n + 1;
    } else {
        fn_800282F4(list, n + 1, 8);
    }
    Pair* slot = list->data + n;
    slot->a = a;
    slot->b = b;

    // retail also fills a stack block from self+0x38..0x4B that nothing reads
    VvInit init = {{0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f}, 1.0f};
    VRef kid(fn_1_21C1FC(0));
    fn_1_21E5C0(kid.p, &init);
    ((VvKid*)kid.p)->f8 = self->f34;
    fn_8005B9F8(self->kids, kid.p);
}

extern "C" void fn_1_22085C(VvEffect* self, float f) {
    self->f34 = f;
    VList* kids = self->kids;
    for (s32 i = 0; i < kids->count; i++) {
        FRt* e = kids->data[i];
        if (e) e->addRef();
        VRef hold(e);  // releases the reference taken above
        ((VvKid*)e)->f8 = self->f34;
    }
}

extern "C" u32 fn_1_220908(void* self, void* arg) {
    return fn_1_21EA98(arg, ((VvEffect*)self)->f58, self);
}
