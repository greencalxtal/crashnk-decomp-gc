// ig unit .text 0x800D34B0-0x800D442C
// Keyed-track sampling: six helpers evaluate one key (a 3-vector position,
// a 4-vector, and 1-2 scalars, each a polynomial in t and t*t) and five
// emitters walk a run of keys, feeding every sample to a sink object through
// its vtable. A non-0 sink binds the holder for the run (refcounted at
// sink+0x18); with a 0 sink the holder itself is the target.
#include "ig/ig_object.h"

extern "C" {
void* fn_800AE070(void* vec, igS32 format);
void fn_800D6424(void* obj, igS32 idx, igF32 value);
void fn_800D6454(void* obj, igS32 idx, void* buf);
void fn_800D442C(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D3AA4(const void* src, igF32* o3, igF32* o4, igF32 t, igF32 t2);
void fn_800D3DB4(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D37B8(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D40F4(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
}

// Only the field the emitters touch: the bound holder at +0x18.
struct TrackSink {
    void* vt;
    igS32 _04[5];
    igObject* bound;
};

typedef void (*VtSlot)(void* self, igS32 idx, void* arg);
typedef void (*VtSlotF)(void* self, igS32 idx, igF32 arg);
#define VT(O, OFF) (((VtSlot*)*(void**)(O))[(OFF) / 4])
#define VTF(O, OFF) (((VtSlotF*)*(void**)(O))[(OFF) / 4])

#define SINK_BIND(S, H)                             \
    do {                                            \
        if (H) (H)->addRef();                       \
        if ((S)->bound) (S)->bound->release();      \
        (S)->bound = (H);                           \
    } while (0)

#define SINK_UNBIND(S)                              \
    do {                                            \
        if ((S)->bound) (S)->bound->release();      \
        (S)->bound = 0;                          \
    } while (0)

/* Shape A: position (quadratic), 4-vector (linear), scalar (quadratic). */
extern "C" void fn_800D34B0(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    igF32 p[3];
    p[0] = s[0] + s[3] * t;
    p[1] = s[1] + s[4] * t;
    p[2] = s[2] + s[5] * t;
    o3[0] = p[0] + s[6] * t2;
    o3[1] = p[1] + s[7] * t2;
    o3[2] = p[2] + s[8] * t2;
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
    *o1 = (s[21] + s[23] * t) + s[25] * t2;
}

/* Shape B: position (quadratic), 4-vector (linear), 2-vector (quadratic). */
extern "C" void fn_800D37B8(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    igF32 p[3];
    p[0] = s[0] + s[3] * t;
    p[1] = s[1] + s[4] * t;
    p[2] = s[2] + s[5] * t;
    o3[0] = p[0] + s[6] * t2;
    o3[1] = p[1] + s[7] * t2;
    o3[2] = p[2] + s[8] * t2;
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
    o2[0] = (s[21] + s[23] * t) + s[25] * t2;
    o2[1] = (s[22] + s[24] * t) + s[26] * t2;
}

/* Shape C: position and 4-vector (both quadratic), no scalar output.
 * The retail callers also pass a fourth pointer that is never read. */
extern "C" void fn_800D3AA4(const void* src, igF32* o3, igF32* o4, igF32 t, igF32 t2) {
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
}

/* Shape D: as C, plus a scalar that is linear in t. */
extern "C" void fn_800D3DB4(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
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
    *o1 = s[21] + s[23] * t;
}

/* Shape E: as C, plus a 2-vector that is linear in t. */
extern "C" void fn_800D40F4(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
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
    o2[0] = s[21] + s[23] * t;
    o2[1] = s[22] + s[24] * t;
}

/* Emitters: samples keys [start, start+count) of base (stride bytes apart).
 * Sink set: samples go to sink (slots 84/8C, then fn_800D6454 with the 2-vector).
 * Sink 0: samples go to holder (slots 68/98/D0). */
extern "C" void fn_800D3590(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D37B8(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D37B8(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D38C8(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            fn_800D3AA4(base + i * stride, o3, o4, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            fn_800D3AA4(base + i * stride, o3, o4, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
        }
    }
}

extern "C" void fn_800D3BAC(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D3DB4(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D3DB4(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

extern "C" void fn_800D3ECC(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D40F4(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D40F4(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D4224(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D442C(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D442C(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}
