// REL unit .text 0xAF964..0xB16A4: the weapon spawners after fn_1_AF5A4. Each
// one builds a projectile from its user's transform (+4 of self), hands it to
// the object manager and returns it.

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

// retail rounds every product before the sum, so scale and add stay apart
static inline void Scale(Vec4& v, f32 k) {
    v.x *= k;
    v.y *= k;
    v.z *= k;
}

static inline void Add(Vec4& v, const Vec4& o) {
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
}

static inline void Sub(Vec4& v, const Vec4& o) {
    v.x -= o.x;
    v.y -= o.y;
    v.z -= o.z;
}

static inline f32 Dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// returns the length from before
static inline f32 Normalize(Vec4& v) {
    f32 len = sqrtf(v.z * v.z + (v.x * v.x + v.y * v.y));
    if (len != 0.0f)
        Scale(v, 1.0f / len);
    else
        len = 0.0f;
    return len;
}

// scratch for fn_1_AF8B0: the word at +0 and the four at +0x10
struct Frame {
    f32 f[8];
};

static inline void LoadFrame(Frame& out, const char* mtx) {
    out.f[0] = AT(f32, mtx, 0x40);
    out.f[4] = AT(f32, mtx, 0x50);
    out.f[5] = AT(f32, mtx, 0x54);
    out.f[6] = AT(f32, mtx, 0x58);
    out.f[7] = AT(f32, mtx, 0x5C);
}

struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    Vec4 vector;   // 0x10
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
char* fn_1_AEE48(char* self, s32 mode);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
void* fn_1_BA650(void* self, void* pool, void* pos, void* owner);
void* fn_1_B92E0(void* self, void* pool, void* pos, void* owner);
void* fn_1_BDC5C(void* self, void* pool, void* pos, void* owner);
void fn_1_8B920(void* phys, void* frame);
void fn_1_37C78(void* phys, void* velocity);
void fn_1_B6EBC(void* self, f32 v);
void fn_1_B6EC4(void* self, f32* dir);
void fn_1_B9F48(void* self, void* target);
void fn_1_BE7E4(void* self, void* target);
double fn_80082188(double x);   // acos
double sin(double x);

void* fn_1_AF964(char* self);
void* fn_1_B0230(char* self);
void* fn_1_B0908(char* self);
void* fn_1_B12D8(char* self);
}

#define PHYS(self) AT(char*, AT(char*, AT(char*, AT(char*, self, 4), 0x78), 0x2C), 0)
// the same body of a spawned object
#define OBJ_PHYS(obj) AT(char*, AT(char*, AT(char*, obj, 0x70), 0x2C), 0)

// 0xAF964: the second thrown object; with the user's flag +0x73 set it also
// gets an aim point from two ray casts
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
            Normalize(vel);
            Scale(vel, t * AT(f32, lbl_1_bss_2C328, 0x3D8));
            Add(pos, vel);
        }
    }

    Vec4 aim; Load(aim, PHYS(self) + 0x20);
    Normalize(aim);
    Scale(aim, 0.3f);
    fn_1_B58F0(&tmp, self);
    Add(aim, tmp);

    Vec4 from = pos;
    char* world = AT(char*, lbl_1_bss_60E68, 0x74);
    if (fn_1_232BAC(world, &aim, &from, 0, 0)) {
        Load(pos, world + 0x40);
        Scale(pos, 0.02f);
        Add(pos, *(Vec4*)(world + 0x30));
    }

    char* ent = AT(char*, self, 4);
    char* mtx = AT(char*, PHYS(self), 0x94);
    Frame in;
    Frame out;
    LoadFrame(in, mtx);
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
        Scale(end, reach);
        Vec4 up; Load(up, phys + 0x20);
        Scale(up, 5.0f);
        Add(pos, up);
        Add(end, pos);

        if (fn_1_232BAC(ray, &pos, &end, 0, 0)) {
            // value at +0x3E0, guard at +0x3E4
            if (!lbl_1_bss_2C328[0x3E4]) {
                lbl_1_bss_2C328[0x3E4] = 1;
                AT(f32, lbl_1_bss_2C328, 0x3E0) = 1.5f;
            }
            Load(up, PHYS(self) + 0x10);
            Scale(up, AT(f32, lbl_1_bss_2C328, 0x3E0));
            Load(end, ray + 0x30);
            Sub(end, up);
        } else {
            // probe 20 units down from the aim point
            Load(pos, PHYS(self) + 0x20);
            Scale(pos, -20.0f);
            Add(pos, end);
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

// Travel direction of the user on the plane of its up vector; its forward
// vector when it barely moves.
static inline void TravelDir(Vec4& dir, const Vec4& vel, const Vec4& fwd, const Vec4& up) {
    dir = vel;
    if (Normalize(dir) < 0.2f)
        dir = fwd;
    Vec4 rise = up;
    Scale(rise, Dot(dir, up));
    Sub(dir, rise);
    if (Normalize(dir) < 0.2f)
        dir = fwd;
}

// Spawn point: 1.25 ahead of start, or where the ray hits, then 1.25 up.
static inline void SpawnPoint(Vec4& spawn, Vec4& start, const Vec4& fwd, const Vec4& up) {
    spawn = fwd;
    Scale(spawn, 1.25f);
    Add(spawn, start);
    char* world = AT(char*, lbl_1_bss_60E68, 0x74);
    if (fn_1_232BAC(world, &start, &spawn, 0, 0))
        Load(spawn, world + 0x30);
    Vec4 lift = up;
    Scale(lift, 1.25f);
    Add(spawn, lift);
}

// 0xB0230
void* fn_1_B0230(char* self) {
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 start = tmp;
    start.w = 1.0f;

    char* phys = PHYS(self);
    Vec4 vel; Load(vel, phys + 0x40);
    Vec4 fwd; Load(fwd, phys + 0x10);
    Vec4 up; Load(up, phys + 0x20);

    Vec4 spawn;
    SpawnPoint(spawn, start, fwd, up);
    Vec4 dir;
    TravelDir(dir, vel, fwd, up);

    Vec4 shot = vel;
    if (Dot(dir, fwd) < -0.1f)
        Scale(shot, 0.0f);
    Vec4 push = dir;
    Scale(push, 5.0f);
    Add(shot, push);
    Vec4 aim = dir;
    Scale(aim, 1250.0f);
    Add(aim, start);

    char* ent = AT(char*, self, 4);
    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));

    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xC0);
    if (obj != 0)
        obj = fn_1_BA650(obj, pool, &spawn, ent);

    AT(u8, obj, 0x44) = fn_1_5744C(AT(void*, self, 4));
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    fn_1_37C78(OBJ_PHYS(obj), &shot);
    Load(AT(Vec4, obj, 0xA0), (char*)&aim);
    fn_1_B6EC4(obj, &fwd.x);
    fn_1_B6EBC(obj, 15.0f);
    AT(s32, obj, 0x78) = 60000;
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// 0xB0908: the same with a target from fn_1_AEE48
void* fn_1_B0908(char* self) {
    char* cfg = lbl_1_bss_3ECE4;
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 start = tmp;
    start.w = 1.0f;

    char* phys = PHYS(self);
    Vec4 vel; Load(vel, phys + 0x40);
    Vec4 fwd; Load(fwd, phys + 0x10);
    Vec4 up; Load(up, phys + 0x20);
    Vec4 right; Load(right, phys + 0x30);

    Vec4 dir;
    TravelDir(dir, vel, fwd, up);
    u8 reversing = Dot(dir, fwd) < -0.1f;
    Vec4 spawn;
    SpawnPoint(spawn, start, fwd, up);

    Vec4 shot;
    Vec4 push;
    if (reversing) {
        // retail scales its uninitialised shot by 0 here; w stays garbage there
        shot.x = shot.y = shot.z = shot.w = 0.0f;
        push = fwd;
    } else {
        shot = vel;
        push = dir;
    }
    Scale(push, 5.0f);
    Add(shot, push);
    Vec4 aim = dir;
    Scale(aim, 1250.0f);
    Add(aim, start);

    char* target = fn_1_AEE48(self, 3);

    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    Vec4 heading = shot;
    Normalize(heading);
    f32 dot = Dot(fwd, heading);
    f32 angle = (f32)fn_80082188(MAX(-1.0f, MIN(1.0f, dot)));
    if (Dot(right, heading) > 0.0f)
        angle = -angle;
    angle = 0.5f * angle;

    // retail turns the frame into a local it never reads
    Rotation rotation;
    Frame turned;
    rotation.scalar = (f32)cos(angle);
    rotation.vector = up;
    Scale(rotation.vector, (f32)sin(angle));
    fn_1_5AF9C(turned.f, frame.f, &rotation);

    char* ent = AT(char*, self, 4);
    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xC0);
    if (obj != 0)
        obj = fn_1_B92E0(obj, pool, &spawn, ent);

    AT(u8, obj, 0x44) = fn_1_5744C(AT(void*, self, 4));
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    fn_1_37C78(OBJ_PHYS(obj), &shot);
    Load(AT(Vec4, obj, 0xA0), (char*)&aim);
    fn_1_B6EC4(obj, &fwd.x);
    fn_1_B6EBC(obj, AT(f32, cfg, 8));
    AT(s32, obj, 0x78) = AT(s32, cfg, 0x10);
    fn_1_B9F48(obj, target);
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}

// 0xB12D8: bowling bomb, thrown backwards when the user's +0x68 is set
void* fn_1_B12D8(char* self) {
    char* cfg = lbl_1_bss_3ECE4;
    u8 back = AT(f32, AT(char*, self, 4), 0x68) != 0.0f;
    char* phys = PHYS(self);
    Vec4 fwd; Load(fwd, phys + 0x10);
    u8 reversing = Dot(*(Vec4*)(phys + 0x40), fwd) < 0.0f;

    Vec4 spawn; Load(spawn, phys + 0x20);
    Scale(spawn, 1.15f);
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Add(spawn, tmp);

    f32 speed = 5.0f;
    if (!reversing && !back)
        speed += AT(f32, AT(char*, AT(char*, self, 4), 0x78), 0x42C);

    char* target = fn_1_AEE48(self, 4);

    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    if (back) {
        // retail turns the frame into a local it never reads
        Rotation rotation;
        Frame turned;
        Vec4 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        rotation.scalar = (f32)cos(1.57075f);
        rotation.vector = axis;   // w is never written, as in retail
        Scale(rotation.vector, (f32)sin(1.57075f));
        fn_1_5AF9C(turned.f, frame.f, &rotation);
        speed *= -1.0f;
    }
    Vec4 shot = fwd;
    Scale(shot, speed);

    char* ent = AT(char*, self, 4);
    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xC0);
    if (obj != 0)
        obj = fn_1_BDC5C(obj, pool, &spawn, ent);

    AT(u8, obj, 0x44) = fn_1_5744C(AT(void*, self, 4));
    fn_1_37C78(OBJ_PHYS(obj), &shot);
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    AT(s32, obj, 0x78) = 15000;
    fn_1_BE7E4(obj, target);
    fn_1_B6EBC(obj, back ? AT(f32, cfg, 0xE0) : AT(f32, cfg, 0x84));
    fn_1_B6EC4(obj, &shot.x);
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}
