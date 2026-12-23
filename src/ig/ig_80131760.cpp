// Engine unit .text 0x80131760..0x80132688: igTransformSequence, the key
// access half (the time search and sampling half is igA_80132688.cpp).
//
//   +0x08 translations (vec3)   +0x0C rotations (quat, or euler degrees)
//   +0x10 scales (vec3)         +0x2C pivot
//   +0x38 key times             +0x3C/40/44 tangents, two vec3 per key
//   +0x48 channel mask: 1 translation, 2 quaternion, 4 euler, 8 scale
//   +0x49/4A/4B interpolation of translation/rotation/scale
//     (0 step, 1 linear, 2 tangents, 3 slerp)
//
// Matrices are 16 floats with the translation at [12..14].

#include "ig/ig_twins.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

struct KeyList {
    s32 _00;
    u32 ref;    // +0x04
    s32 count;  // +0x08
    s32 cap;    // +0x0C
    f32* data;  // +0x10
};

struct Sequence {
    u8 _00[8];
    KeyList* trans;     // +0x08
    KeyList* rot;       // +0x0C
    KeyList* scale;     // +0x10
    u8 _14[0x18];
    f32 pivot[3];       // +0x2C
    KeyList* times;     // +0x38
    KeyList* transTan;  // +0x3C
    KeyList* rotTan;    // +0x40
    KeyList* scaleTan;  // +0x44
    u8 channels;        // +0x48
    u8 transMode;       // +0x49
    u8 rotMode;         // +0x4A
    u8 scaleMode;       // +0x4B
};

extern "C" igMetaObject* lbl_80242268;
extern "C" const char lbl_8021D428[];  // "_interpolationMethod"
extern "C" const f32 lbl_801E7EF8;     // degrees to radians

extern "C" void* fn_80056688(igMetaObject* meta, const char* name);
extern "C" void fn_80020F3C(void* field, u32 index, u8 value);
extern "C" void* fn_8005A8B4(void* self);        // memory pool of an object
extern "C" KeyList* fn_800A4C58(void* pool);     // new vec3 list
extern "C" KeyList* fn_800A62C0(void* pool);     // new quaternion list
extern "C" void fn_800282F4(void* list, s32 count, s32 elementSize);
extern "C" void fn_800A66FC(f32* m);             // identity
extern "C" void fn_800A70F4(f32* m, const f32* s);
extern "C" void fn_800A7450(f32* m, f32 x, f32 y, f32 z);
extern "C" void fn_800AAF98(const f32* q, f32* m);
extern "C" void fn_800AD840(f32* out, const f32* a, const f32* b, f32 t);
extern "C" void fn_800AD880(f32* out, const f32* in, const f32* m);
extern "C" void fn_800AD9F4(f32* out, const f32* p0, const f32* a, const f32* b, const f32* p1, f32 t);
extern "C" void fn_80132688(Sequence* self, f32* out, int i0, int i1, f32 frac);
extern "C" void fn_801322E4(Sequence* self, f32* out, int i0, int i1, f32 frac);

static inline void ref(KeyList* list) {
    if (list)
        list->ref++;
}

static inline void release(KeyList* list) {
    if (list) {
        list->ref--;
        if ((list->ref & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)list);
    }
}

static inline void clear(KeyList*& slot) {
    release(slot);
    slot = 0;
}

static inline void assign(KeyList*& slot, KeyList* list) {
    ref(list);
    release(slot);
    slot = list;
    release(list);
}

static inline void setCount(KeyList* list, s32 count, s32 elementSize) {
    if (count >= 0) {
        if (count <= list->cap)
            list->count = count;
        else
            fn_800282F4(list, count, elementSize);
    }
}

// pose = pivot - m * pivot, so the key transform happens around the pivot
static inline void applyPivot(const Sequence* self, f32* m) {
    f32 moved[3];
    f32 pivot[3];
    pivot[0] = self->pivot[0];
    pivot[1] = self->pivot[1];
    pivot[2] = self->pivot[2];
    fn_800AD880(moved, pivot, m);
    pivot[0] -= moved[0];
    pivot[1] -= moved[1];
    pivot[2] -= moved[2];
    m[12] = pivot[0];
    m[13] = pivot[1];
    m[14] = pivot[2];
}

// matrix of one key
extern "C" void fn_80131760(Sequence* self, int key, f32* m) {
    u8 rotated = 0;
    fn_800A66FC(m);
    if (self->channels & 2) {
        fn_800AAF98(self->rot->data + key * 4, m);
        rotated = 1;
    } else if (self->channels & 4) {
        const f32 k = lbl_801E7EF8;
        const f32* e = self->rot->data + key * 4;
        fn_800A7450(m, k * e[0], k * e[1], k * e[2]);
        rotated = 1;
    }
    if (rotated)
        applyPivot(self, m);
    if (self->channels & 1) {
        const f32* t = self->trans->data + key * 3;
        m[12] += t[0];
        m[13] += t[1];
        m[14] += t[2];
    }
    if (self->channels & 8) {
        const f32* s = self->scale->data + key * 3;
        f32 scale[3];
        scale[0] = s[0];
        scale[1] = s[1];
        scale[2] = s[2];
        fn_800A70F4(m, scale);
    }
}

// default interpolation of the three channel kinds
extern "C" void fn_80131918() {
    if (lbl_80242268) {
        void* field = fn_80056688(lbl_80242268, lbl_8021D428);
        if (field) {
            fn_80020F3C(field, 0, 1);
            fn_80020F3C(field, 1, 3);
            fn_80020F3C(field, 2, 1);
        }
    }
}

// set the interpolation of one channel; method 2 needs a tangent list
extern "C" void fn_80131990(Sequence* self, int channel, u32 method) {
    if (!(self->channels & channel))
        return;
    switch (channel) {
    case 1:
        if (method <= 2) {
            self->transMode = method;
            if (method == 2) {
                assign(self->transTan, fn_800A4C58(fn_8005A8B4(self)));
                setCount(self->transTan, self->times->count * 2, 0xC);
            } else {
                clear(self->transTan);
            }
        }
        break;
    case 2:
        if (method <= 1 || method == 3) {
            self->rotMode = method;
            clear(self->rotTan);
        }
        break;
    case 4:
        if (method <= 2) {
            self->rotMode = method;
            if (method == 2) {
                assign(self->rotTan, fn_800A4C58(fn_8005A8B4(self)));
                setCount(self->rotTan, self->times->count * 2, 0xC);
            } else {
                clear(self->rotTan);
            }
        }
        break;
    case 8:
        if (method <= 2) {
            self->scaleMode = method;
            if (method == 2) {
                assign(self->scaleTan, fn_800A4C58(fn_8005A8B4(self)));
                setCount(self->scaleTan, self->times->count * 2, 0xC);
            } else {
                clear(self->scaleTan);
            }
        }
        break;
    }
}

extern "C" int fn_80131D10(Sequence* self, int channel) {
    if (!(self->channels & channel))
        return -1;
    switch (channel) {
    case 1:
        return self->transMode;
    case 2:
    case 4:
        return self->rotMode;
    case 8:
        return self->scaleMode;
    }
    return -1;
}

// choose the animated channels and (de)allocate their key lists
extern "C" void fn_80131D74(Sequence* self, u8 channels) {
    if ((channels & 2) && (channels & 4))
        return;
    u8 old = self->channels;
    self->channels = channels;
    if (channels & 1) {
        self->transMode = 1;
        if (!(old & 1)) {
            assign(self->trans, fn_800A4C58(fn_8005A8B4(self)));
            setCount(self->trans, self->times->count, 0xC);
        }
    } else {
        clear(self->trans);
    }
    clear(self->transTan);
    if ((channels & 2) || (channels & 4)) {
        if (!(old & 2) && !(old & 4)) {
            assign(self->rot, fn_800A62C0(fn_8005A8B4(self)));
            setCount(self->rot, self->times->count, 0x10);
        }
        if (channels & 2)
            self->rotMode = 3;
        else
            self->rotMode = 1;
    } else {
        clear(self->rot);
    }
    clear(self->rotTan);
    if (channels & 8) {
        if (!(old & 8)) {
            assign(self->scale, fn_800A4C58(fn_8005A8B4(self)));
            setCount(self->scale, self->times->count, 0xC);
        }
        self->scaleMode = 1;
    } else {
        clear(self->scale);
    }
    clear(self->scaleTan);
}

// set the in and out tangent of one key
extern "C" void fn_80132180(Sequence* self, int key, int channel, const f32* in, const f32* out) {
    if (!(self->channels & channel))
        return;
    KeyList* list = 0;
    if (channel & 1)
        list = self->transTan;
    else if ((channel & 2) || (channel & 4))
        list = self->rotTan;
    else if (channel & 8)
        list = self->scaleTan;
    if (list->count == 0)
        setCount(list, self->times->count * 2, 0xC);
    if (list->count != 0 && key * 2 >= 0 && key * 2 < list->count) {
        f32* d = list->data + key * 6;
        d[0] = in[0];
        d[1] = in[1];
        d[2] = in[2];
    }
    if (list->count != 0 && key * 2 + 1 >= 0 && key * 2 + 1 < list->count) {
        f32* d = list->data + (key * 2 + 1) * 3;
        d[0] = out[0];
        d[1] = out[1];
        d[2] = out[2];
    }
}

extern "C" f32* fn_801322BC(Sequence* self, int key) {
    if (self->channels & 4)
        return self->rot->data + key * 4;
    return 0;
}

#pragma dont_inline on

// translation between keys i0 and i1
extern "C" void fn_801322E4(Sequence* self, f32* out, int i0, int i1, f32 frac) {
    if (self->transMode == 0) {
        const f32* p = self->trans->data + i0 * 3;
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
    } else if (self->transMode == 1) {
        const f32* p = self->trans->data;
        fn_800AD840(out, p + i0 * 3, p + i1 * 3, frac);
    } else {
        const f32* p = self->trans->data;
        const f32* t = self->transTan->data;
        fn_800AD9F4(out, p + i0 * 3, t + i0 * 6, t + (i0 * 2 + 1) * 3, p + i1 * 3, frac);
    }
}

#pragma dont_inline reset

// matrix interpolated between keys i0 and i1
extern "C" void fn_801323A4(Sequence* self, f32* m, int i0, int i1, f32 frac) {
    fn_800A66FC(m);
    if (self->channels & 2) {
        f32 q[4];
        fn_80132688(self, q, i0, i1, frac);
        fn_800AAF98(q, m);
        applyPivot(self, m);
    } else if (self->channels & 4) {
        f32 e[3];
        if (self->rotMode == 0) {
            const f32* p = self->rot->data + i0 * 4;
            e[0] = p[0];
            e[1] = p[1];
            e[2] = p[2];
        } else if (self->rotMode == 1) {
            const f32* p = self->rot->data;
            fn_800AD840(e, p + i0 * 4, p + i1 * 4, frac);
        } else {
            const f32* p = self->rot->data;
            const f32* t = self->rotTan->data;
            fn_800AD9F4(e, p + i0 * 4, t + i0 * 6, t + (i0 * 2 + 1) * 3, p + i1 * 4, frac);
        }
        const f32 k = lbl_801E7EF8;
        fn_800A7450(m, k * e[0], k * e[1], k * e[2]);
        applyPivot(self, m);
    }
    if (self->channels & 1) {
        f32 t[3];
        fn_801322E4(self, t, i0, i1, frac);
        m[12] += t[0];
        m[13] += t[1];
        m[14] += t[2];
    }
    if (self->channels & 8) {
        f32 s[3];
        if (self->scaleMode == 0) {
            const f32* p = self->scale->data + i0 * 3;
            s[0] = p[0];
            s[1] = p[1];
            s[2] = p[2];
        } else if (self->scaleMode == 1) {
            const f32* p = self->scale->data;
            fn_800AD840(s, p + i0 * 3, p + i1 * 3, frac);
        } else {
            const f32* p = self->scale->data;
            const f32* t = self->scaleTan->data;
            fn_800AD9F4(s, p + i0 * 3, t + i0 * 6, t + (i0 * 2 + 1) * 3, p + i1 * 3, frac);
        }
        fn_800A70F4(m, s);
    }
}
