// DOL unit .text 0x80082340..0x8008306C: ctype-map string helpers and the
// steering input filter. Four 0x1248-byte records live in lbl_80234500; each
// holds the SI status copy at +0xC, filter state at +0x18, output at +0x44.
// Retail names unknown; the fn_ symbols are kept.
//
// EQUIVALENT. Byte fields are copied with byte loops, not 16/32-bit loads,
// and the clamp/divide helpers are written out in C.

#include "dolphin/types.h"

#define STEER_STRIDE 0x1248

typedef void (*SteerCallback)(s32 chan, s32 result);

static inline s8 clamp8s(s32 v) {
    if (v < -0x80) return -0x80;
    if (v > 0x7f) return 0x7f;
    return (s8)v;
}

static inline void copy_bytes(u8* d, const u8* s, s32 n) {
    while (n-- > 0) *d++ = *s++;
}

extern "C" {
extern u8 lbl_80234500[];
extern s32 lbl_80297580;
extern u8 __upper_map[];
extern u8 __lower_map[];

s32 SIReadSteering(s32 chan, void* buf);
s32 SIResetSteeringAsync(s32 chan, SteerCallback cb);
void fn_80083324(void* p);
void fn_80083614(void* a, void* b, void* c);
void fn_80083648(void* p);
s32 fn_8008346C(void* wheel, u32* out, const u8* params);
s32 fn_80083528(void* a, u32 b, void* c);
void fn_80084318(void* p);
void fn_800865D4(void (*cb)(void));
void fn_80082780(void);
void fn_800823C8(s32 chan, s32 result);
s32 fn_80082C90(u8* rec);

static inline u8* steer_rec(s32 i) { return lbl_80234500 + i * STEER_STRIDE; }

void fn_80082340(char* s) {
    while (*s != 0) {
        s8 c = (s8)*s;
        s8 r = (c == -1) ? (s8)-1 : (s8)__upper_map[(u8)c];
        *s++ = r;
    }
}

void fn_80082384(char* s) {
    while (*s != 0) {
        s8 c = (s8)*s;
        s8 r = (c == -1) ? (s8)-1 : (s8)__lower_map[(u8)c];
        *s++ = r;
    }
}

void fn_800823C8(s32 chan, s32 result) {
    if (result == 0) return;
    steer_rec(chan)[0x4d] = 0xff;
}

// Filter step on signed samples: updates the lo/hi envelope and writes the
// scaled result.
s8 fn_800823EC(u8* lo, u8* hi, s8 v, s8 k, s8* out) {
    s32 a = (s8)lo[0];
    s32 b = (s8)hi[0];
    if (v < a) { lo[0] = (u8)v; a = v; }
    if (v > b) { hi[0] = (u8)v; b = v; }
    s32 d = (b - a) - 2 * (s32)k;
    if (d == 0) d = 1;
    s32 q = ((v - (a + k)) * 0xff) / d;
    s8 r = clamp8s(q - 0x7f);
    *out = r;
    return r;
}

// Unsigned variant of fn_800823EC: clamps to [0, 255].
u8 fn_80082470(u8* lo, u8* hi, u8 v, u8 k, u8* out) {
    s32 a = lo[0];
    s32 b = hi[0];
    if (v < a) { lo[0] = v; a = v; }
    if (v > b) { hi[0] = v; b = v; }
    s32 d = (b - a) - 2 * (s32)k;
    if (d == 0) d = 1;
    s32 q = ((v - (a + k)) * 0xff) / d;
    if (q < 0) q = 0;
    if (q > 0xff) q = 0xff;
    *out = (u8)q;
    return (u8)q;
}

// Axis filter on the first 16-bit group. Bit 0x08 of src[2] and 0x08 of
// st[0x20] gate the reset of the state at st[4..0x19].
void fn_800824E4(u8* dst, const u8* src, u8* st) {
    if (((src[2] ^ st[0x20]) & 0x08) != 0) {
        *(s32*)(st + 0x28) = 0x40;
        st[4] = 0x50;
        st[5] = 0x50;
        st[6] = (u8)clamp8s((s32)(st[4] - st[5]) / 2);
        st[0xe] = 0xb0;
        st[0xf] = 0xb0;
        st[0x10] = (u8)clamp8s((s32)(st[0xe] - st[0xf]) / 2);
        st[0x18] = 0xa;
        st[0x19] = 0xa;
    }
    s32* cnt = (s32*)(st + 0x28);
    if (*cnt > 0) {
        *cnt -= 1;
        dst[4] = 0;
        dst[5] = 0;
        dst[6] = 0;
        return;
    }
    if (src[2] & 0x08) {
        fn_80082470(st + 4, st + 0xe, src[4], st[0x18], dst + 4);
        fn_80082470(st + 5, st + 0xf, src[5], st[0x19], dst + 5);
        dst[6] = (u8)clamp8s((s32)(dst[4] - dst[5]) / 2);
    } else {
        dst[4] = 0;
        dst[5] = 0;
        dst[6] = 0;
    }
}

// Axis filter on the second 16-bit group (bits 0x40 and 0x20 of src[1]).
void fn_80082668(u8* dst, const u8* src, u8* st) {
    if (((src[1] ^ st[0x1f]) & 0x40) != 0) {
        s32 d = (s32)src[6] - st[0x1b];
        st[0x11] = (u8)(d < 0 ? 0 : d);
        dst[7] = 0xff;
    } else if (src[1] & 0x40) {
        dst[7] = 0xff;
    } else {
        fn_80082470(st + 7, st + 0x11, src[6], st[0x1b], dst + 7);
    }

    if (((src[1] ^ st[0x1f]) & 0x20) != 0) {
        s32 d = (s32)src[7] - st[0x1c];
        st[0x12] = (u8)(d < 0 ? 0 : d);
        dst[8] = 0xff;
    } else if (src[1] & 0x20) {
        dst[8] = 0xff;
    } else {
        fn_80082470(st + 8, st + 0x12, src[7], st[0x1c], dst + 8);
    }
}

// Initialise one record: channel handle, filter defaults, first output pass.
void fn_8008288C(u8* rec, s32 chan) {
    *(s32*)(rec + 0) = chan;
    rec[4] &= ~0xC0;
    *(s32*)(rec + 8) = -1;
    rec[0xc] = 0;
    rec[0xd] = 0;
    rec[0xe] = 0;
    rec[0xf] = 0;
    rec[0x10] = 0x80;
    rec[0x11] = 0x80;
    rec[0x12] = 0x80;
    rec[0x13] = 0x80;
    rec[0x14] = 0xff;
    rec[0x1b] = 0xc0;
    rec[0x1f] = 0x50;
    rec[0x20] = 0x50;
    rec[0x25] = 0x40;
    rec[0x29] = 0xb0;
    rec[0x2a] = 0xb0;
    rec[0x2f] = 6;
    rec[0x33] = 0xc;
    rec[0x34] = 0xc;
    rec[0x1c] = 0x50;
    rec[0x1d] = 0x50;
    rec[0x1e] = (u8)clamp8s((s32)(rec[0x1c] - rec[0x1d]) / 2);
    rec[0x26] = 0xb0;
    rec[0x27] = 0xb0;
    rec[0x28] = (u8)clamp8s((s32)(rec[0x26] - rec[0x27]) / 2);
    rec[0x30] = 0xa;
    rec[0x31] = 0xa;
    fn_800823EC(rec + 0x1b, rec + 0x25, (s8)rec[0xf], (s8)rec[0x2f], (s8*)(rec + 0x47));
    fn_800824E4(rec + 0x44, rec + 0xc, rec + 0x18);
    fn_80082668(rec + 0x44, rec + 0xc, rec + 0x18);
    copy_bytes(rec + 0x44, rec + 0xc, 2);
    rec[0x46] = rec[0xe];
    copy_bytes(rec + 0x36, rec + 0xc, 4);
    copy_bytes(rec + 0x3a, rec + 0x10, 4);
    copy_bytes(rec + 0x3e, rec + 0x14, 2);
    rec[0x4d] = 0;
}

// Per-frame poll of the four records: copies the SI status when it is valid.
void fn_80082780(void) {
    for (s32 chan = 0; chan < 4; chan++) {
        u8* rec = steer_rec(chan);
        if (!(rec[4] & 0x80)) continue;
        u8* s = rec + 0xc;
        SIReadSteering(chan, s);
        s8 v = (s8)rec[0x14];
        if (v == 0) {
            fn_800823EC(rec + 0x1b, rec + 0x25, (s8)rec[0xf], (s8)rec[0x2f], (s8*)(rec + 0x47));
            fn_800824E4(rec + 0x44, s, rec + 0x18);
            fn_80082668(rec + 0x44, s, rec + 0x18);
            copy_bytes(rec + 0x44, s, 2);
            rec[0x46] = s[2];
            copy_bytes(rec + 0x36, s, 4);
            copy_bytes(rec + 0x3a, s + 4, 4);
            copy_bytes(rec + 0x3e, s + 8, 2);
            rec[0x4d] = 0;
            fn_80084318(rec + 0x50);
        } else if (v == -1) {
            rec[0x4d] = 0xff;
            rec[4] |= 0x40;
        }
    }
}

// Reset all four channels and register fn_80082780 as the poll callback.
void fn_80082A2C(void) {
    if (lbl_80297580 != 0) return;
    for (s32 chan = 0; chan < 4; chan++) {
        u8* rec = steer_rec(chan);
        fn_80083324(rec + 0x50);
        fn_8008288C(rec, chan);
        SIResetSteeringAsync(chan, fn_800823C8);
        SIReadSteering(chan, rec + 0xc);
    }
    fn_800865D4(fn_80082780);
    lbl_80297580 = 1;
}

// Claim a record for a channel; *out receives the record handle.
s32 fn_80082AC8(s32 chan, u32* out) {
    if (chan < 0 || chan >= 4) return -2;
    if (!out) return -2;
    u8* rec = steer_rec(chan);
    if (rec[4] & 0x40) fn_80082C90(rec);
    if (rec[4] & 0x80) {
        *out = *(u32*)(rec + 8);
        return -3;
    }
    if (SIResetSteeringAsync(chan, fn_800823C8) == -1) return -4;
    fn_8008288C(rec, chan);
    SIReadSteering(chan, rec + 0xc);
    s8 v = (s8)rec[0x14];
    if (v == 0) {
        fn_800823EC(rec + 0x1b, rec + 0x25, (s8)rec[0xf], (s8)rec[0x2f], (s8*)(rec + 0x47));
        fn_800824E4(rec + 0x44, rec + 0xc, rec + 0x18);
        fn_80082668(rec + 0x44, rec + 0xc, rec + 0x18);
        copy_bytes(rec + 0x44, rec + 0xc, 2);
        rec[0x46] = rec[0xe];
        copy_bytes(rec + 0x36, rec + 0xc, 4);
        copy_bytes(rec + 0x3a, rec + 0x10, 4);
        copy_bytes(rec + 0x3e, rec + 0x14, 2);
    } else if (v == -1) {
        rec[0x4d] = 0xff;
        return -4;
    }
    rec[0x4d] = 0;
    *out = (u32)rec;
    *(s32*)(rec + 0) = chan;
    *(u32*)(rec + 8) = *out;
    fn_80083614(rec + 0x50, rec, rec);
    rec[4] |= 0x80;
    return 0;
}

// Release a record: clear the active and busy flags, invalidate the handle.
s32 fn_80082C90(u8* rec) {
    if (!rec || rec == (u8*)-1) return -2;
    if (!(rec[4] & 0x80)) return -2;
    rec[4] &= ~0xC0;
    fn_80083648(rec + 0x50);
    *(s32*)(rec + 8) = -1;
    return 0;
}

// Store a sample value in the record; only valid while the busy flag is clear.
s32 fn_80082D10(u8* rec, s32 n, s32 val) {
    if (!rec || rec == (u8*)-1) return -2;
    if (val < 0 || val > 0xff) return -2;
    if (n != 3) return -2;
    if (!(rec[4] & 0x80)) return -2;
    if (!(rec[4] & 0x40)) {
        *(s32*)(rec + 0x1244) = val;
        return 0;
    }
    rec[4] &= ~0xC0;
    fn_80083648(rec + 0x50);
    *(s32*)(rec + 8) = -1;
    return -2;
}

// Copy the status of every active record into out (10 bytes each).
s32 fn_80082DE4(u8* out) {
    if (!out) return -2;
    s32 o = 0;
    for (s32 i = 0; i < 4; i++) {
        u8* rec = steer_rec(i);
        if ((rec[4] & 0x40) && rec != (u8*)-1 && (rec[4] & 0x80)) {
            rec[4] &= ~0xC0;
            fn_80083648(rec + 0x50);
            *(s32*)(rec + 8) = -1;
        }
        if (rec[4] & 0x80) {
            copy_bytes(out + o, rec + 0x44, 10);
        } else {
            out[o + 9] = 0xff;
        }
        o += 0xa;
    }
    return 0;
}

// Flag-check variant of fn_80082D10 with an extra pointer argument.
s32 fn_80082ED0(u8* rec, void* a, void* b) {
    if (!rec || rec == (u8*)-1) return -2;
    if (!(rec[4] & 0x80)) return -2;
    if (!a || !b) return -2;
    if (!(rec[4] & 0x40)) return fn_8008346C(rec + 0x50, (u32*)a, (const u8*)b);
    rec[4] &= ~0xC0;
    fn_80083648(rec + 0x50);
    *(s32*)(rec + 8) = -1;
    return -2;
}

// Lookup by channel index (high halfword of the handle) with the same flag gating.
s32 fn_80082F9C(u32 handle, void* p) {
    u32 idx = handle >> 16;
    if (idx >= 4) return -2;
    u8* rec = steer_rec((s32)idx);
    if (!(rec[4] & 0x80)) return -2;
    if (!p) return -2;
    if (!(rec[4] & 0x40)) return fn_80083528(rec + 0x50, handle, p);
    rec[4] &= ~0xC0;
    fn_80083648(rec + 0x50);
    *(s32*)(rec + 8) = -1;
    return -2;
}
}
