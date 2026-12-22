// REL unit .text 0x177B8..0x17924 (tu_016504): the camera update chaining the
// clip, look-ahead and smoothing steps.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct M44;

struct CameraDef {
    u8 pad000[0x5C];
    u8 frameScaled; /* 0x5C */
    u8 pad05D[0x1B];
    u8 useClip; /* 0x78 */
    u8 pad079[0x13];
    u8 useLead; /* 0x8C */
    u8 pad08D[3];
    Vec3 eye;      /* 0x90 */
    f32 hitRadius; /* 0x9C */
    f32 leadLo;    /* 0xA0 */
    f32 leadHi;    /* 0xA4 */
    f32 leadScale; /* 0xA8 */
    u8 useSmooth;  /* 0xAC */
    u8 pad0AD[3];
    f32 smoothFast; /* 0xB0 */
    f32 smoothLo;   /* 0xB4 */
    f32 smoothHi;   /* 0xB8 */
    u8 pad0BC[0x24];
    u8 limitLead; /* 0xE0 */
    u8 pad0E1[3];
    f32 limitTime; /* 0xE4 */
};

struct Camera {
    u8 pad00[0xC];
    CameraDef* def; /* 0x0C */
    u8 pad10[0x20];
    Vec3 offset; /* 0x30 */
    u8 pad3C[0x50];
    f32 time; /* 0x8C */
};

extern "C" {
extern const f32 lbl_1_rodata_13E28; /* 0.0 */
void fn_800A8D9C(const M44* m, const Vec3* in, Vec3* out, u32 count);
void fn_1_16B5C(Camera* self, const Vec3* pos, const Vec3* dir, Vec3* out, f32* outDist, f32 speed);
void fn_1_16FF0(Camera* self, const M44* m, const Vec3* dir, const Vec3* pos, Vec3* out, f32* outDist, f32 speed);
void fn_1_17410(Camera* self, const M44* m, const Vec3* pos, const Vec3* target, Vec3* out, f32 speed);
void fn_1_177B8(Camera* self, const M44* m, const Vec3* dir, const Vec3* target, Vec3* out, f32* outDist,
                f32* outClip, f32 speed);
}

void fn_1_177B8(Camera* self, const M44* m, const Vec3* dir, const Vec3* target, Vec3* out, f32* outDist,
                f32* outClip, f32 speed) {
    Vec3 p;
    f32 dist, clip;
    dist = lbl_1_rodata_13E28;
    clip = lbl_1_rodata_13E28;
    p.x = target->x;
    p.y = target->y;
    p.z = target->z;

    fn_800A8D9C(m, &p, &p, 1);
    if (self->def->useClip) {
        fn_1_16B5C(self, &p, dir, &p, &clip, speed);
    }
    u8 lead = self->def->useLead;
    if (self->def->limitLead && self->time <= self->def->limitTime) {
        lead = 0;
    }
    if (lead) {
        fn_1_16FF0(self, m, dir, &p, &p, &dist, speed);
    }
    if (self->def->useSmooth) {
        fn_1_17410(self, m, &p, target, &p, speed);
    }
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    *outDist = dist;
    *outClip = clip;
}
