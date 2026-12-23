// REL unit .text 0x196FB0..0x197758 (fn_1_196FB0, fn_1_197064,
// fn_1_197278): spline sample queries over the sample list at
// arg0+0x10 (count at +8, samples at +0x10, stride 0x18; sample layout
// pos xyz at +0/+4/+8, tangent xyz at +0xC/+0x10/+0x14).
//   fn_1_196FB0 finds the nearest sample vertex to point arg1, then
//     refines through fn_1_197064(arg0, best, arg1) and returns its
//     segment index.
//   fn_1_197064 searches segments [max(idx-1,0) .. min(idx+1,count-2)]
//     for the closest point (projection clamped to the segment) and
//     returns the best segment index (-1 if none).
//   fn_1_197278 computes the frame vector at sample arg1 for point
//     arg2 into arg3 by mode at arg0+8: 0 = interpolated tangent,
//     1 = clamped point minus point, 2 = same negated by the -1.0
//     constant, other = (0,0,1); cases 0-2 normalize through the
//     frsqrte Newton sequence.
//
// EQUIVALENT: same arithmetic associations and calls; register
// allocation/scheduling differs from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Sample {
    float px;  // 0x00
    float py;  // 0x04
    float pz;  // 0x08
    float tx;  // 0x0C
    float ty;  // 0x10
    float tz;  // 0x14
};

struct SampleList {
    u8 pad0[8];
    s32 count;     // 0x08
    u8 padC[4];
    Sample* samples;  // 0x10
};

struct Owner {
    u8 pad0[8];
    s32 mode;        // 0x08
    u8 padC[4];
    SampleList* list;  // 0x10
};

struct Vec {
    float x;
    float y;
    float z;
};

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

extern float lbl_1_data_22F50;

extern "C" s32 fn_1_197064(Owner* arg0, s32 arg1, Vec* arg2);

extern "C" s32 fn_1_196FB0(Owner* arg0, Vec* arg1) {
    float bestDist = 3.4028235e38f;
    s32 bestIndex = -1;
    SampleList* list = arg0->list;
    for (s32 i = 0; i < list->count; i++) {
        Sample* s = &list->samples[i];
        float dy = s->py - arg1->y;
        float dx = s->px - arg1->x;
        float dz = s->pz - arg1->z;
        float dist2 = dz * dz + (dx * dx + dy * dy);
        if (dist2 < bestDist) {
            bestDist = dist2;
            bestIndex = i;
        }
    }
    return fn_1_197064(arg0, bestIndex, arg1);
}

extern "C" s32 fn_1_197064(Owner* arg0, s32 arg1, Vec* arg2) {
    s32 hi = arg1 + 1;
    s32 count = arg0->list->count;
    if (hi >= count - 2) {
        hi = count - 2;
    }
    s32 lo = arg1 - 1;
    if (lo < 0) {
        lo = 0;
    }
    float bestDist = 3.4028235e38f;
    s32 bestIndex = -1;
    Sample* samples = arg0->list->samples;
    for (s32 i = lo; i <= hi; i++) {
        Sample* a = &samples[i];
        Sample* b = &samples[i + 1];
        float dy = b->py - a->py;
        float pz = arg2->z - a->pz;
        float px = arg2->x - a->px;
        float dx = b->px - a->px;
        float py = arg2->y - a->py;
        float dz = b->pz - a->pz;
        float t = (dz * pz + (dx * px + dy * py)) / (dz * dz + (dx * dx + dy * dy));
        float dist2;
        if (t <= 0.0f) {
            float ey = a->py - arg2->y;
            float ex = a->px - arg2->x;
            float ez = a->pz - arg2->z;
            dist2 = ez * ez + (ex * ex + ey * ey);
        } else if (t >= 1.0f) {
            float ey = b->py - arg2->y;
            float ex = b->px - arg2->x;
            float ez = b->pz - arg2->z;
            dist2 = ez * ez + (ex * ex + ey * ey);
        } else {
            float ex = (a->px + dx * t) - arg2->x;
            float ey = (a->py + dy * t) - arg2->y;
            float ez = (a->pz + dz * t) - arg2->z;
            dist2 = ez * ez + (ex * ex + ey * ey);
        }
        if (dist2 < bestDist) {
            bestDist = dist2;
            bestIndex = i;
        }
    }
    return bestIndex;
}

extern "C" void fn_1_197278(Owner* arg0, s32 arg1, Vec* arg2, Vec* arg3) {
    SampleList* list = arg0->list;
    Sample* samples = list->samples;
    Sample* a;
    Sample* b;
    if (arg1 == list->count) {
        b = &samples[arg1];
        a = &samples[arg1 - 1];
    } else {
        a = &samples[arg1];
        b = &samples[arg1 + 1];
    }
    float t = ((b->pz - a->pz) * (arg2->z - a->pz) + ((b->px - a->px) * (arg2->x - a->px) + (b->py - a->py) * (arg2->y - a->py))) /
              ((b->pz - a->pz) * (b->pz - a->pz) + ((b->px - a->px) * (b->px - a->px) + (b->py - a->py) * (b->py - a->py)));
    float cx = a->px;
    float cy = a->py;
    float cz = a->pz;
    if (t <= 0.0f) {
    } else if (t >= 1.0f) {
        cx = b->px;
        cy = b->py;
        cz = b->pz;
    } else {
        cx += (b->px - a->px) * t;
        cy += (b->py - a->py) * t;
        cz += (b->pz - a->pz) * t;
    }
    switch (arg0->mode) {
    case 0: {
        float dx = b->tx - a->tx;
        float dy = b->ty - a->ty;
        float dz = b->tz - a->tz;
        arg3->x = dx * t + a->tx;
        arg3->y = dy * t + a->ty;
        arg3->z = dz * t + a->tz;
        normalizeVec(arg3);
        return;
    }
    case 1:
        arg3->x = cx - arg2->x;
        arg3->y = cy - arg2->y;
        arg3->z = cz - arg2->z;
        normalizeVec(arg3);
        return;
    case 2:
        arg3->x = cx - arg2->x;
        arg3->y = cy - arg2->y;
        arg3->z = cz - arg2->z;
        normalizeVec(arg3);
        arg3->x = arg3->x * lbl_1_data_22F50;
        arg3->y = arg3->y * lbl_1_data_22F50;
        arg3->z = arg3->z * lbl_1_data_22F50;
        return;
    default:
        arg3->x = 0.0f;
        arg3->y = 0.0f;
        arg3->z = 1.0f;
        return;
    }
}
