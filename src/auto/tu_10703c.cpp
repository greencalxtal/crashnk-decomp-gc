// REL unit .text 0x10703C..0x107D68 (auto/tu_10703c): game-audio trigger
// zones. A trigger (kind 1/2/3 read from a config string) owns up to 4
// listener refs at +0x3C and 4 at +0x4C, a gate value at +0x5C and
// fade factor at +0x64; fn_1_1075A4 starts/stops a sound each frame
// depending on the distance to a position. The sphere ctor
// (fn_1_10742C) keeps its centre at +0x70, the line ctor (fn_1_1079E0)
// a segment at +0x7C..+0x98 and fn_1_107C44 projects a point onto it.
//
// Names and field names are local placeholders: only offsets and call
// targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;

struct Rng;
struct RngVt {
    void* pad[8];                       // 0x00..0x1C
    float (*next20)(Rng*, float);       // 0x20
    float (*next24)(Rng*, float);       // 0x24
};
struct Rng {
    RngVt* vt;
};
struct Globals {
    unsigned char pad[0x2A4];
    Rng* rng;                           // 0x2A4
    unsigned char pad2[0x2F8 - 0x2A8];
    u8 mute;                            // 0x2F8
};
struct Ref {
    int pad0;
    unsigned int refs;                  // 0x04 (low 23 bits = count)
    int pad8, padC;
    float level;                        // 0x10
    int pad14;
    unsigned int flags;                 // 0x18
};
struct Info {
    int pad0, pad4, pad8;
    unsigned int tick;                  // 0x0C
};
struct Pair84C0 {
    int pad0;
    Info* info;                         // 0x04
};

struct Trigger {
    int id;                             // 0x00
    Ref* ref;                           // 0x04
    int field08;                        // 0x08
    const void* vtbl;                   // 0x0C
    int kind;                           // 0x10
    float f14, f18, f1C, f20;           // 0x14..0x20
    float radius;                       // 0x24
    float radiusMax;                    // 0x28
    float f2C, f30;                     // 0x2C, 0x30
    float gateBase;                     // 0x34
    float gateScale;                    // 0x38
    Ref* fadeIn[4];                     // 0x3C
    Ref* fadeOut[4];                    // 0x4C
    float gate;                         // 0x5C
    u8 active;                          // 0x60
    float fade;                         // 0x64
    float volume;                       // 0x68
    float pitch;                        // 0x6C
    float pos[3];                       // 0x70
    float segA[3];                      // 0x7C
    float segD[3];                      // 0x88
    float segInv;                       // 0x94
    float segK;                         // 0x98
};

extern "C" {
unsigned int fn_1_103858(void* g);
void fn_1_1038D8(const char* s, void* out);
void fn_1_10829C(void* self, int a, int b, int c, int d, int e, int f, int g,
                 int h, int i);
void fn_1_108590(void* self);
void fn_1_1085DC(void* self);
int fn_1_179734(int a);
float fn_1_1798B0(int a, int b, int c);
void fn_1_179B38(int a, int b, int c, char* buf, int len);
void fn_1_213C98(Ref* r, float v);
void fn_1_213D14(Ref* r, const float* p);
void fn_1_213D40(Ref* r, const float* p);
void fn_1_213D6C(Ref* r, float v);
void fn_1_213D84(Ref* r, float v);
void fn_1_214A54(Ref* r, float v);
void fn_800590E4(void*);
void fn_80006E00(void* p);
char* fn_8007C768(char* s, const char* delim);  // strtok
int strcmp(const char*, const char*);
extern Globals* lbl_1_bss_43CDC;
extern Pair84C0* lbl_1_bss_84C0;
extern char lbl_1_data_15E50[];         // "..." kind names, stride 8
extern char lbl_1_data_15E68[];         // " "
extern char lbl_1_data_15CA0[];
extern char lbl_1_data_15E6C[];
extern char lbl_1_data_15E7C[];
extern float lbl_80239B10[];
void fn_1_1072CC(Trigger* t, unsigned int tick);
void fn_1_107394(char* s, void* out);
void fn_1_1075A4(Trigger* t, const float* p, unsigned int tick);
}

extern "C" void fn_1_10703C(Trigger* t, int a, int b, int i) {
    char buf[0x100];
    fn_1_179B38(a, b, i, buf, 0x100);
    int k = i + 1;
    if (strcmp(buf, lbl_1_data_15E50) == 0) {
        t->kind = 1;
    } else if (strcmp(buf, lbl_1_data_15E50 + 8) == 0) {
        t->kind = 2;
    } else if (strcmp(buf, lbl_1_data_15E50 + 16) == 0) {
        t->kind = 3;
    } else {
        t->kind = 0;
    }
    fn_1_179B38(a, b, k + 1, buf, 0x100);
    fn_1_1038D8(buf, &t->f1C);
    fn_1_179B38(a, b, k + 2, buf, 0x100);
    fn_1_1038D8(buf, &t->f14);
    t->radius = fn_1_1798B0(a, b, i + 6);
    t->radiusMax = fn_1_1798B0(a, b, i + 7);
    t->f2C = fn_1_1798B0(a, b, i + 8);
    t->f30 = fn_1_1798B0(a, b, i + 9);
    t->gateBase = fn_1_1798B0(a, b, i + 11);
    t->gateScale = fn_1_1798B0(a, b, i + 12);
    fn_1_1072CC(t, lbl_1_bss_84C0->info->tick);
    int cur = i + 14;
    if (cur < fn_1_179734(a)) {
        fn_1_179B38(a, b, cur, buf, 0x100);
        cur++;
        fn_1_107394(buf, t->fadeIn);
    }
    if (cur < fn_1_179734(a)) {
        fn_1_179B38(a, b, cur, buf, 0x100);
        fn_1_107394(buf, t->fadeOut);
    }
    fn_1_10829C(t, a, b, i + 1, 1, t->kind == 1, i + 10, i + 4, i + 5, i + 13);
}

extern "C" void fn_1_1072CC(Trigger* t, unsigned int tick) {
    Rng* r = lbl_1_bss_43CDC->rng;
    t->gate = t->gateScale * r->vt->next24(r, 1.0f) + t->gateBase;
    switch (t->kind) {
    case 2:
        t->gate = 1000.0f * t->gate + (float)tick;
        break;
    case 3:
        t->gate = t->gate * t->gate;
        break;
    }
}

// Splits a space-separated list of names and resolves each through
// fn_1_103858 (up to 4 entries).
extern "C" void fn_1_107394(char* s, void* out) {
    Globals* g = lbl_1_bss_43CDC;
    unsigned int* dst = (unsigned int*)out;
    char* tok = fn_8007C768(s, lbl_1_data_15E68);
    int n = 0;
    int off = 0;
    while (n < 4 && tok != 0) {
        unsigned int v = fn_1_103858(g);
        if (v != 0) {
            dst[off / 4] = v;
            off += 4;
        }
        n++;
        tok = fn_8007C768(0, lbl_1_data_15E68);
    }
}

extern "C" Trigger* fn_1_10742C(Trigger* t, int id, int a, int b) {
    t->id = id;
    t->ref = 0;
    t->field08 = 0;
    t->vtbl = lbl_1_data_15CA0;
    t->active = 0;
    for (int j = 0; j < 4; j++) {
        t->fadeIn[j] = 0;
        t->fadeOut[j] = 0;
    }
    t->vtbl = lbl_1_data_15E7C;
    t->pos[0] = fn_1_1798B0(a, b, 0);
    t->pos[1] = fn_1_1798B0(a, b, 1);
    t->pos[2] = fn_1_1798B0(a, b, 2);
    fn_1_10703C(t, a, b, 3);
    return t;
}

extern "C" Trigger* fn_1_107508(Trigger* t, short del) {
    if (t != 0) {
        t->vtbl = lbl_1_data_15E7C;
        t->vtbl = lbl_1_data_15CA0;
        Ref* r = t->ref;
        if (r != 0) {
            r->refs = r->refs - 1;
            if ((r->refs & 0x7FFFFF) == 0) {
                fn_800590E4(r);
            }
        }
        if (del > 0) {
            fn_80006E00(t);
        }
    }
    return t;
}

extern "C" void fn_1_1075A4(Trigger* t, const float* p, unsigned int tick) {
    Ref* ref = t->ref;
    if (ref == 0) {
        return;
    }
    u8 start = 0;
    float dx = t->pos[0] - p[0];
    float dy = t->pos[1] - p[1];
    float dz = t->pos[2] - p[2];
    float d2 = dz * dz + (dx * dx + dy * dy);
    switch (t->kind) {
    case 1:
        if (t->active == 0) {
            start = 1;
        }
        break;
    case 2: {
        u8 a = t->active;
        if (a == 0 && (float)tick >= t->gate) {
            start = 1;
        } else if (a != 0 && !(ref->flags & 8)) {
            t->active = 0;
        }
        break;
    }
    case 3: {
        u8 a = t->active;
        if (a == 0 && d2 <= t->gate) {
            start = 1;
        } else if (a != 0 && d2 > t->gate) {
            t->active = 0;
        }
        break;
    }
    }
    if (lbl_1_bss_43CDC->mute != 0) {
        start = 0;
    }
    if (start != 0 || t->active != 0) {
        float hi = 1.0f;
        if (t->fadeIn[0] != 0) {
            hi = 0.0f;
            for (int j = 0; j < 4; j++) {
                Ref* r = t->fadeIn[j];
                if (r == 0) {
                    break;
                }
                float v = 1.0f - r->level;
                if (v > hi) {
                    hi = v;
                }
            }
        }
        float lo = 1.0f;
        for (int j = 0; j < 4; j++) {
            Ref* r = t->fadeOut[j];
            if (r == 0) {
                break;
            }
            if (r->level < lo) {
                lo = r->level;
            }
        }
        t->fade = (hi < lo) ? hi : lo;
    }
    if (start != 0 && d2 <= t->radiusMax * t->radiusMax && t->fade > 0.01f) {
        Rng* r = lbl_1_bss_43CDC->rng;
        t->volume = t->f18 * r->vt->next20(r, 1.0f) + t->f14;
        t->pitch = t->f20 * r->vt->next20(r, 1.0f) + t->f1C;
        fn_1_1072CC(t, lbl_1_bss_84C0->info->tick);
        fn_1_214A54(t->ref, t->volume * t->fade);
        fn_1_213C98(t->ref, t->pitch);
        fn_1_213D14(t->ref, t->pos);
        fn_1_213D40(t->ref, lbl_80239B10);
        fn_1_213D6C(t->ref, t->radius);
        fn_1_213D84(t->ref, t->radiusMax);
        fn_1_108590(t);
        t->active = 1;
        return;
    }
    if ((t->ref->flags & 2) && t->active != 0) {
        if (d2 > t->radiusMax * t->radiusMax || t->fade < 0.01f) {
            fn_1_1085DC(t);
            t->active = 0;
            return;
        }
        fn_1_214A54(t->ref, t->volume * t->fade);
        fn_1_213D14(t->ref, t->pos);
    }
}

extern "C" Trigger* fn_1_1079E0(Trigger* t, int id, int a, int b) {
    t->id = id;
    t->ref = 0;
    t->field08 = 0;
    t->vtbl = lbl_1_data_15CA0;
    t->active = 0;
    for (int j = 0; j < 4; j++) {
        t->fadeIn[j] = 0;
        t->fadeOut[j] = 0;
    }
    t->vtbl = lbl_1_data_15E7C;
    t->vtbl = lbl_1_data_15E6C;
    t->segA[0] = fn_1_1798B0(a, b, 0);
    t->segA[1] = fn_1_1798B0(a, b, 1);
    t->segA[2] = fn_1_1798B0(a, b, 2);
    t->segD[0] = fn_1_1798B0(a, b, 3);
    t->segD[1] = fn_1_1798B0(a, b, 4);
    t->segD[2] = fn_1_1798B0(a, b, 5);
    t->segD[0] -= t->segA[0];
    t->segD[1] -= t->segA[1];
    t->segD[2] -= t->segA[2];
    float len2 = t->segD[0] * t->segD[0] + t->segD[1] * t->segD[1]
               + t->segD[2] * t->segD[2];
    t->segInv = 1.0f / len2;
    t->segK = t->segInv * -(t->segD[0] * t->segA[0] + t->segD[1] * t->segA[1]
                            + t->segD[2] * t->segA[2]);
    fn_1_10703C(t, a, b, 6);
    return t;
}

extern "C" Trigger* fn_1_107B98(Trigger* t, short del) {
    if (t != 0) {
        t->vtbl = lbl_1_data_15E6C;
        t->vtbl = lbl_1_data_15E7C;
        t->vtbl = lbl_1_data_15CA0;
        Ref* r = t->ref;
        if (r != 0) {
            r->refs = r->refs - 1;
            if ((r->refs & 0x7FFFFF) == 0) {
                fn_800590E4(r);
            }
        }
        if (del > 0) {
            fn_80006E00(t);
        }
    }
    return t;
}

static inline float clamp01(float v) {
    float m = (v < 1.0f) ? v : 1.0f;
    return (m > 0.0f) ? m : 0.0f;
}

extern "C" void fn_1_107C44(Trigger* t, const float* p) {
    float s = t->segInv * (t->segD[2] * p[2] + (t->segD[0] * p[0] + t->segD[1] * p[1])) + t->segK;
    float c = clamp01(s);
    t->pos[0] = c * t->segD[0] + t->segA[0];
    t->pos[1] = c * t->segD[1] + t->segA[1];
    t->pos[2] = c * t->segD[2] + t->segA[2];
    // retail passes whatever r5 holds here (tick argument never loaded);
    // only used by kind 2 triggers, which the line variant never is.
    fn_1_1075A4(t, p, 0);
}
