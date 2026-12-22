// Engine unit .text 0x80108138..0x80108738: key search and position/rotation
// sampling of a compressed transform sequence.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/igA_801079C0.h"

extern "C" void fn_800AB260(Vec4f* out, const Vec4f* a, const Vec4f* b, f32 t);
extern "C" void fn_800AB678(Vec4f* out, const Vec4f* a, const Vec4f* b, f32 t);
extern "C" void fn_800AD840(Vec3f* out, const Vec3f* a, const Vec3f* b, f32 t);

// Finds the key pair around `time`, starting at the cached cursor.
extern "C" void fn_80108138(IgSequence* self, s64 time, s32* i0, s32* i1, f32* num, f32* den) {
    s32 i = self->cursor;
    if (self->getTime(i) < time) {
        do {
            i++;
            if (!(self->getTime(i) < time)) {
                break;
            }
        } while (i < self->keys->count);
    } else if (time < self->getTime(i - 1)) {
        do {
            s64 k = self->getTime(i - 2);
            i--;
            if (!(time < k)) {
                break;
            }
        } while (i > 0);
    }

    if (i >= self->keys->count) {
        i = self->keys->count - 1;
    } else if (i <= 0) {
        i = 1;
    }
    self->cursor = i;
    *i1 = i;
    *i0 = i - 1;
    if (*i0 < 0) {
        *i0 = 0;
    }

    *num = (f32)(u32)((time - self->getTime(*i0)) >> 18);
    s64 a = self->getTime(*i0);
    *den = (f32)(u32)((self->getTime(*i1) - a) >> 18);
}

extern "C" void fn_8010836C(IgSequence* self, Vec4f* out, s32 i0, s32 i1, f32 t) {
    if (self->rotationInterp == 0) {
        fn_80107AD4(self, i0, out);
    } else if (self->rotationInterp == 3) {
        Vec4f a;
        Vec4f b;
        fn_80107AD4(self, i0, &a);
        fn_80107AD4(self, i1, &b);
        fn_800AB260(out, &a, &b, t);
    } else {
        Vec4f a;
        Vec4f b;
        fn_80107AD4(self, i0, &a);
        fn_80107AD4(self, i1, &b);
        fn_800AB678(out, &a, &b, t);
    }
}

extern "C" void fn_8010843C(IgSequence* self, Vec3f* out, s32 i0, s32 i1, f32 t) {
    if (self->positionInterp == 0) {
        self->getPosition(i0, out);
    } else {
        Vec3f a;
        Vec3f b;
        self->getPosition(i0, &a);
        self->getPosition(i1, &b);
        fn_800AD840(out, &a, &b, t);
    }
}

extern "C" s32 fn_801084F0(IgSequence* self, Vec4f* out, s64 time) {
    u8 before;
    u8 after;
    s32 i0;
    s32 i1;
    f32 num;
    f32 den;

    fn_80107C54(self, &before, &after, &i0, &i1, &num, &den, time);
    if (before) {
        fn_80107AD4(self, 0, out);
    } else if (after) {
        fn_80107AD4(self, self->keys->count - 1, out);
    } else {
        self->sampleRotation(num / den, out, i0, i1);
    }
    return 1;
}

extern "C" s32 fn_801085C0(IgSequence* self, Vec4f* rot, Vec3f* pos, s64 time) {
    u8 before;
    u8 after;
    s32 i0;
    s32 i1;
    f32 num;
    f32 den;

    fn_80107C54(self, &before, &after, &i0, &i1, &num, &den, time);
    if (before) {
        fn_80107AD4(self, 0, rot);
        self->getPosition(0, pos);
    } else if (after) {
        fn_80107AD4(self, self->keys->count - 1, rot);
        self->getPosition(self->getCount() - 1, pos);
    } else {
        f32 t = (den < 1e-6f) ? 0.0f : num / den;
        self->sampleRotation(t, rot, i0, i1);
        self->samplePosition(t, pos, i0, i1);
    }
    return 1;
}
