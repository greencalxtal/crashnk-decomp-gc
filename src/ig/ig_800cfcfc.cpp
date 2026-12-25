// ig unit .text 0x800CFCFC-0x800D1900
// Keyed-track sampling with a linear position (compare ig_800d34b0.cpp): helpers
// evaluate one key and emitters walk a run of keys, feeding every sample to a
// sink object through its vtable. A non-0 sink binds the holder for the run
// (refcounted at sink+0x18); with a 0 sink the holder itself is the target.
#include "ig/ig_object.h"

/* retail keeps separate fmuls/fadds in the vector sums */
#pragma fp_contract off

extern "C" {
void* fn_800AE070(void* vec, igS32 format);
void fn_800D6424(void* obj, igS32 idx, igF32 value);
void fn_800D6454(void* obj, igS32 idx, void* buf);
void fn_800D0464(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D0774(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D0A7C(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D0D4C(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D1008(const void* src, igF32* o3, igF32* o4, igF32 t, igF32 t2);
void fn_800D12E8(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D15F8(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D1900(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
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
        (S)->bound = 0;                             \
    } while (0)

/* Position and 2-vector only; inlined into fn_800CFCFC. */
static inline void sampleKey2(const void* src, igF32* o3, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 p[2];
    p[0] = s[21] + s[23] * t;
    p[1] = s[22] + s[24] * t;
    o2[0] = p[0] + s[25] * t2;
    o2[1] = p[1] + s[26] * t2;
}

/* Position and linear 4-vector only; inlined into fn_800CFFAC. */
static inline void sampleKey4(const void* src, igF32* o3, igF32* o4, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
}

extern "C" void fn_800CFCFC(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o2[2];
            sampleKey2(base + i * stride, o3, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o2[2];
            sampleKey2(base + i * stride, o3, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800CFFAC(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            sampleKey4(base + i * stride, o3, o4, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            sampleKey4(base + i * stride, o3, o4, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
        }
    }
}

extern "C" void fn_800D025C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D0464(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D0464(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

/* Position linear, 4-vector quadratic, scalar linear. */
extern "C" void fn_800D0464(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 q[4];
    q[0] = s[9] + s[13] * t;
    q[1] = s[10] + s[14] * t;
    q[2] = s[11] + s[15] * t;
    q[3] = s[12] + s[16] * t;
    o4[0] = q[0] + s[17] * t2;
    o4[1] = q[1] + s[18] * t2;
    o4[2] = q[2] + s[19] * t2;
    o4[3] = q[3] + s[20] * t2;
    *o1 = s[21] + s[23] * t;
}

extern "C" void fn_800D054C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D0774(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D0774(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

/* Position linear, 4-vector quadratic, 2-vector linear. */
extern "C" void fn_800D0774(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 q[4];
    q[0] = s[9] + s[13] * t;
    q[1] = s[10] + s[14] * t;
    q[2] = s[11] + s[15] * t;
    q[3] = s[12] + s[16] * t;
    o4[0] = q[0] + s[17] * t2;
    o4[1] = q[1] + s[18] * t2;
    o4[2] = q[2] + s[19] * t2;
    o4[3] = q[3] + s[20] * t2;
    o2[0] = s[21] + s[23] * t;
    o2[1] = s[22] + s[24] * t;
}

extern "C" void fn_800D0874(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D0A7C(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D0A7C(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

/* Position linear, 4-vector linear, scalar quadratic. */
extern "C" void fn_800D0A7C(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
    *o1 = (s[21] + s[23] * t) + s[25] * t2;
}

extern "C" void fn_800D0B24(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D0D4C(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D0D4C(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

/* Position linear, 4-vector linear, 2-vector quadratic. */
extern "C" void fn_800D0D4C(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
    igF32 p[2];
    p[0] = s[21] + s[23] * t;
    p[1] = s[22] + s[24] * t;
    o2[0] = p[0] + s[25] * t2;
    o2[1] = p[1] + s[26] * t2;
}

extern "C" void fn_800D0E2C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            fn_800D1008(base + i * stride, o3, o4, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4];
            fn_800D1008(base + i * stride, o3, o4, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
        }
    }
}

/* Position linear, 4-vector quadratic, no third output. */
extern "C" void fn_800D1008(const void* src, igF32* o3, igF32* o4, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 q[4];
    q[0] = s[9] + s[13] * t;
    q[1] = s[10] + s[14] * t;
    q[2] = s[11] + s[15] * t;
    q[3] = s[12] + s[16] * t;
    o4[0] = q[0] + s[17] * t2;
    o4[1] = q[1] + s[18] * t2;
    o4[2] = q[2] + s[19] * t2;
    o4[3] = q[3] + s[20] * t2;
}

extern "C" void fn_800D10E0(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D12E8(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D12E8(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

/* Position linear, 4-vector quadratic, scalar linear. */
extern "C" void fn_800D12E8(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 q[4];
    q[0] = s[9] + s[13] * t;
    q[1] = s[10] + s[14] * t;
    q[2] = s[11] + s[15] * t;
    q[3] = s[12] + s[16] * t;
    o4[0] = q[0] + s[17] * t2;
    o4[1] = q[1] + s[18] * t2;
    o4[2] = q[2] + s[19] * t2;
    o4[3] = q[3] + s[20] * t2;
    *o1 = s[21] + s[23] * t;
}

extern "C" void fn_800D13D0(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D15F8(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D15F8(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

/* Position linear, 4-vector quadratic, 2-vector linear. */
extern "C" void fn_800D15F8(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    o3[0] = s[0] + s[3] * t;
    o3[1] = s[1] + s[4] * t;
    o3[2] = s[2] + s[5] * t;
    igF32 q[4];
    q[0] = s[9] + s[13] * t;
    q[1] = s[10] + s[14] * t;
    q[2] = s[11] + s[15] * t;
    q[3] = s[12] + s[16] * t;
    o4[0] = q[0] + s[17] * t2;
    o4[1] = q[1] + s[18] * t2;
    o4[2] = q[2] + s[19] * t2;
    o4[3] = q[3] + s[20] * t2;
    o2[0] = s[21] + s[23] * t;
    o2[1] = s[22] + s[24] * t;
}

extern "C" void fn_800D16F8(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D1900(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D1900(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}
