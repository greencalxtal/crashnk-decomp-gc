// REL unit .text 0x1E8648..0x1E8B58 (VV rendering): a 211-point grid (10 rows
// of 21 points plus the origin), its recentred unit directions, the builder of
// the vvDBGeometryAttr that draws it, and the unit's static initializer.
#include "fake_tgmath.h"
#include "rel/vv_dbgeom.h"

typedef float f32;

struct Point1E8648 {
    f32 x, y, z;
};

// lbl_1_bss_56BA8
struct Grid1E8648 {
    u8 pad0[0x354];
    f32 epsilon;                  // +0x354
    f32 maxValue;                 // +0x358
    f32 minValue;                 // +0x35C
    f32 length[0xD3];             // +0x360
    Point1E8648 point[0xD3];      // +0x6AC
    Point1E8648 direction[0xD3];  // +0x1090
    f32 longest;                  // +0x1A74
};

extern "C" {
extern Grid1E8648 lbl_1_bss_56BA8;
extern const f32 lbl_1_rodata_173A8;  // grid step
extern const f32 lbl_1_rodata_173AC;  // 0.0f
extern const f32 lbl_1_rodata_173B0;  // per-row factor of the y step
extern const f32 lbl_1_rodata_173B4;  // grid centre
extern const f32 lbl_1_rodata_173C8;  // 1.0f
extern const f32 __float_epsilon[];
extern const f32 __float_max[];
extern const f32 __float_min[];
void fn_80007024(void* array, void (*ctor)(), void (*dtor)(), u32 size, u32 count);
void fn_1_FCEFC();
void* fn_8005A8B4(void* self);
Rt* fn_8009001C(void* pool);
void fn_8005B9F8(void* list, Rt* child);
void fn_1_1E8AC8();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1E8AC8;
#pragma force_active off

static inline void set(Point1E8648* p, f32 x, f32 y, f32 z) {
    p->x = x;
    p->y = y;
    p->z = z;
}

extern "C" void fn_1_1E8648() {
    Grid1E8648* grid = &lbl_1_bss_56BA8;
    f32 zero = lbl_1_rodata_173AC;
    f32 x = zero;
    f32 y = zero;
    f32 width = lbl_1_rodata_173A8;
    f32 step = width;
    s32 n = 0;
    set(&grid->point[n], zero, zero, zero);
    for (s32 row = 0; row < 10; row++) {
        set(&grid->point[++n], x + width, y, zero);
        for (s32 i = 0; i < 10; i++) {
            y += step;
            set(&grid->point[++n], x, y, zero);
            set(&grid->point[++n], x + width, y, zero);
        }
        x += width;
        step *= lbl_1_rodata_173B0;
    }

    grid->longest = lbl_1_rodata_173AC;
    for (s32 k = 0; k < 0xD3; k++) {
        Point1E8648* p = &grid->point[k];
        Point1E8648* d = &grid->direction[k];
        set(d, p->x - lbl_1_rodata_173B4, p->y - lbl_1_rodata_173B4, p->z - lbl_1_rodata_173AC);
        if (d->x != lbl_1_rodata_173AC || d->y != lbl_1_rodata_173AC || d->z != lbl_1_rodata_173AC) {
            // separate statements: retail does not fuse these multiply-adds
            f32 xx = d->x * d->x;
            f32 yy = d->y * d->y;
            f32 zz = d->z * d->z;
            f32 sum = xx + yy;
            sum = zz + sum;
            f32 scale = lbl_1_rodata_173C8 / sqrtf(sum);
            d->x *= scale;
            d->y *= scale;
            d->z *= scale;
        }
        Point1E8648 rel;
        rel.x = p->x - lbl_1_rodata_173B4;
        rel.y = p->y - lbl_1_rodata_173B4;
        rel.z = p->z - lbl_1_rodata_173AC;
        f32 xx = rel.x * rel.x;
        f32 yy = rel.y * rel.y;
        f32 zz = rel.z * rel.z;
        f32 sum = xx + yy;
        sum = zz + sum;
        grid->length[k] = sqrtf(sum);
        grid->longest = grid->length[k] > grid->longest ? grid->length[k] : grid->longest;
    }
}

struct Owner1E8954 {
    u8 pad0[0x20];
    void* list;    // +0x20
    u8 pad24[0x30];
    DBGeom* geom;  // +0x54
};

extern "C" void fn_1_1E8954(Owner1E8954* self, void* arg) {
    Ref created;
    created.p = fn_8009001C(fn_8005A8B4(self));

    u32 format = 0x10005;  // vertex format bits
    ((DBAttr*)self->geom)->setup(&format, (void*)0xD3, 0, arg);

    DBGeom* geom = self->geom;
    dbAssign(&((DBGeom*)created.p)->current, (Rt*)geom);

    ((DBAttr*)created.p)->create(4, 1, 0);
    ((DBAttr*)created.p)->range(0, 0xD3);
    for (s32 i = 0; i < 0xD3; i++) {
        ((DBAttr*)((DBGeom*)created.p)->current)->attach(i, -1);
    }
    fn_8005B9F8(self->list, created.p);
}

extern "C" void fn_1_1E8AC8() {
    Grid1E8648* grid = &lbl_1_bss_56BA8;
    grid->epsilon = __float_epsilon[0];
    grid->maxValue = __float_max[0];
    grid->minValue = __float_min[0];
    fn_80007024(grid->point, fn_1_FCEFC, 0, sizeof(Point1E8648), 0xD3);
    fn_80007024(grid->direction, fn_1_FCEFC, 0, sizeof(Point1E8648), 0xD3);
}
