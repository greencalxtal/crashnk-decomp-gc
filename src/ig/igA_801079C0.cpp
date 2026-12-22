// Engine unit .text 0x801079C0..0x8010812C: key time packing, vector
// decompression and time-to-key lookup of a compressed transform sequence.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/igA_801079C0.h"

#pragma auto_inline off

struct IgHolderB { u8 _00[8]; void* value; };
struct IgHolderA { u8 _00[0x38]; IgHolderB* holder; };

extern "C" u8 lbl_8023F890;    // static-local guard
extern "C" Vec3f lbl_8023F894; // static local result

extern "C" unsigned fn_80130E4C(s64 num, s64 den, s64* rem); // 64-bit divide with remainder
extern "C" void fn_800A66FC(IgMatrix* m);
extern "C" void fn_800AAF98(const Vec4f* q, IgMatrix* m);
extern "C" void fn_800A6EE0(IgMatrix* m, const Vec3f* v);

extern "C" void* fn_801079C0(IgHolderA* self) { return self->holder->value; }

// Packs a signed time into 15 bits (units of 1 << 23) plus a sign bit.
extern "C" void fn_801079CC(IgSequence* self, s32 index, s64 time) {
    u16* data = (u16*)self->keys->data;
    data[index] = 0;
    if (time < 0) {
        data[index] |= 0x8000;
        time = -time;
    }
    data[index] |= (u16)(time >> 23);
}

static inline void decompress3(const IgSequence* self, s32 index, Vec3f* out) {
    const u16* v = (const u16*)((IgDataList*)self->positions)->data + index * 3;
    f32 scale = self->positionScale;
    f32 bias = self->positionBias;
    out->x = (f32)v[0] * scale + bias;
    out->y = (f32)v[1] * scale + bias;
    out->z = (f32)v[2] * scale + bias;
}

extern "C" Vec3f* fn_80107A28(IgSequence* self, s32 index) {
    if ((s8)lbl_8023F890 == 0) {
        lbl_8023F890 = 1;
    }
    decompress3(self, index, &lbl_8023F894);
    return &lbl_8023F894;
}

extern "C" void fn_80107AD4(IgSequence* self, s32 index, Vec4f* out) {
    const u16* v = (const u16*)self->rotations->data + index * 4;
    f32 scale = self->rotationScale;
    f32 bias = self->rotationBias;
    out->x = (f32)v[0] * scale + bias;
    out->y = (f32)v[1] * scale + bias;
    out->z = (f32)v[2] * scale + bias;
    out->w = (f32)v[3] * scale + bias;
}

extern "C" void fn_80107B78(IgSequence* self, s32 index, Vec3f* out) { decompress3(self, index, out); }

extern "C" s64 fn_80107BFC(IgSequence* self, s32 index) {
    u16 key = ((const u16*)self->keys->data)[index];
    if (key & 0x8000) {
        return -((s64)(u32)(key & 0x7FFF) << 23);
    }
    return (s64)(u32)key << 23;
}

// Maps `time` onto the key range according to wrapMode (0/3 loop, 1 clamp,
// 2 ping-pong) and reports either before/after, or the key pair and fraction.
extern "C" void fn_80107C54(IgSequence* self, u8* before, u8* after, s32* i0, s32* i1, f32* num, f32* den, s64 time) {
    *before = 0;
    *after = 0;

    s64 first = self->getTime(0);
    s64 last = self->getTime(self->keys->count - 1);
    s64 end = first + self->duration;
    s64 t;

    if (time > end) {
        switch (self->wrapMode) {
        case 0:
        case 3: {
            s64 rem;
            fn_80130E4C(time - first, self->duration, &rem);
            t = first + rem;
            if (self->cursor != 1 && t < self->getTime(self->cursor - 1)) {
                self->cursor = 1;
            }
            break;
        }
        case 1:
            *after = 1;
            return;
        case 2: {
            s64 rem;
            if (fn_80130E4C(time - first, self->duration, &rem) & 1) {
                t = end - rem;
            } else {
                t = first + rem;
            }
            break;
        }
        default:
            *before = 1;
            return;
        }
    } else {
        if (time < first) {
            *before = 1;
            return;
        }
        t = time;
    }

    if (t > last) {
        if (self->wrapMode == 3) {
            // Between the last key and the end of the loop: blend back to key 0.
            *i0 = self->keys->count - 1;
            *i1 = 0;
            *num = (f32)(u32)((t - last) >> 18);
            *den = (f32)(u32)((end - last) >> 18);
        } else {
            *after = 1;
        }
        return;
    }
    fn_80108138(self, t, i0, i1, num, den);
}

extern "C" s32 fn_80107F20(IgSequence* self, IgMatrix* out, s64 time) {
    u8 before;
    u8 after;
    s32 i0;
    s32 i1;
    f32 num;
    f32 den;
    Vec4f q;
    Vec3f v;

    fn_80107C54(self, &before, &after, &i0, &i1, &num, &den, time);
    fn_800A66FC(out);

    if (before) {
        if (self->flags & 2) {
            fn_80107AD4(self, 0, &q);
            fn_800AAF98(&q, out);
        }
        if (self->flags & 1) {
            self->getPosition(0, &v);
            fn_800A6EE0(out, &v);
        }
    } else if (after) {
        if (self->flags & 2) {
            fn_80107AD4(self, self->keys->count - 1, &q);
            fn_800AAF98(&q, out);
        }
        if (self->flags & 1) {
            self->getPosition(self->getCount() - 1, &v);
            fn_800A6EE0(out, &v);
        }
    } else {
        f32 t = (den < 1e-6f) ? 0.0f : num / den;
        if (self->flags & 2) {
            self->sampleRotation(t, &q, i0, i1);
            fn_800AAF98(&q, out);
        }
        if (self->flags & 1) {
            self->samplePosition(t, &v, i0, i1);
            fn_800A6EE0(out, &v);
        }
    }
    return 1;
}
