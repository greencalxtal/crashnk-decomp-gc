// Engine unit .text 0x8011AB94..0x8011B510: field setup of a class (fn_8011AB94),
// an interpolating float-track sampler (fn_8011AED0..fn_8011B14C) and the
// default-value getter of another class (fn_8011B3EC).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

// retail keeps the calls between the functions of this unit
#pragma auto_inline off

struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[0x38 - 0x35];
    igMetaObject* _38;
};

struct FloatList {
    igU8 _00[8];
    igS32 count;
    igS32 cap;
    igF32* data;

    void set(igS32 i, igF32 v) {
        if (count != 0 && i >= 0 && i < count)
            data[i] = v;
    }
};

struct TimeList {
    igU8 _00[0x10];
    igU32* data;
};

struct Track {
    igU8 _00[8];
    igS32 keyCount;      /* 0: the track shares the times of the sequence */
    TimeList* times;
    FloatList* values;
    FloatList* tangents; /* two control points per key */
};

struct TrackList {
    igU8 _00[0x10];
    Track** data;
};

struct Sequence {
    igU8 _00[8];
    igS32 keyCount;
    TimeList* times;
    igU8 _10[8];
    igS32 playMode;
    igS32 interpMode;
    igS32 trackCount;
    TrackList* tracks;
    igU8 _28[8];
    long long start;
    igU32 duration;
};

struct Player {
    igU8 _00[0x30];
    FloatList* output;
};

extern "C" {
extern igMetaObject* lbl_80232AA8;
extern igMetaObject* lbl_80232AB0;
extern igMetaObject* lbl_8023ADA8;
extern igMetaObject* lbl_8023ECA0;
extern igMetaObject* lbl_80240980;
extern igMetaObject* lbl_802409C0;
extern igMetaObject* lbl_80240A10;
extern char lbl_80219740[];
extern char lbl_80219980[];
void* fn_80056674(igMetaObject* meta, igS32 index);
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* names, igS32 count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 first);
void* fn_800575B0(void* context);
void fn_8011B14C(Sequence* self, FloatList* out, long long time);
}

static inline igMetaObject* cachedMeta(igMetaObject*& slot) {
    if (slot == 0)
        slot = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    return slot;
}

#define META_FIELD(i, slot)                       \
    f = (Field*)fn_80056674(meta, n + (i));       \
    cachedMeta(slot);                             \
    f->_38 = slot

extern "C" void fn_8011AB94() {
    igMetaObject* meta = lbl_802409C0;
    char* base = lbl_80219740;
    igS32 n = fn_80056B18(meta);
    Field* f;
    fn_800566BC(meta, base + 0x2C, 9);
    META_FIELD(0, lbl_80240980);
    META_FIELD(1, lbl_80232AB0);
    META_FIELD(2, lbl_80232AB0);
    META_FIELD(3, lbl_80232AA8);
    META_FIELD(4, lbl_8023ECA0);
    f->_34 = 1;
    f->_26 = 0;
    META_FIELD(5, lbl_8023ADA8);
    META_FIELD(6, lbl_80240A10);
    META_FIELD(7, lbl_80240980);
    META_FIELD(8, lbl_8023ECA0);
    f->_34 = 1;
    f->_26 = 0;
    fn_80056738(meta, base + 0xB8, base + 0xDC, base + 0x100, n);
}

/* Writes the first (fromEnd == 0) or last key of every track. */
extern "C" void fn_8011AED0(Sequence* self, FloatList* out, igS32 fromEnd) {
    if (fromEnd == 0) {
        for (igS32 i = 0; i < self->trackCount; i++) {
            FloatList* values = self->tracks->data[i]->values;
            if (values->count > 0)
                out->set(i, values->data[0]);
        }
    } else {
        for (igS32 i = 0; i < self->trackCount; i++) {
            FloatList* values = self->tracks->data[i]->values;
            out->set(i, values->data[values->count - 1]);
        }
    }
}

/* Finds the pair of keys around `time` and the blend factor between them. */
extern "C" void fn_8011AFB0(Sequence* self, igS32* i0, igS32* i1, igF32* frac,
                            TimeList* times, igS32 count, igU32 time) {
    if (count <= 0) {
        *i0 = 0;
        *i1 = 0;
        *frac = 0.0f;
        return;
    }
    for (*i1 = 0; *i1 < count && time > times->data[*i1]; (*i1)++) {}
    if (*i1 >= count) {
        if (self->playMode == 3) {
            *i0 = count - 1;
            *i1 = 0;
            *frac = (igF32)(time - times->data[*i0]) /
                    (igF32)(self->duration - times->data[*i0]);
        } else {
            *i1 = count - 1;
            *i0 = count - 1;
            *frac = 0.0f;
        }
    } else if (*i1 == 0) {
        *i0 = 0;
        *frac = 0.0f;
    } else {
        *i0 = *i1 - 1;
        *frac = (igF32)(time - times->data[*i0]) /
                (igF32)(times->data[*i1] - times->data[*i0]);
    }
}

extern "C" void fn_8011B128(Sequence* self, Player* player, long long time) {
    fn_8011B14C(self, player->output, time);
}

extern "C" void fn_8011B14C(Sequence* self, FloatList* out, long long time) {
    long long t = time - self->start;
    if (t <= 0) {
        fn_8011AED0(self, out, 0);
        return;
    }
    igU32 ticks = (igU32)(t >> 18);
    if (self->playMode == 1 && ticks > self->duration) {
        fn_8011AED0(self, out, 1);
        return;
    }
    if (self->playMode == 4 && ticks >= self->duration * 2) {
        fn_8011AED0(self, out, 0);
        return;
    }
    igU32 local;
    if (self->playMode == 2 || self->playMode == 4) {
        igU32 period = self->duration * 2;
        local = ticks % period;
        if (local > self->duration)
            local = period - local;
    } else {
        local = ticks % self->duration;
    }

    igS32 i0, i1;
    igF32 frac;
    fn_8011AFB0(self, &i0, &i1, &frac, self->times, self->keyCount, local);
    for (igS32 i = 0; i < self->trackCount; i++) {
        Track* track = self->tracks->data[i];
        if (track->values->count <= 0)
            continue;
        igS32 k0, k1;
        igF32 s;
        if (track->keyCount > 0) {
            fn_8011AFB0(self, &k0, &k1, &s, track->times, track->keyCount, local);
        } else {
            k0 = i0;
            k1 = i1;
            s = frac;
        }
        igF32 value;
        if (self->interpMode == 2) {
            /* cubic Bezier, de Casteljau */
            igF32 p0 = track->values->data[k0];
            igF32 p1 = track->tangents->data[k0 * 2];
            igF32 p2 = track->tangents->data[k0 * 2 + 1];
            igF32 p3 = track->values->data[k1];
            igF32 a = s * (p1 - p0) + p0;
            igF32 b = s * (p2 - p1) + p1;
            igF32 c = s * (p3 - p2) + p2;
            igF32 d = s * (b - a) + a;
            igF32 e = s * (c - b) + b;
            value = s * (e - d) + d;
        } else if (self->interpMode == 1) {
            igF32 v0 = track->values->data[k0];
            value = s * (track->values->data[k1] - v0) + v0;
        } else {
            value = track->values->data[k0];
        }
        out->set(i, value);
    }
}

/* Drops one reference of p (count at +4, destroyed at zero). */
static inline void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_8011B3EC() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80219980;
        *(void**)((char*)obj + 0xC) = 0;
        *(void**)((char*)obj + 0x10) = 0;
        *(void**)((char*)obj + 0x14) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80219980;
        release_ref(*(void**)((char*)obj + 0x14));
        release_ref(*(void**)((char*)obj + 0x10));
        release_ref(*(void**)((char*)obj + 0xC));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
