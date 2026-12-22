// REL unit .text 0x17924..0x17D24 (tu_016504): builds the collision volumes of
// a named level object.
//
// EQUIVALENT, not matching: retail uses inline vector classes with many stack
// temporaries; this writes the same arithmetic on plain floats.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

/* w at 0x0, vector part at 0x10 (both 16-byte slots). */
struct Quat {
    f32 w, pad0[3];
    f32 x, y, z, pad1;
};

/* Vector with the fourth word fn_1_17D24 / fn_1_17E3C write. */
struct Vec4 {
    Vec3 v;
    f32 w;
};

struct Collision;
struct Allocator;

struct BoxItem {
    u8 pad00[8];
    const char* name; /* 0x08 */
    Vec3 pos;         /* 0x0C */
    Vec3 size;        /* 0x18 */
};

struct RotBoxItem {
    u8 pad00[8];
    const char* name; /* 0x08 */
    Vec3 axis;        /* 0x0C */
    f32 angle;        /* 0x18 */
    Vec3 center;      /* 0x1C */
    Vec3 size;        /* 0x28 */
};

struct BoxList {
    u8 pad00[8];
    s32 count; /* 0x08 */
    u8 pad0C[4];
    BoxItem** items; /* 0x10 */
};

struct RotBoxList {
    u8 pad00[8];
    s32 count; /* 0x08 */
    u8 pad0C[4];
    RotBoxItem** items; /* 0x10 */
};

struct Level {
    u8 pad00[8];
    RotBoxList* rotBoxes; /* 0x08 */
    u8 pad0C[4];
    BoxList* boxes; /* 0x10 */
};

extern "C" {
extern Level* lbl_1_bss_4A268;
Collision* fn_1_13A638(Allocator* allocator, const Vec3* a, const Vec3* b, const Vec3* c, const Vec3* d, s32 e);
void fn_1_17D24(const Quat* q, Vec3* v);
void fn_1_17E3C(Vec3* out, const Quat* q, const Vec3* v);
int fn_8003D900(const char* a, const char* b, int n);
u32 strlen(const char* s);
double cos(double x);
double sin(double x);
s32 fn_1_17924(Allocator** allocator, const char* name, Collision** out, s32 max);
}

/* Creates one collision volume (corner + three edge ends) per level box whose
 * name starts with `name`; returns how many were stored in out[]. */
s32 fn_1_17924(Allocator** allocator, const char* name, Collision** out, s32 max) {
    s32 count = 0;
    u32 len = strlen(name);
    Level* level = lbl_1_bss_4A268;
    if (level == 0) {
        return 0;
    }

    for (s32 i = 0; i < level->boxes->count; i++) {
        BoxItem* item = level->boxes->items[i];
        if (fn_8003D900(item->name, name, len) != 0) {
            continue;
        }
        Vec3 base, ax, ay, az;
        base.x = item->pos.x - 0.5f * item->size.x;
        base.y = item->pos.y - 0.5f * item->size.y;
        base.z = item->pos.z - 0.5f * item->size.z;
        ax = base;
        ax.x += item->size.x;
        ay = base;
        ay.y += item->size.y;
        az = base;
        az.z += item->size.z;
        if (count < max) {
            out[count] = fn_1_13A638(*allocator, &base, &ax, &ay, &az, 0);
            count++;
        }
    }

    for (s32 j = 0; j < level->rotBoxes->count; j++) {
        RotBoxItem* item = level->rotBoxes->items[j];
        if (fn_8003D900(item->name, name, len) != 0) {
            continue;
        }
        Vec3 center = item->center;
        Vec3 size = item->size;
        f32 half = 0.5f * item->angle;
        Quat q;
        q.w = (f32)cos(half);
        q.x = item->axis.x;
        q.y = item->axis.y;
        q.z = item->axis.z;
        f32 s = (f32)sin(half);
        q.x *= s;
        q.y *= s;
        q.z *= s;

        /* The rotated size gives the offset from the center to the base corner. */
        Vec4 diag, ex, ey, ez;
        fn_1_17E3C(&diag.v, &q, &size);
        Vec3 base;
        base.x = center.x - 0.5f * diag.v.x;
        base.y = center.y - 0.5f * diag.v.y;
        base.z = center.z - 0.5f * diag.v.z;
        ex.v.x = size.x;
        ex.v.y = 0.0f;
        ex.v.z = 0.0f;
        ey.v.x = 0.0f;
        ey.v.y = size.y;
        ey.v.z = 0.0f;
        ez.v.x = 0.0f;
        ez.v.y = 0.0f;
        ez.v.z = size.z;
        fn_1_17D24(&q, &ex.v);
        fn_1_17D24(&q, &ey.v);
        fn_1_17D24(&q, &ez.v);
        if (count < max) {
            Vec3 ax, ay, az;
            ax.x = base.x + ex.v.x;
            ax.y = base.y + ex.v.y;
            ax.z = base.z + ex.v.z;
            ay.x = base.x + ey.v.x;
            ay.y = base.y + ey.v.y;
            ay.z = base.z + ey.v.z;
            az.x = base.x + ez.v.x;
            az.y = base.y + ez.v.y;
            az.z = base.z + ez.v.z;
            out[count] = fn_1_13A638(*allocator, &base, &ax, &ay, &az, 0);
            count++;
        }
    }
    return count;
}
