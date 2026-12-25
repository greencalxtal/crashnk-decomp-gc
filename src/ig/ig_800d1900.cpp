// ig unit .text 0x800D1900-0x800D34B0
// Keyed-track sampling, sister of the fn_800D34B0 group: helpers evaluate one
// key (a 3-vector and optionally a 4-vector, a scalar or a 2-vector, each
// polynomial in t and t*t) and emitters walk a run of keys, feeding each sample
// to a sink object through its vtable. A non-0 sink binds the holder for the
// run (refcounted at sink+0x18); with a 0 sink the holder itself is the target.
#include "ig/ig_object.h"

extern "C" {
void* fn_800AE070(void* vec, igS32 format);
void fn_800D6424(void* obj, igS32 idx, igF32 value);
void fn_800D6454(void* obj, igS32 idx, void* buf);
void fn_800D1900(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D1C18(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D23C4(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D28CC(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D2B68(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D2E38(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
void fn_800D3178(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2);
void fn_800D34B0(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2);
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

/* Position, quadratic in t. */
static inline void samplePos(const igF32* s, igF32* o3, igF32 t, igF32 t2) {
    igF32 p[3];
    p[0] = s[0] + s[3] * t;
    p[1] = s[1] + s[4] * t;
    p[2] = s[2] + s[5] * t;
    o3[0] = p[0] + s[6] * t2;
    o3[1] = p[1] + s[7] * t2;
    o3[2] = p[2] + s[8] * t2;
}

extern "C" void fn_800D1900(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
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
    *o1 = (s[21] + s[23] * t) + s[25] * t2;
}

extern "C" void fn_800D19F0(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D1C18(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D1C18(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D1C18(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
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
    igF32 r[2];
    r[0] = s[21] + s[23] * t;
    r[1] = s[22] + s[24] * t;
    o2[0] = r[0] + s[25] * t2;
    o2[1] = r[1] + s[26] * t2;
}

extern "C" void fn_800D1D38(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3];
            samplePos(s, o3, t, t2);
            VT(sink, 0x84)(sink, i, o3);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3];
            samplePos(s, o3, t, t2);
            VT(holder, 0x68)(holder, i, o3);
        }
    }
}

extern "C" void fn_800D1F6C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3], o1;
            samplePos(s, o3, t, t2);
            o1 = s[21] + s[23] * t;
            VT(sink, 0x84)(sink, i, o3);
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3], o1;
            samplePos(s, o3, t, t2);
            o1 = s[21] + s[23] * t;
            VT(holder, 0x68)(holder, i, o3);
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

extern "C" void fn_800D21F4(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D23C4(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D23C4(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D23C4(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    samplePos(s, o3, t, t2);
    o2[0] = s[21] + s[23] * t;
    o2[1] = s[22] + s[24] * t;
}

extern "C" void fn_800D2464(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3], o1;
            samplePos(s, o3, t, t2);
            o1 = (s[21] + s[23] * t) + s[25] * t2;
            VT(sink, 0x84)(sink, i, o3);
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            const igF32* s = (const igF32*)(base + i * stride);
            igF32 o3[3], o1;
            samplePos(s, o3, t, t2);
            o1 = (s[21] + s[23] * t) + s[25] * t2;
            VT(holder, 0x68)(holder, i, o3);
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

extern "C" void fn_800D26FC(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D28CC(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D28CC(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D28CC(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    samplePos(s, o3, t, t2);
    igF32 r[2];
    r[0] = s[21] + s[23] * t;
    r[1] = s[22] + s[24] * t;
    o2[0] = r[0] + s[25] * t2;
    o2[1] = r[1] + s[26] * t2;
}

extern "C" void fn_800D298C(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D2B68(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D2B68(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
        }
    }
}

extern "C" void fn_800D2B68(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    samplePos(s, o3, t, t2);
    o4[0] = s[9] + s[13] * t;
    o4[1] = s[10] + s[14] * t;
    o4[2] = s[11] + s[15] * t;
    o4[3] = s[12] + s[16] * t;
}

extern "C" void fn_800D2C30(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D2E38(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D2E38(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}

extern "C" void fn_800D2E38(const void* src, igF32* o3, igF32* o4, igF32* o1, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    samplePos(s, o3, t, t2);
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

extern "C" void fn_800D2F50(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D3178(base + i * stride, o3, o4, o2, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6454(sink, i, o2);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o2[2];
            fn_800D3178(base + i * stride, o3, o4, o2, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VT(holder, 0xD0)(holder, i, o2);
        }
    }
}

extern "C" void fn_800D3178(const void* src, igF32* o3, igF32* o4, igF32* o2, igF32 t, igF32 t2) {
    const igF32* s = (const igF32*)src;
    samplePos(s, o3, t, t2);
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

extern "C" void fn_800D32A8(igS32 count, igU32 start, const char* base, igS32 stride,
                            igObject* holder, TrackSink* sink, igF32 t) {
    igF32 t2 = t * t;
    igU32 end = start + count;
    if (sink != 0) {
        SINK_BIND(sink, holder);
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D34B0(base + i * stride, o3, o4, &o1, t, t2);
            VT(sink, 0x84)(sink, i, o3);
            VT(sink, 0x8C)(sink, i, fn_800AE070(o4, 1));
            fn_800D6424(sink, i, o1);
        }
        SINK_UNBIND(sink);
    } else {
        for (igU32 i = start; i < end; i++) {
            igF32 o3[3], o4[4], o1;
            fn_800D34B0(base + i * stride, o3, o4, &o1, t, t2);
            VT(holder, 0x68)(holder, i, o3);
            VT(holder, 0x98)(holder, i, fn_800AE070(o4, 1));
            VTF(holder, 0xC8)(holder, i, o1);
        }
    }
}
