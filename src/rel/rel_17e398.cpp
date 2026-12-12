// REL unit .text 0x17E398..0x17E5E0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Position updater for one camera-selected object. With the +0x108 flag clear
// and the +0x158 flag set, 16 floats are copied from the effect entry picked
// out of arg1->0x34 (+0x44 index table indexed by lbl_80239590->0x8, pointer
// list at +0x10->0x10) into the object at +0x118..+0x154, or that block is
// cleared with fn_800A66FC; the 8-byte key in lbl_1_bss_49D50 is then stored
// at +0xE0/+0xE4 and 0 is returned. With the +0x108 flag set the object's
// +0x64 transform is sampled by fn_800A6EFC, the sample is added to the
// camera position in lbl_1_bss_49DB8, fn_1_184BC8 is called with the +0x1C
// handle, and the sample is subtracted again.
// The "pick" helper is retail's inline sequence for a +0x18 current index, a
// +0x8 count and a +0x14 fallback value; the +0xC address test is the
// original source's member-pointer check.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

// Generic indexed sequence with current index, count and fallback.
struct Seq {
    u8 pad00[0x8];
    s32 count;      // 0x08
    u8 pad0C[0x4];
    void** items;   // 0x10
    s32 fallback;   // 0x14
    s32 index;      // 0x18
};

struct Effect {
    u8 pad00[0xC];
    float f0C[16];  // 0x0C..0x48
};

struct EffectRoot {
    u8 pad00[0x10];
    void** items;   // 0x10
};

struct Source {
    u8 pad00[0x10];
    EffectRoot* root;  // 0x10
    u8 pad14[0x30];
    s32* indices;      // 0x44
};

struct SourceOwner {
    u8 pad00[0x34];
    Source* src;    // 0x34
};

struct IndexHead {
    u8 pad00[0x8];
    s32 index;      // 0x08
};

struct Obj {
    u8 pad00[0x1C];
    s32 handle1C;   // 0x1C
    u8 pad20[0x44];
    u8 xform64[0xA4];  // 0x64..0x108
    u8 flag108;     // 0x108
    u8 pad109[0x4F];
    u8 flag158;     // 0x158
};

extern "C" {
void fn_800A66FC(void* dst);
void fn_800A6EFC(void* src, float* out);
s32 fn_1_184BC8(s32 handle, void* a, void* b, float f1, float f2, float f3,
                float f4);
extern IndexHead* lbl_80239590;
extern u32 lbl_1_bss_49D50[2];
extern float lbl_1_bss_49DB8[4];

static inline void* pick(Seq* s) {
    if (s->index >= 0) {
        return s->items[s->index];
    }
    if (s->count != 0) {
        return s->items[s->count - 1];
    }
    return (void*)s->fallback;
}

s32 fn_1_17E398(Obj* self, SourceOwner* owner) {
    if (self->flag108 == 0) {
        if (self->flag158 != 0) {
            Source* src = owner->src;
            float* dst = (float*)((u8*)self + 0x118);
            s32 which = lbl_80239590->index;
            void* data = pick((Seq*)src->root->items[src->indices[which]]);
            if ((u32)data + 0xC != 0) {
                Effect* e = (Effect*)pick((Seq*)src->root->items[src->indices[which]]);
                dst[0] = e->f0C[0];
                dst[1] = e->f0C[1];
                dst[2] = e->f0C[2];
                dst[3] = e->f0C[3];
                dst[4] = e->f0C[4];
                dst[5] = e->f0C[5];
                dst[6] = e->f0C[6];
                dst[7] = e->f0C[7];
                dst[8] = e->f0C[8];
                dst[9] = e->f0C[9];
                dst[10] = e->f0C[10];
                dst[11] = e->f0C[11];
                dst[12] = e->f0C[12];
                dst[13] = e->f0C[13];
                dst[14] = e->f0C[14];
                dst[15] = e->f0C[15];
            } else {
                fn_800A66FC(dst);
            }
        }
        u32 key0 = lbl_1_bss_49D50[0];
        u32 key4 = lbl_1_bss_49D50[1];
        *(u32*)((u8*)self + 0xE4) = key4;
        *(u32*)((u8*)self + 0xE0) = key0;
        return 0;
    }
    float sample[3];
    fn_800A6EFC((u8*)self + 0x64, sample);
    float* pos = lbl_1_bss_49DB8;
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    pos[0] = x + sample[0];
    pos[1] = y + sample[1];
    pos[2] = z + sample[2];
    s32 ret = fn_1_184BC8(self->handle1C, owner, self, z, pos[1], y, pos[0]);
    pos[0] = pos[0] - sample[0];
    pos[1] = pos[1] - sample[1];
    pos[2] = pos[2] - sample[2];
    return ret;
}
}
