// DOL unit .text 0x8008306C..0x800846B4: force-feedback effects for the steering
// wheel. A wheel object lives at +0x50 of each 0x1248-byte steering record
// (lbl_80234500, ig_80082340.cpp): motion filter state, 64 effect slots and the
// effect pool. Retail names unknown; the fn_ symbols are kept.

#include "dolphin/types.h"

#define OS_BUS_CLOCK (*(volatile u32*)0x800000F8)

namespace {

struct Wheel;

struct Effect {
    u8 type;       // 0x00: 0 constant, 1 ramp, 2..6 periodic, 7/8 condition
    u32 duration;  // 0x04: ms, -1 = endless
    u32 delay;     // 0x08
    union {
        struct {
            s16 magnitude;  // 0x0C
            u16 direction;  // 0x0E
            u32 envelope[3];
        } constant;
        struct {
            s16 start, end;  // 0x0C
            u16 direction;   // 0x10
        } ramp;
        struct {
            u8 magnitude;    // 0x0C
            u16 direction;   // 0x0E
            u16 period;      // 0x10
            u16 phase;       // 0x12
            s16 offset;      // 0x14
            u32 envelope[3]; // 0x18
        } periodic;
        struct {
            u8 center, deadband;  // 0x0C
            u8 satNeg, satPos;    // 0x0E
            s16 coefNeg, coefPos; // 0x10
        } condition;
        u8 raw[0x18];
    } p;
    Wheel* wheel;   // 0x24
    u32 flags;      // 0x28: 1 playing, 2 stop at end, 4 goes through the response curve; 0x10..0x80 kind
    u32 elapsed;    // 0x2C
    u32 delayLeft;  // 0x30
    s32 force;      // 0x34
    s32 lo;         // 0x38: condition lower edge, periodic/ramp phase
    s32 hi;         // 0x3C
};

struct Envelope {
    u32 attackLength, fadeLength;
    u8 attackLevel, fadeLevel;
};

struct Wheel {
    Wheel* self;     // 0x00: state reads the slots and the device through it
    u32 time;        // 0x04: ms
    s32 pos;         // 0x08
    s32 pos12;       // 0x0C
    s32 coeff[10];   // 0x10
    s32 hist[10];    // 0x38
    s32 histIdx;     // 0x60
    s32 velocity;    // 0x64
    s32 dPos[16];    // 0x68
    s32 dTime[16];   // 0xA8
    s32 ringIdx;     // 0xE8
    s32 lastForce;   // 0xEC
    u8* rec;         // 0xF0
    Effect* slot[64];  // 0xF4
    Effect pool[64];   // 0x1F4
    s32 gain;          // 0x11F4
};

}  // namespace

extern "C" {
extern u8 lbl_80234500[];
extern u8 lbl_80238E20[0x81];  // |force| response curve
extern s16 lbl_80238EA4[64];   // quarter sine
extern s16 lbl_80238F24[64];   // quarter ramp
extern s32 lbl_80238FA4[10];
extern f32 lbl_801FE6D0[10];
extern s32 lbl_80297584;
extern u32 lbl_80297588;  // next slot to try
extern u32 lbl_8029758C;  // handle generation (never written here)
extern s32 lbl_80297590;

u32 OSGetTick(void);
double pow(double, double);
double sin(double);
void SIControlSteering(s32 chan, u32 flags, s32 value);

s32 fn_80083528(void* w, u32 handle, void* params);
s32 fn_8008356C(void* w, u32 handle);
s32 fn_80083594(void* w, u32 handle);
s32 fn_800835D4(void* w, u32 handle);
s32 fn_80083648(void* w);
u32 fn_8008367C(void* w);
void fn_800832A0(void* p, u32 n);
void fn_800836EC(void* e);
void fn_80083394(void);
s32 fn_800837F4(void* e, const void* params);
s32 fn_80083B20(void* e);
s32 fn_80083B68(void* e);
s32 fn_80083B7C(void* e, u32 dt);
s32 fn_80083F5C(void* e, const void* env, s32 level);
void fn_80084020(s32 force, u32 dir, s32* out);
s32 fn_800840D4(void* e, const void* cond);
s32 fn_80084174(void* e, const void* cond);
void fn_800841D4(void* state, void* wheel);
}

static inline s32 clampi(s32 v, s32 lo, s32 hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// (a * b) / d, rounded with the sign of a.
static inline s32 mulDiv(s32 a, s32 b, s32 d) {
    s32 half = d / 2;
    if (a < 0) half = -half;
    return (a * b + half) / d;
}

// One full period (0..255) from a quarter table of 64 entries.
static inline s32 quadrant(const s16* t, u32 i) {
    if (i < 0x40) return t[i];
    if (i < 0x80) return t[0x7f - i];
    if (i < 0xc0) return -t[i - 0x80];
    return -t[0xff - i];
}

static inline void release(u8* rec) {
    if (rec && rec != (u8*)-1 && (rec[4] & 0x80)) {
        rec[4] &= ~0xC0;
        fn_80083648(rec + 0x50);
        *(s32*)(rec + 8) = -1;
    }
}

#define EFFECT_OP(NAME, OP)                             \
    s32 NAME(u32 handle) {                              \
        u32 idx = handle >> 16;                         \
        if (idx >= 4) return -2;                        \
        u8* rec = lbl_80234500 + (s32)idx * 0x1248;     \
        if (!(rec[4] & 0x80)) return -2;                \
        if (!(rec[4] & 0x40)) return OP(rec + 0x50, handle); \
        release(rec);                                   \
        return -2;                                      \
    }

extern "C" {

EFFECT_OP(fn_8008306C, fn_80083594)
EFFECT_OP(fn_80083128, fn_800835D4)
EFFECT_OP(fn_800831E4, fn_8008356C)

void fn_800832A0(void* p, u32 n) {
    u8* d = (u8*)p;
    if (n >= 32) {
        u32* w = (u32*)p;
        for (u32 i = n >> 2; i != 0; i--) *w++ = 0;
        d = (u8*)w;
        n &= 3;
    }
    while (n-- != 0) *d++ = 0;
}

void fn_80083324(void* p) {
    Wheel* w = (Wheel*)p;
    fn_800841D4(w, w);
    w->gain = 0xff;
    for (s32 i = 0; i < 64; i++) w->slot[i] = 0;
    if (lbl_80297584 == 0) {
        fn_80083394();
        lbl_80297584 = 1;
    }
}

void fn_80083394(void) {
    for (s32 i = 0; i <= 0x80; i++) {
        f32 v;
        if (i < 0) {
            f32 p = (f32)pow((f32)-i * 0.0078125f, 0.6666667f);
            v = -(128.0f * p + 0.5f);
        } else {
            f32 p = (f32)pow((f32)i * 0.0078125f, 0.6666667f);
            v = 128.0f * p + 0.5f;
        }
        lbl_80238E20[i] = (u8)(s32)v;
    }
}

s32 fn_8008346C(void* wheel, u32* out, const u8* params) {
    Wheel* w = (Wheel*)wheel;
    s32 err = 0;
    *out = fn_8008367C(w);
    u32 handle = *out;
    if (handle == (u32)-1) return -5;
    u32 idx = handle & 63;
    Effect* e = &w->pool[idx];
    if (params[0] < 9) {
        fn_800836EC(e);
        e->wheel = w;
        fn_800837F4(e, params);
    } else {
        err = -2;
        *out = (u32)-1;
    }
    w->slot[idx] = e;  // retail also fills the slot on a bad type
    return err;
}

s32 fn_80083528(void* w, u32 handle, void* params) {
    Effect* e = ((Wheel*)w)->slot[handle & 63];
    if (e) return fn_800837F4(e, params);
    return -2;
}

s32 fn_8008356C(void* w, u32 handle) {
    Effect** s = &((Wheel*)w)->slot[handle & 63];
    if (!*s) return -2;
    *s = 0;
    return 0;
}

s32 fn_80083594(void* w, u32 handle) {
    Effect* e = ((Wheel*)w)->slot[handle & 63];
    if (e) return fn_80083B20(e);
    return -2;
}

s32 fn_800835D4(void* w, u32 handle) {
    Effect* e = ((Wheel*)w)->slot[handle & 63];
    if (e) return fn_80083B68(e);
    return -2;
}

s32 fn_80083614(void* wheel, void* rec, void* unused) {
    Wheel* w = (Wheel*)wheel;
    w->gain = 0xff;
    for (s32 i = 0; i < 64; i++) w->slot[i] = 0;
    w->rec = (u8*)rec;
    return 0;
}

s32 fn_80083648(void* wheel) {
    Wheel* w = (Wheel*)wheel;
    for (s32 i = 0; i < 64; i++) {
        if (w->slot[i]) w->slot[i] = 0;
    }
    return 0;
}

// Returns a handle (channel << 16 | generation << 8 | slot) for a free slot.
u32 fn_8008367C(void* wheel) {
    Wheel* w = (Wheel*)wheel;
    for (s32 i = 0; i < 64; i++) {
        u32 idx = (i + lbl_80297588) & 63;
        if (w->slot[idx] == 0) {
            u32 gen = lbl_8029758C;
            lbl_80297588 = (idx + 1) & 63;
            u32 chan = *(u32*)w->rec;
            return (chan << 16) | ((gen & 0xff) << 8) | idx;
        }
    }
    return (u32)-1;
}

void fn_800836EC(void* e) {
    fn_800832A0(e, 0x40);
    if (lbl_80297590 != 0) return;
    for (s32 i = 0; i < 64; i++) {
        f32 s = (f32)sin(3.1415927f * (f32)i * 0.0078125f);
        lbl_80238F24[i] = (s16)((i * 0x400) / 0x3f);
        lbl_80238EA4[i] = (s16)(s32)(1024.0f * s);
    }
    lbl_80297590 = 1;
}

// Degrees to a 256-step angle.
static inline u16 angle(u16 deg) { return (u16)(((deg % 360) << 8) / 360); }

s32 fn_800837F4(void* effect, const void* params) {
    Effect* e = (Effect*)effect;
    const Effect* in = (const Effect*)params;
    e->type = in->type;
    e->duration = in->duration;
    e->delay = in->delay;
    switch (in->type) {
    case 0:
        e->flags |= 0x14;
        e->p.constant.magnitude = clampi(in->p.constant.magnitude, -255, 255);
        e->p.constant.direction = angle(in->p.constant.direction);
        e->p.constant.envelope[0] = in->p.constant.envelope[0];
        e->p.constant.envelope[1] = in->p.constant.envelope[1];
        // attack and fade levels are two bytes; the other two are not copied
        e->p.raw[0xc] = in->p.raw[0xc];
        e->p.raw[0xd] = in->p.raw[0xd];
        break;
    case 1:
        e->flags |= 0x24;
        e->p.ramp.start = clampi(in->p.ramp.start, -255, 255);
        e->p.ramp.end = clampi(in->p.ramp.end, -255, 255);
        e->p.ramp.direction = angle(in->p.ramp.direction);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        e->flags |= 0x44;
        e->p.periodic.magnitude = in->p.periodic.magnitude;
        e->p.periodic.direction = angle(in->p.periodic.direction);
        e->p.periodic.period = in->p.periodic.period < 2 ? 2 : in->p.periodic.period;
        e->p.periodic.phase = angle(in->p.periodic.phase);
        e->p.periodic.offset = clampi(in->p.periodic.offset, -255, 255);
        e->p.periodic.envelope[0] = in->p.periodic.envelope[0];
        e->p.periodic.envelope[1] = in->p.periodic.envelope[1];
        e->p.raw[0x14] = in->p.raw[0x14];
        e->p.raw[0x15] = in->p.raw[0x15];
        if (e->p.periodic.period < 4) e->p.periodic.phase = 0x40;
        break;
    case 7:
    case 8:
        e->flags |= 0x80;
        e->p.condition.center = in->p.condition.center;
        e->p.condition.deadband = in->p.condition.deadband;
        e->p.condition.coefPos = clampi(in->p.condition.coefPos, -255, 255);
        e->p.condition.coefNeg = clampi(in->p.condition.coefNeg, -255, 255);
        e->p.condition.satNeg = in->p.condition.satNeg >> 1;
        e->p.condition.satPos = in->p.condition.satPos >> 1;
        e->lo = ((s8)e->p.condition.center - (e->p.condition.deadband >> 1)) << 12;
        e->hi = ((s8)e->p.condition.center + (e->p.condition.deadband >> 1)) << 12;
        break;
    default:
        return -2;
    }
    return 0;
}

s32 fn_80083B20(void* effect) {
    Effect* e = (Effect*)effect;
    e->flags |= 1;
    e->flags &= ~2;
    e->elapsed = 0;
    e->delayLeft = e->delay;
    if (e->flags & 0x40) e->lo = (u32)e->p.periodic.phase << 16;
    return 0;
}

s32 fn_80083B68(void* effect) {
    ((Effect*)effect)->flags &= ~1;
    return 0;
}

// Advance one effect by dt ms and compute its force.
s32 fn_80083B7C(void* effect, u32 dt) {
    Effect* e = (Effect*)effect;
    if (e->flags & 1) {
        if (e->delayLeft != 0) {
            e->delayLeft -= dt;
            if ((s32)e->delayLeft < 0) e->delayLeft = 0;
        } else {
            e->elapsed += dt;
            if (e->duration != (u32)-1 && e->duration < e->elapsed && (e->flags & 2)) e->flags &= ~1;
        }
    }
    e->flags |= 2;
    u32 flags = e->flags;
    if (!((flags & 1) && e->delayLeft == 0)) {
        e->force = 0;
        return 1;
    }
    if (flags & 0x10) {
        s32 level = fn_80083F5C(e, e->p.constant.envelope, e->p.constant.magnitude);
        fn_80084020(level, e->p.constant.direction, &e->force);
    } else if (flags & 0x20) {
        s32 start = e->p.ramp.start;
        s32 v = mulDiv(e->p.ramp.end - start, (s32)e->elapsed, (s32)e->duration);
        fn_80084020(start + v, e->p.ramp.direction, &e->force);
    } else if (flags & 0x40) {
        e->lo += (dt << 24) / e->p.periodic.period;
        if ((u32)e->lo >= 0x1000000) e->lo &= 0x00FFFFFF;
        s32 amp = (s16)fn_80083F5C(e, e->p.periodic.envelope, e->p.periodic.magnitude);
        u32 phase = (u32)e->lo;
        s32 wave;
        switch (e->type) {
        case 2: wave = quadrant(lbl_80238EA4, (phase >> 16) & 0xff); break;
        case 3: wave = (phase >> 16) < 0x80 ? 0x400 : -0x400; break;
        case 4: wave = quadrant(lbl_80238F24, (phase >> 16) & 0xff); break;
        case 5: wave = lbl_80238F24[(phase >> 18) & 0x3f]; break;
        case 6: wave = lbl_80238F24[(0xff - ((phase >> 16) & 0xff)) >> 2]; break;
        default: wave = 0; break;
        }
        s32 v = (wave * amp + (wave < 0 ? -0x200 : 0x200)) / 1024 + e->p.periodic.offset;
        fn_80084020(v, e->p.periodic.direction, &e->force);
    } else if (flags & 0x80) {
        if (e->type == 8) {
            e->force = fn_80084174(e, &e->p.condition);
            if (e->force == 0) e->force = 1;
        } else if (e->type == 7) {
            e->force = fn_800840D4(e, &e->p.condition);
        } else {
            e->force = 0;
        }
    } else {
        return 0;
    }
    return 1;
}

// Apply the attack/fade envelope to a level.
s32 fn_80083F5C(void* effect, const void* env, s32 level) {
    const Effect* e = (const Effect*)effect;
    const Envelope* v = (const Envelope*)env;
    u32 t = e->elapsed;
    s32 a = level < 0 ? -level : level;
    s32 mag = a;
    if (t < v->attackLength) {
        mag = v->attackLevel + mulDiv((s32)t, a - v->attackLevel, (s32)v->attackLength);
    } else if (e->duration != (u32)-1) {
        u32 start = e->duration - v->fadeLength;
        if (t > start) {
            if (t < e->duration) {
                mag = a + mulDiv((s32)(t - start), v->fadeLevel - a, (s32)v->fadeLength);
            } else {
                mag = v->fadeLevel;
            }
        }
    }
    return level < 0 ? -mag : mag;
}

// Project a force on the wheel axis: -(force * sin(dir)) scaled to +-127.
void fn_80084020(s32 force, u32 dir, s32* out) {
    s32 v = force * quadrant(lbl_80238EA4, dir & 0xff);
    *out = -((v * 0x7f + (v < 0 ? -0x1fe00 : 0x1fe00)) / 0x3fc00);
}

// Spring: push back outside the deadband.
s32 fn_800840D4(void* effect, const void* cond) {
    const Effect* e = (const Effect*)effect;
    const u8* c = (const u8*)cond;
    s32 pos = e->wheel->pos12;
    s32 coef, sat, d;
    if (pos < e->lo) {
        d = pos - e->lo;
        coef = *(const s16*)(c + 4);
        sat = c[2];
    } else if (pos > e->hi) {
        d = pos - e->hi;
        coef = *(const s16*)(c + 6);
        sat = c[3];
    } else {
        return 0;
    }
    return -clampi((d * coef) / 0x20000, -sat, sat);
}

// Damper: force proportional to the wheel velocity.
s32 fn_80084174(void* effect, const void* cond) {
    const Effect* e = (const Effect*)effect;
    const u8* c = (const u8*)cond;
    s32 vel = e->wheel->velocity;
    s32 coef, sat;
    if (vel < 0) {
        coef = -*(const s16*)(c + 4);
        sat = c[2];
    } else {
        coef = -*(const s16*)(c + 6);
        sat = c[3];
    }
    return clampi((vel * coef * 20) / 0xff000, -sat, sat);
}

// Reset the motion filter and load its coefficients.
void fn_800841D4(void* state, void* wheel) {
    Wheel* s = (Wheel*)state;
    s32 i;
    s->time = 0;
    s->histIdx = 0;
    s->ringIdx = 0;
    for (i = 0; i < 16; i++) {
        s->dPos[i] = 0;
        s->dTime[i] = 0;
    }
    s->self = (Wheel*)wheel;
    s->lastForce = 0;
    s->pos12 = 0;
    s->pos = 0;
    s->velocity = 0;
    s->time = OSGetTick() / ((OS_BUS_CLOCK >> 2) / 1000);
    // retail first copies a stack array of which only [0] is set (0x1000) into
    // coeff; every entry is overwritten below.
    for (i = 0; i < 10; i++) s->hist[i] = 0;
    s->histIdx = 0;
    for (i = 0; i < 10; i++) lbl_80238FA4[i] = (s32)(4096.0f * lbl_801FE6D0[i]);
    for (i = 0; i < 10; i++) {
        s->coeff[i] = lbl_80238FA4[i];
        s->hist[i] = 0;
    }
    s->histIdx = 0;
}

// Per-frame update: filter the wheel velocity, mix the effects, send the force.
s32 fn_80084318(void* state) {
    Wheel* s = (Wheel*)state;
    s32 sumCurve = 0;
    s32 sumRaw = 0;
    u32 now = OSGetTick() / ((OS_BUS_CLOCK >> 2) / 1000);
    u32 dt = now - s->time;
    s->time = now;
    s32 old = s->pos;
    s->pos = (s8)s->self->rec[0x47];
    s->pos12 = s->pos << 12;
    s->ringIdx -= 1;
    if (s->ringIdx < 0) s->ringIdx = 15;
    s->dPos[s->ringIdx] = s->pos - old;
    s->dTime[s->ringIdx] = dt;

    // velocity: distance over the last 16 ms of samples
    s32 j = s->ringIdx;
    u32 sumT = 0;
    s32 sumD = 0;
    for (s32 n = 0; n < 16 && sumT < 16; n++) {
        sumD += s->dPos[j];
        sumT += s->dTime[j];
        if (++j == 16) j = 0;
    }
    if (sumT > 16) {
        if (--j < 0) j = 15;
        sumD -= mulDiv((s32)(sumT - 16), s->dPos[j], s->dTime[j]);
    }

    s->hist[s->histIdx++] = sumD;
    if (s->histIdx > 9) s->histIdx = 0;
    s32 acc = 0;
    for (s32 k = 9; k >= 0; k--) {
        acc += s->hist[s->histIdx++] * s->coeff[k];
        if (s->histIdx > 9) s->histIdx = 0;
    }
    s->velocity = acc;

    for (u32 i = 0; i < 64; i++) {
        Effect* e = s->self->slot[i];
        if (!e || !(e->flags & 1)) continue;
        fn_80083B7C(e, dt);
        u32 flags = e->flags;
        if ((flags & 1) && e->delayLeft == 0) {
            s32 f = clampi(e->force, -127, 127);
            if (flags & 4) sumCurve += f;
            else sumRaw += f;
        }
    }

    s32 gain = s->self->gain;
    s32 g = clampi(sumCurve, -128, 128);
    g = g < 0 ? -(s32)lbl_80238E20[-g] : (s32)lbl_80238E20[g];
    if (gain < 0xff) {
        g = (g * gain + (g < 0 ? -127 : 127)) / 255;
        sumRaw = (sumRaw * gain + (sumRaw < 0 ? -127 : 127)) / 255;
    }
    s32 total = clampi(g + sumRaw, -128, 128);
    if (s->lastForce != total) {
        s->lastForce = total;
        if (total == 0) {
            SIControlSteering(*(s32*)s->self->rec, 0x400, 0);
        } else {
            SIControlSteering(*(s32*)s->self->rec, 0x600, total);
        }
    }
    return total;
}
}
