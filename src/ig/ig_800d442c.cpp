// ig unit .text 0x800D442C-0x800D48C4
// Keyed-track sampling, the quadratic twin of the fn_800D34B0 group: two
// helpers evaluate one key (a 3-vector, a 4-vector, and a scalar or 2-vector,
// each polynomial in t and t*t) and fn_800D454C walks a run of keys, feeding
// each sample to a sink object through its vtable. A non-0 sink binds the
// holder for the run (refcounted at sink+0x18); with a 0 sink the holder
// itself is the target.
#include "ig/ig_object.h"

extern "C" {
void* fn_800AE070(void* vec, igS32 format);
void fn_800D6454(void* obj, igS32 idx, void* buf);
void fn_800D4774(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
}

// Only the field the emitters touch: the bound holder at +0x18.
struct TrackSink {
    void* vt;
    igS32 _04[5];
    igObject* bound;
};

typedef void (*VtSlot)(void* self, igS32 idx, void* arg);
#define VT(O, OFF) (((VtSlot*)*(void**)(O))[(OFF) / 4])

#define SINK_BIND(S, H)                             \
    do {                                            \
        if (H) (H)->addRef();                       \
        if ((S)->bound) (S)->bound->release();      \
        (S)->bound = (H);                           \
    } while (0)

#define SINK_UNBIND(S)                              \
    do {                                            \
        if ((S)->bound) (S)->bound->release();      \
        (S)->bound = 0;                             \
    } while (0)

/* Shape C: position, 4-vector and scalar, all quadratic in t. */
extern "C" void fn_800D442C(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    igF32 p[3];
    p[0] = s[0] + s[3] * t;
    p[1] = s[1] + s[4] * t;
    p[2] = s[2] + s[5] * t;
    o3[0] = p[0] + s[6] * t2;
    o3[1] = p[1] + s[7] * t2;
    o3[2] = p[2] + s[8] * t2;
    o4[0] = (s[9] + s[13] * t) + s[17] * t2;
    o4[1] = (s[10] + s[14] * t) + s[18] * t2;
    o4[2] = (s[11] + s[15] * t) + s[19] * t2;
    o4[3] = (s[12] + s[16] * t) + s[20] * t2;
    *o1 = (s[21] + s[23] * t) + s[25] * t2;
}

/* Same as fn_800D442C with a 2-vector in place of the scalar. */
extern "C" void fn_800D4774(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    igF32 p[3];
    p[0] = s[0] + s[3] * t;
    p[1] = s[1] + s[4] * t;
    p[2] = s[2] + s[5] * t;
    o3[0] = p[0] + s[6] * t2;
    o3[1] = p[1] + s[7] * t2;
    o3[2] = p[2] + s[8] * t2;
    o4[0] = (s[9] + s[13] * t) + s[17] * t2;
    o4[1] = (s[10] + s[14] * t) + s[18] * t2;
    o4[2] = (s[11] + s[15] * t) + s[19] * t2;
    o4[3] = (s[12] + s[16] * t) + s[20] * t2;
    o2[0] = (s[21] + s[23] * t) + s[25] * t2;
    o2[1] = (s[22] + s[24] * t) + s[26] * t2;
}

/* Emits count keys from start, one sample each to the sink (or the holder). */
extern "C" void fn_800D454C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D4774(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D4774(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}
