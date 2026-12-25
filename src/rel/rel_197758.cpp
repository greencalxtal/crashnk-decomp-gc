// REL unit .text 0x197758..0x19858C (fn_1_197758, fn_1_1978E4,
// fn_1_1979B0, fn_1_197A2C, fn_1_197AA4, fn_1_197E7C, fn_1_197F88,
// fn_1_1983C0, fn_1_198504): spline segment search over the sample
// lists at arg0+0x10 (count at +8, samples at +0x10, stride 0x30;
// sample layout: scalar at +0, scalar at +4, pos xyz at +8, normal
// xyz at +0x14, tangent xyz at +0x20).
//   fn_1_197758 coarse nearest-vertex scan, then four refinement
//     steps using the signed-normal tests fn_1_1979B0 (next sample)
//     and fn_1_197A2C (current sample); returns the segment index.
//   fn_1_1978E4 interpolates the +0 scalar along a segment from the
//     normal dot products, or -1.0f outside the segment ends.
//   fn_1_197AA4 tests the point against the frame (tangent x normal,
//     direction x binormal, normalized) at both segment ends.
//   fn_1_197E7C segment-side test combining those.
//   fn_1_197F88 searches all splines in the container at arg0+8,
//     scoring by frame alignment then closest distance, and stores
//     the best spline/segment indices through arg2/arg3.
//   fn_1_1983C0 advances the walker index at +0x3C by mode at +0x34
//     (ping-pong, random through the lbl_1_bss_4A280 vtable slot
//     +0x2C, reset), fn_1_198504 returns list40->items[index].
//
// EQUIVALENT: same arithmetic associations, calls and stores;
// register allocation/scheduling differs from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Vec {
    float x;
    float y;
    float z;
};

struct Sample {
    float f0;    // 0x00
    float u;     // 0x04
    Vec pos;     // 0x08
    Vec normal;  // 0x14
    Vec tangent; // 0x20
    float pad2C; // 0x2C
};

struct SampleList {
    u8 pad0[8];
    s32 count;         // 0x08
    u8 padC[4];
    Sample* samples;   // 0x10
};

struct Spline {
    u8 pad0[0x10];
    SampleList* list;  // 0x10
};

struct SplineSet {
    u8 pad0[8];
    s32 count;     // 0x08
    u8 padC[4];
    Spline** items;  // 0x10
};

struct IntList {
    u8 pad0[8];
    s32 count;      // 0x08
    u8 padC[4];
    void** items;   // 0x10
};

struct Walker {
    u8 pad0[0x30];
    u8 f30;      // 0x30
    u8 pad31[3];
    s32 mode;    // 0x34
    u8 flag;     // 0x38
    u8 pad39[3];
    s32 index;   // 0x3C
    IntList* list;  // 0x40
};

extern "C" {
void fn_800AD76C(void* v, void* b);
extern void* lbl_1_bss_4A280;
}

static inline float fabs_(float x) {
    union {
        float f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

static inline float dotVec(Vec* a, Vec* b) {
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

static inline void normalizeVec(Vec* v) {
    float len2 = v->z * v->z + (v->x * v->x + v->y * v->y);
    if (len2 > 0.0f) {
        double r = __frsqrte(len2);
        double r2 = 0.5 * r * -(((double)len2 * (r * r)) - 3.0);
        double r3 = 0.5 * r2 * -(((double)len2 * (r2 * r2)) - 3.0);
        len2 = (float)((double)len2 * (0.5 * r3 * -(((double)len2 * (r3 * r3)) - 3.0)));
    }
    float inv = 1.0f / len2;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static inline s32 clampIndex(s32 idx, s32 count) {
    if (idx == count - 1) {
        return 0;
    }
    return idx;
}

extern "C" u8 fn_1_1979B0(Spline* arg0, s32 arg1, Vec* arg2);
extern "C" u8 fn_1_197A2C(Spline* arg0, s32 arg1, Vec* arg2);
extern "C" u8 fn_1_197AA4(Spline* arg0, s32 arg1, Vec* arg2);
extern "C" u8 fn_1_197E7C(Spline* arg0, s32 arg1, Vec* arg2);

extern "C" s32 fn_1_197758(Spline* arg0, Vec* arg1) {
    SampleList* list = arg0->list;
    float bestDist = 3.4028235e38f;
    s32 best = 0;
    for (s32 i = 0; i < list->count - 1; i++) {
        Sample* s = &list->samples[i];
        float u = s->u;
        float dz = arg1->z - s->pos.z;
        float dy = arg1->y - s->pos.y;
        float dx = arg1->x - s->pos.x;
        float distA = dz * dz + (dx * dx + dy * dy);
        float ez = arg1->z - (s->pos.z + s->tangent.z * u);
        float ex = arg1->x - (s->pos.x + s->tangent.x * u);
        float ey = arg1->y - (s->pos.y + s->tangent.y * u);
        float distB = ez * ez + (ex * ex + ey * ey);
        float d = distA;
        if (!(d < distB)) {
            d = distB;
        }
        if (d < bestDist) {
            bestDist = d;
            best = i;
        }
    }
    for (s32 k = 0; k < 4; k++) {
        if (fn_1_1979B0(arg0, best, arg1) == 0) {
            s32 cand = best + 1;
            s32 limit = list->count - 2;
            if (cand > limit) {
                cand = limit;
            }
            best = cand;
        } else if (fn_1_197A2C(arg0, best, arg1) == 0) {
            if (best <= 0) {
                best = list->count - 2;
            } else {
                best = best - 1;
            }
        }
    }
    return best;
}

extern "C" float fn_1_1978E4(Spline* arg0, s32 arg1, Vec* arg2) {
    SampleList* list = arg0->list;
    Sample* a = &list->samples[arg1];
    Sample* b = &list->samples[arg1 + 1];
    float dotA = ((arg2->z - a->pos.z) * a->normal.z) +
                 (((arg2->x - a->pos.x) * a->normal.x) + ((arg2->y - a->pos.y) * a->normal.y));
    float dotB = -(((arg2->z - b->pos.z) * b->normal.z) +
                   (((arg2->x - b->pos.x) * b->normal.x) + ((arg2->y - b->pos.y) * b->normal.y)));
    if (dotA < 0.0f || dotB < 0.0f) {
        return -1.0f;
    }
    return ((dotA / (dotB + dotA)) * (b->f0 - a->f0)) + a->f0;
}

extern "C" u8 fn_1_1979B0(Spline* arg0, s32 arg1, Vec* arg2) {
    SampleList* list = arg0->list;
    s32 i = clampIndex(arg1, list->count);
    Sample* s = &list->samples[i + 1];
    float dot = ((arg2->x - s->pos.x) * s->normal.x + (arg2->y - s->pos.y) * s->normal.y) +
                (arg2->z - s->pos.z) * s->normal.z;
    return dot < 0.0f;
}

extern "C" u8 fn_1_197A2C(Spline* arg0, s32 arg1, Vec* arg2) {
    SampleList* list = arg0->list;
    s32 i = clampIndex(arg1, list->count);
    Sample* s = &list->samples[i];
    float dot = ((arg2->x - s->pos.x) * s->normal.x + (arg2->y - s->pos.y) * s->normal.y) +
                (arg2->z - s->pos.z) * s->normal.z;
    return dot > 0.0f;
}

extern "C" u8 fn_1_197AA4(Spline* arg0, s32 arg1, Vec* arg2) {
    SampleList* list = arg0->list;
    s32 i = clampIndex(arg1, list->count);
    Sample* a = &list->samples[i];
    Sample* b = &list->samples[i + 1];
    Vec dir;
    dir.x = b->pos.x - a->pos.x;
    dir.y = b->pos.y - a->pos.y;
    dir.z = b->pos.z - a->pos.z;
    Vec tan = a->tangent;
    fn_800AD76C(&tan, &a->normal);
    Vec binormal = tan;
    fn_800AD76C(&dir, &binormal);
    normalizeVec(&dir);
    Vec rel;
    rel.x = arg2->x - a->pos.x;
    rel.y = arg2->y - a->pos.y;
    rel.z = arg2->z - a->pos.z;
    if (dotVec(&rel, &dir) < 0.0f) {
        return 0;
    }
    Vec endA;
    endA.x = a->pos.x + a->tangent.x * a->u;
    endA.y = a->pos.y + a->tangent.y * a->u;
    endA.z = a->pos.z + a->tangent.z * a->u;
    Vec endB;
    endB.x = b->pos.x + b->tangent.x * b->u;
    endB.y = b->pos.y + b->tangent.y * b->u;
    endB.z = b->pos.z + b->tangent.z * b->u;
    Vec dir2;
    dir2.x = endB.x - endA.x;
    dir2.y = endB.y - endA.y;
    dir2.z = endB.z - endA.z;
    Vec tan2 = a->tangent;
    fn_800AD76C(&tan2, &a->normal);
    fn_800AD76C(&dir2, &tan2);
    normalizeVec(&dir2);
    Vec rel2;
    rel2.x = arg2->x - endA.x;
    rel2.y = arg2->y - endA.y;
    rel2.z = arg2->z - endA.z;
    if (dotVec(&rel2, &dir2) > 0.0f) {
        return 0;
    }
    return 1;
}

extern "C" u8 fn_1_197E7C(Spline* arg0, s32 arg1, Vec* arg2) {
    SampleList* list = arg0->list;
    s32 i = clampIndex(arg1, list->count);
    Sample* next = &list->samples[i + 1];
    float dotNext = ((arg2->z - next->pos.z) * next->normal.z) +
                    (((arg2->x - next->pos.x) * next->normal.x) + ((arg2->y - next->pos.y) * next->normal.y));
    if (dotNext < 0.0f) {
        s32 j = clampIndex(arg1, list->count);
        Sample* cur = &list->samples[j];
        float dotCur = ((arg2->z - cur->pos.z) * cur->normal.z) +
                       (((arg2->x - cur->pos.x) * cur->normal.x) + ((arg2->y - cur->pos.y) * cur->normal.y));
        if (dotCur > 0.0f && fn_1_197AA4(arg0, arg1, arg2) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" s32 fn_1_197F88(SplineSet* arg0, Vec* arg1, s32* arg2, s32* arg3) {
    if (arg0->count == 0) {
        return 0;
    }
    Spline* spline = arg0->items[0];
    s32 bestSeg = fn_1_197758(spline, arg1);
    Sample* sample = &spline->list->samples[bestSeg];
    Vec diff;
    diff.x = arg1->x - sample->pos.x;
    diff.y = arg1->y - sample->pos.y;
    diff.z = arg1->z - sample->pos.z;
    Vec tan = sample->tangent;
    fn_800AD76C(&tan, &sample->normal);
    s32 score = 0;
    float align = (diff.z * tan.z) + ((diff.x * tan.x) + (diff.y * tan.y));
    if (fabs_(align) < 2.0f) {
        score = 1;
    }
    if (fn_1_197E7C(spline, bestSeg, arg1) != 0) {
        score = score + 1;
    }
    float dxA = diff.x;
    float dyA = diff.y;
    float dzA = diff.z;
    float distA = dzA * dzA + (dxA * dxA + dyA * dyA);
    float ex = arg1->x - (sample->pos.x + sample->tangent.x * sample->u);
    float ey = arg1->y - (sample->pos.y + sample->tangent.y * sample->u);
    float ez = arg1->z - (sample->pos.z + sample->tangent.z * sample->u);
    float distB = ez * ez + (ex * ex + ey * ey);
    float bestDist = distA;
    if (!(bestDist < distB)) {
        bestDist = distB;
    }
    s32 bestSpline = 0;
    for (s32 idx = 1; idx < arg0->count; idx++) {
        Spline* sp = arg0->items[idx];
        s32 seg = fn_1_197758(sp, arg1);
        Sample* s2 = &sp->list->samples[seg];
        Vec diff2;
        diff2.x = arg1->x - s2->pos.x;
        diff2.y = arg1->y - s2->pos.y;
        diff2.z = arg1->z - s2->pos.z;
        Vec tan2 = s2->tangent;
        fn_800AD76C(&tan2, &s2->normal);
        s32 score2 = 0;
        float align2 = (diff2.z * tan2.z) + ((diff2.x * tan2.x) + (diff2.y * tan2.y));
        if (fabs_(align2) < 2.0f) {
            score2 = 1;
        }
        if (fn_1_197E7C(sp, seg, arg1) != 0) {
            score2 = score2 + 1;
        }
        if (score2 >= score) {
            float dA = diff2.z * diff2.z + (diff2.x * diff2.x + diff2.y * diff2.y);
            float fx = arg1->x - (s2->pos.x + s2->tangent.x * s2->u);
            float fy = arg1->y - (s2->pos.y + s2->tangent.y * s2->u);
            float fz = arg1->z - (s2->pos.z + s2->tangent.z * s2->u);
            float dB = fz * fz + (fx * fx + fy * fy);
            float dist2 = dA;
            if (!(dist2 < dB)) {
                dist2 = dB;
            }
            if (score2 != score || !(dist2 > bestDist)) {
                bestDist = dist2;
                bestSeg = seg;
                bestSpline = idx;
                score = score2;
            }
        }
    }
    *arg2 = bestSpline;
    *arg3 = bestSeg;
    return 1;
}

extern "C" void fn_1_1983C0(Walker* arg0) {
    s32 mode = arg0->mode;
    switch (mode) {
    case 3: {
        s32 count = arg0->list->count;
        s32 v;
        if (count == 0) {
            v = 0;
        } else {
            s32 r = ((s32 (**)(void*))(*(void**)lbl_1_bss_4A280))[0xB](&lbl_1_bss_4A280);
            v = r % count;
        }
        arg0->index = v;
        return;
    }
    case 4:
        arg0->f30 = 0;
        return;
    case 0:
        return;
    case 1:
    case 2:
        if (arg0->flag != 0) {
            s32 idx = arg0->index;
            if (idx < arg0->list->count - 1) {
                arg0->index = idx + 1;
                return;
            }
            if (mode == 2) {
                arg0->index = idx - 1;
                arg0->flag = 0;
                return;
            }
            arg0->index = 0;
            return;
        }
        {
            s32 idx = arg0->index;
            if (idx > 0) {
                arg0->index = idx - 1;
                return;
            }
            if (mode == 2) {
                arg0->index = idx + 1;
                arg0->flag = 1;
                return;
            }
            arg0->index = arg0->list->count - 1;
            return;
        }
    }
}

extern "C" s32 fn_1_198504(Walker* arg0) {
    return (s32)(u32)arg0->list->items[arg0->index];
}
