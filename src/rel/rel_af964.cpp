// Not registered yet: `python3 tools/factory/unit.py add rel 0xAF964 0xB0230`, then `done`, takes this file as it is.
// REL unit .text 0xAF964..0xB0230: constructor of the second thrown object; a
// trailing user (flag +0x73) also gets an aim point from two ray casts.

#include "fake_tgmath.h"
#include "rel/twins.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// field-by-field float load, as retail does (no integer copy)
static inline void Load(Vec4& v, const char* p) {
    v.x = AT(f32, p, 0);
    v.y = AT(f32, p, 4);
    v.z = AT(f32, p, 8);
    v.w = AT(f32, p, 12);
}

// scratch for fn_1_AF8B0: the word at +0 and the four at +0x10
struct Frame {
    f32 f[8];
};

extern "C" {
extern char* lbl_1_bss_3ECE4;
extern char* lbl_1_bss_60E68;
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern char lbl_1_bss_2C328[];

u8 fn_1_232BAC(void* world, void* start, void* end, s32 a, s32 b);
void fn_1_B58F0(Vec4* out, void* self);
void fn_1_AF8B0(f32* out, f32* in);
void* fn_1_136A10(void* a, s32 b);
void* fn_1_D2030(void* self, void* pool, void* pos, void* frame, void* owner);
void fn_1_D07F8(void* self, Vec4* point, void* up, s32 n, f32 x);
u8 fn_1_5744C(void* self);
void fn_1_2D6E8(void* a, void* b);

void* fn_1_AF964(char* self);
}

#define PHYS(self) AT(char*, AT(char*, AT(char*, AT(char*, self, 4), 0x78), 0x2C), 0)

void* fn_1_AF964(char* self) {
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;

    if (AT(u8, AT(char*, self, 4), 0x73) == 0) {
        f32 t = 1.0f;
        f32 rate = AT(f32, AT(char*, AT(char*, self, 4), 0x78), 0x42C) / 20.0f;
        if (rate < t)
            t = rate;
        if (t > 0.3f) {
            // function statics of retail: value at +0x3D8, guard at +0x3DC
            if (!lbl_1_bss_2C328[0x3DC]) {
                lbl_1_bss_2C328[0x3DC] = 1;
                AT(f32, lbl_1_bss_2C328, 0x3D8) = 2.0f;
            }
            Vec4 vel; Load(vel, PHYS(self) + 0x40);
            f32 len = sqrtf(vel.z * vel.z + (vel.x * vel.x + vel.y * vel.y));
            if (len != 0.0f) {
                f32 inv = 1.0f / len;
                vel.x *= inv;
                vel.y *= inv;
                vel.z *= inv;
            }
            f32 k = t * AT(f32, lbl_1_bss_2C328, 0x3D8);
            pos.x += vel.x * k;
            pos.y += vel.y * k;
            pos.z += vel.z * k;
        }
    }

    Vec4 aim; Load(aim, PHYS(self) + 0x20);
    f32 len = sqrtf(aim.z * aim.z + (aim.x * aim.x + aim.y * aim.y));
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        aim.x *= inv;
        aim.y *= inv;
        aim.z *= inv;
    }
    aim.x *= 0.3f;
    aim.y *= 0.3f;
    aim.z *= 0.3f;
    fn_1_B58F0(&tmp, self);
    aim.x += tmp.x;
    aim.y += tmp.y;
    aim.z += tmp.z;

    Vec4 from = pos;
    char* world = AT(char*, lbl_1_bss_60E68, 0x74);
    if (fn_1_232BAC(world, &aim, &from, 0, 0)) {
        Vec4* normal = (Vec4*)(world + 0x40);
        Vec4* hit = (Vec4*)(world + 0x30);
        pos.x = normal->x * 0.02f + hit->x;
        pos.y = normal->y * 0.02f + hit->y;
        pos.z = normal->z * 0.02f + hit->z;
        pos.w = normal->w;
    }

    char* ent = AT(char*, self, 4);
    char* mtx = AT(char*, PHYS(self), 0x94);
    Frame in;
    Frame out;
    in.f[0] = AT(f32, mtx, 0x40);
    in.f[4] = AT(f32, mtx, 0x50);
    in.f[5] = AT(f32, mtx, 0x54);
    in.f[6] = AT(f32, mtx, 0x58);
    in.f[7] = AT(f32, mtx, 0x5C);
    fn_1_AF8B0(out.f, in.f);

    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xE0);
    if (obj != 0)
        obj = fn_1_D2030(obj, pool, &pos, &out, ent);

    if (AT(u8, AT(char*, self, 4), 0x73) != 0) {
        char* car = AT(char*, AT(char*, self, 4), 0x78);
        char* cfg = lbl_1_bss_3ECE4;
        char* ray = AT(char*, lbl_1_bss_60E68, 0x74);
        char* phys = PHYS(self);
        Vec4 end; Load(end, phys + 0x10);
        f32 reach = fabsf(AT(f32, car, 0x42C)) * AT(f32, cfg, 0x21C) + AT(f32, cfg, 0x218);
        end.x *= reach;
        end.y *= reach;
        end.z *= reach;
        Vec4* up = (Vec4*)(phys + 0x20);
        pos.x += up->x * 5.0f;
        pos.y += up->y * 5.0f;
        pos.z += up->z * 5.0f;
        end.x += pos.x;
        end.y += pos.y;
        end.z += pos.z;

        if (fn_1_232BAC(ray, &pos, &end, 0, 0)) {
            // value at +0x3E0, guard at +0x3E4
            if (!lbl_1_bss_2C328[0x3E4]) {
                lbl_1_bss_2C328[0x3E4] = 1;
                AT(f32, lbl_1_bss_2C328, 0x3E0) = 1.5f;
            }
            f32 back = AT(f32, lbl_1_bss_2C328, 0x3E0);
            Vec4* fwd = (Vec4*)(PHYS(self) + 0x10);
            Vec4* hit = (Vec4*)(ray + 0x30);
            end.x = hit->x - fwd->x * back;
            end.y = hit->y - fwd->y * back;
            end.z = hit->z - fwd->z * back;
            end.w = hit->w;
        } else {
            // probe 20 units down from the aim point
            up = (Vec4*)(PHYS(self) + 0x20);
            pos.x = up->x * -20.0f + end.x;
            pos.y = up->y * -20.0f + end.y;
            pos.z = up->z * -20.0f + end.z;
            pos.w = up->w;
            if (fn_1_232BAC(ray, &end, &pos, 0, 0))
                Load(end, ray + 0x30);
            else
                end = pos;
        }
        fn_1_D07F8(obj, &end, PHYS(self) + 0x20, 0x226, 5.0f);
    }

    AT(u8, obj, 0xD4) = fn_1_5744C(AT(void*, self, 4));
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}
