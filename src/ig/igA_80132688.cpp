// Engine unit .text 0x80132688..0x80133A74 (11 functions, 5100 bytes).
//
// A keyframe track with 64-bit time stamps (Alchemy time units). Layout read
// from the retail code:
//   +0x00 vtable   +0x0C owner (+8 = key count)   +0x20 uniform flag
//   +0x24 loop mode (0/3 repeat, 1 hold last, 2 ping-pong, else first key)
//   +0x28 key cursor   +0x38 time vector (+8 count, +0x10 s64 times)
//   +0x4A quaternion blend mode   +0x50 start time   +0x58 duration
// "uniform" tracks have evenly spaced keys (step = time[0]); otherwise the
// time vector holds one stamp per key and the cursor walks it.
//
//   fn_80132688 blend two quaternion keys (copy / fn_800AB260 / fn_800AB678)
//   fn_80132730 search the time vector from the cursor, key pair + fraction
//   fn_801328FC same for uniform tracks (index = t / step, fmod fraction)
//   fn_801329B4 sample a scalar track: vtable +0x80 snaps to a key, else
//                fn_801323A4 blends two keys
//   fn_80132E50 / fn_80132EC0 absolute start / end time (vtable +0xD4 / +0x70)
//   fn_80132F40 / fn_80133494 forward to vtable +0x64 / +0x5C with the cursor
//   fn_80132F74 sample a vec3 + quaternion track (vtable +0x9C)
//   fn_801334C8 sample a vec4 track (vtable +0xA8)
//   fn_801339F4 "track holds the default pose" test
//
// The three samplers share one locate step in retail (inlined three times);
// it is written once here (locate). EQUIVALENT, not matching
// (docs/EQUIVALENT.md). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;
typedef igS64 s64;

struct KeyVec {
    u8 _00[8];
    s32 count;  // +0x08
    s32 cap;    // +0x0C
    s64* data;  // +0x10
};

struct QuatVec {
    u8 _00[8];
    s32 count;  // +0x08
    s32 cap;    // +0x0C
    f32* data;  // +0x10, 16 bytes per entry
};

struct Track {
    void** vt;       // +0x00
    u8 _04[8];
    QuatVec* owner;  // +0x0C
    u8 _10[0x10];
    u8 uniform;      // +0x20
    u8 _21[3];
    s32 mode;        // +0x24
    s32 cursor;      // +0x28
    f32 pose[3];     // +0x2C
    KeyVec* keys;    // +0x38
    u32 w3C;         // +0x3C
    u32 w40;         // +0x40
    u32 w44;         // +0x44
    u8 _48[2];
    u8 quatMode;     // +0x4A
    u8 _4B[5];
    s64 start;       // +0x50
    s64 dur;         // +0x58
};

extern "C" f32 lbl_801E7ED8;
extern "C" f32 lbl_801E7EFC;
extern "C" f32 lbl_80239B10[3];

extern "C" double fn_800821E8(double, double);
extern "C" unsigned fn_80130E4C(s64 x, s64 d, s64* rem);
extern "C" void fn_800AB260(f32* out, f32* a, f32* b, f32 t);
extern "C" void fn_800AB678(f32* out, f32* a, f32* b, f32 t);
extern "C" void fn_801322E4(Track*, f32* out, int i0, int i1, f32 frac);
extern "C" void fn_801323A4(Track*, int arg, int i0, int i1, f32 frac);
extern "C" void fn_80132688(Track*, f32* out, int i0, int i1, f32 frac);
extern "C" void fn_80132730(Track*, int, s64 t, int* i0, int* i1, f32* frac, int* cursor);
extern "C" void fn_801328FC(Track*, int, s64 t, int* i0, int* i1, f32* frac);

#define VCALL(T, SLOT, RET, ARGS) ((RET(*) ARGS)(T)->vt[(SLOT) / 4])

static inline f32 ratio(f32 num, f32 den) {
    return den < lbl_801E7EFC ? lbl_801E7ED8 : num / den;
}

static inline f32 u18(s64 x) {
    return (f32)(u32)(x >> 18);
}

extern "C" void fn_80132688(Track* self, f32* out, int i0, int i1, f32 frac) {
    f32* d = self->owner->data;
    if (self->quatMode == 0) {
        f32* a = d + i0 * 4;
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        out[3] = a[3];
    } else if (self->quatMode == 3) {
        fn_800AB260(out, d + i0 * 4, d + i1 * 4, frac);
    } else {
        fn_800AB678(out, d + i0 * 4, d + i1 * 4, frac);
    }
}

extern "C" void fn_80132730(Track* self, int, s64 t, int* i0, int* i1, f32* frac, int* cursor) {
    s64* d = self->keys->data;
    if (d[*cursor] < t) {
        do {
            ++*cursor;
        } while (self->keys->data[*cursor] < t);
    } else if (t < d[*cursor - 1]) {
        do {
            --*cursor;
        } while (t < self->keys->data[*cursor - 1]);
    }
    *i1 = *cursor;
    *i0 = *cursor - 1;
    s64* k = self->keys->data;
    s64 prev = k[*i0];
    s64 next = k[*i1];
    f32 span = u18(next - prev);
    f32 part = u18(t - prev);
    *frac = ratio(part, span);
}

extern "C" void fn_801328FC(Track* self, int, s64 t, int* i0, int* i1, f32* frac) {
    s64* d = self->keys->data;
    f32 tf = u18(t);
    f32 step = u18(d[0]);
    *i0 = (int)(tf / step);
    *i1 = *i0 + 1;
    f32 rest = (f32)fn_800821E8(tf, step);
    *frac = rest / step;
}

// Locate the key pair around `time`. Returns 0 with *i0 = key index when the
// track snaps to one key (vtable +0x80 / +0x9C / +0xA8), else 1 with the
// key pair and fraction.
// Locate the key pair around `time` (inlined three times in retail):
// ok = 0 with *i0 = key index when the track snaps to one key (vtable
// +0x80 / +0x9C / +0xA8), ok = 1 with the key pair and fraction.
#define LOCATE(self, time, cursor, i0, i1, frac, ok) \
    s64 rel = time - self->start; \
    KeyVec* kv = self->keys; \
    s64 base, end, last, dur; \
    if (!self->uniform) { \
        base = kv->data[0]; \
        dur = self->dur; \
        end = base + dur; \
        last = kv->data[kv->count - 1]; \
    } else { \
        base = 0; \
        dur = self->dur; \
        end = dur; \
        last = (s64)(self->owner->count - 1) * kv->data[0]; \
    } \
    if (dur == 0) { \
        (*(i0)) = 0; \
        { ok = 0; goto locate_done; } \
    } \
    s64 t; \
    if (rel > end) { \
        switch (self->mode) { \
        case 0: \
        case 3: { \
            s64 rem; \
            fn_80130E4C(rel - base, dur, &rem); \
            t = base + rem; \
            if ((*(cursor)) != 1 && t < self->keys->data[(*(cursor)) - 1]) { \
                (*(cursor)) = 1; \
            } \
            break; \
        } \
        case 1: \
            (*(i0)) = self->keys->count - 1; \
            { ok = 0; goto locate_done; } \
        case 2: { \
            s64 rem; \
            unsigned q = fn_80130E4C(rel - base, dur, &rem); \
            if (q & 1) { \
                t = end - rem; \
            } else { \
                t = base + rem; \
            } \
            break; \
        } \
        default: \
            (*(i0)) = 0; \
            { ok = 0; goto locate_done; } \
        } \
    } else if (rel < base) { \
        (*(i0)) = 0; \
        { ok = 0; goto locate_done; } \
    } else { \
        t = rel; \
    } \
    if (t > last) { \
        if (self->mode != 3) { \
            (*(i0)) = VCALL(self, 0x90, int, (Track*))(self) - 1; \
            { ok = 0; goto locate_done; } \
        } \
        (*(i0)) = self->keys->count - 1; \
        (*(i1)) = 0; \
        f32 num, den; \
        if (!self->uniform) { \
            num = u18(t - last); \
            den = u18(end - last); \
        } else { \
            den = u18(self->keys->data[0]); \
            num = (f32)fn_800821E8(u18(t), den); \
        } \
        (*(frac)) = ratio(num, den); \
        { ok = 1; goto locate_done; } \
    } \
    if (!self->uniform) { \
        fn_80132730(self, 0, t, i0, i1, frac, cursor); \
    } else { \
        fn_801328FC(self, 0, t, i0, i1, frac); \
    } \
    { ok = 1; goto locate_done; } \
locate_done:;

// Sample entry reached through the vtable; arg is forwarded to the snap slot.
extern "C" int fn_801329B4(Track* self, int arg, s64 time) {
    int i0, i1;
    f32 frac;
    int ok;
    LOCATE(self, time, &self->cursor, &i0, &i1, &frac, ok)
    if (ok) {
        fn_801323A4(self, arg, i0, i1, frac);
    } else {
        VCALL(self, 0x80, void, (Track*, int, int))(self, i0, arg);
    }
    return 1;
}

extern "C" s64 fn_80132E50(Track* self) {
    s64 first = 0;
    if (VCALL(self, 0x90, int, (Track*))(self) != 0) {
        first = VCALL(self, 0xD4, s64, (Track*, int))(self, 0);
    }
    return self->start + first;
}

extern "C" s64 fn_80132EC0(Track* self) {
    s64 len = 0;
    if (VCALL(self, 0x90, int, (Track*))(self) != 0) {
        len = VCALL(self, 0x70, s64, (Track*))(self) + self->dur;
    }
    return self->start + len;
}

extern "C" int fn_80132F40(Track* self, void* a, void* b, s64 time) {
    return VCALL(self, 0x64, int, (Track*, void*, void*, s64, int*, int))(self, a, b, time, &self->cursor, 0);
}

extern "C" int fn_80132F74(Track* self, f32* quat, f32* vec, s64 time, int* cursor) {
    int i0, i1;
    f32 frac;
    int ok;
    LOCATE(self, time, cursor, &i0, &i1, &frac, ok)
    if (ok) {
        fn_801322E4(self, vec, i0, i1, frac);
        fn_80132688(self, quat, i0, i1, frac);
    } else {
        f32* v = VCALL(self, 0x9C, f32*, (Track*, int))(self, i0);
        vec[0] = v[0];
        vec[1] = v[1];
        vec[2] = v[2];
    }
    return 1;
}

extern "C" int fn_80133494(Track* self, void* out, s64 time) {
    return VCALL(self, 0x5C, int, (Track*, void*, s64, int*, int))(self, out, time, &self->cursor, 0);
}

extern "C" int fn_801334C8(Track* self, f32* out, s64 time, int* cursor) {
    int i0, i1;
    f32 frac;
    int ok;
    LOCATE(self, time, cursor, &i0, &i1, &frac, ok)
    if (ok) {
        fn_80132688(self, out, i0, i1, frac);
    } else {
        f32* v = VCALL(self, 0xA8, f32*, (Track*, int))(self, i0);
        out[0] = v[0];
        out[1] = v[1];
        out[2] = v[2];
        out[3] = v[3];
    }
    return 1;
}

extern "C" int fn_801339F4(Track* self) {
    int differs = self->pose[0] != lbl_80239B10[0] || self->pose[1] != lbl_80239B10[1] || self->pose[2] != lbl_80239B10[2];
    if (differs) {
        return 0;
    }
    if (self->w3C != 0 || self->w40 != 0 || self->w44 != 0) {
        return 0;
    }
    return 1;
}
