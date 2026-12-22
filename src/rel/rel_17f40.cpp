// REL unit .text 0x17F40..0x18248 (tu_017f40): camera zone blend. Entering one
// of the "in" volumes blends the point towards an offset, an "out" volume
// blends it back.
//
// EQUIVALENT, not matching.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Collision;

struct CameraDef {
    u8 pad000[0x1E8];
    f32 inTime;      /* 0x1E8 */
    f32 outTime;     /* 0x1EC */
    Vec3 offset;     /* 0x1F0 */
    f32 endInTime;   /* 0x1FC */
    f32 endOutTime;  /* 0x200 */
    Vec3 endOffset;  /* 0x204 */
};

struct Camera {
    u8 pad000[0xC];
    CameraDef* def; /* 0x00C */
    u8 pad010[0x158];
    u8 inZone;  /* 0x168 */
    u8 endZone; /* 0x169 */
    u8 pad16A[2];
    f32 timer;          /* 0x16C */
    s32 inCount;        /* 0x170 */
    s32 outCount;       /* 0x174 */
    s32 endCount;       /* 0x178 */
    Collision* in[40];  /* 0x17C */
    Collision* out[40]; /* 0x21C */
};

struct Clock {
    u8 pad00[8];
    u32 frameMs; /* 0x08 */
};

struct Game {
    u8 pad00[4];
    Clock* clock; /* 0x04 */
};

extern "C" {
extern Game* lbl_1_bss_84C0;
u8 fn_1_13AD88(Collision* collision, const Vec3* point);
void fn_1_17F40(Camera* self, const Vec3* probe, const Vec3* pos, Vec3* out);
}

void fn_1_17F40(Camera* self, const Vec3* probe, const Vec3* pos, Vec3* out) {
    u8 wasIn = self->inZone;
    if (self->inCount == 0 || self->outCount == 0) {
        *out = *pos;
        return;
    }

    u8 missed = 1;
    for (s32 i = 0; i < self->inCount; i++) {
        if (fn_1_13AD88(self->in[i], probe)) {
            self->inZone = 1;
            missed = 0;
            self->endZone = i >= self->inCount - self->endCount;
            break;
        }
    }
    if (missed) {
        for (s32 i = 0; i < self->outCount; i++) {
            if (fn_1_13AD88(self->out[i], probe)) {
                self->inZone = 0;
            }
        }
    }

    if (self->inZone != wasIn) {
        self->timer = 0.0f;
    } else {
        self->timer += 0.001f * (f32)lbl_1_bss_84C0->clock->frameMs;
    }

    f32 t;
    if (self->inZone) {
        t = self->timer / (self->endZone ? self->def->endInTime : self->def->inTime);
        if (t > 1.0f) {
            t = 1.0f;
        }
    } else {
        t = 1.0f - self->timer / (self->endZone ? self->def->endOutTime : self->def->outTime);
        if (t <= 0.0f) {
            *out = *pos;
            return;
        }
    }

    const Vec3* offset = self->endZone ? &self->def->endOffset : &self->def->offset;
    f32 u = 1.0f - t;
    Vec3 p = *pos;
    out->x = p.x * u + offset->x * t;
    out->y = p.y * u + offset->y * t;
    out->z = p.z * u + offset->z * t;
}
