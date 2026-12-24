// main_rel unit .text 0xD5C44-0xD6A74 (weapons: spawns the track's pickups).
//
// For every entry of the node's placement list that is allowed in the current
// game mode, builds a position and rotation (optionally snapped to the ground
// below) and constructs one weapon object of the entry's type.
//
// Names are local placeholders: only offsets and call targets are verified.
#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;

struct Entry {
    s32 type;      // 0x00
    float pos[3];  // 0x04
    float axis[3]; // 0x10
    float angle;   // 0x1C
};

struct List {
    u8 pad0[8];
    s32 count;  // 0x08
    u8 padC[4];
    void* data; // 0x10
};

struct Node {
    u8 pad0[8];
    List* list; // 0x08
};

struct Mode {
    u8 pad0[0x54];
    s32 mode; // 0x54
    s32 sub;  // 0x58
    u8 pad5C[0x84 - 0x5C];
    u8 unk84; // 0x84
};

struct Ground {
    u8 pad0[0x30];
    float hit[4];    // 0x30
    float normal[3]; // 0x40
};

class Pool {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size); // 0x1C
};

struct Vec3 {
    float x, y, z;
};

struct Vec4f {
    float x, y, z, w;
};

struct IgMatrix {
    float m[4][4];
};

// Rotation argument of the constructors (two 16-byte blocks).
struct Rot {
    float w;
    float pad[3];
    Vec4f v;
};

struct V4 {
    float x, y, z, w;
};

struct M44;

extern "C" {
extern void* lbl_1_bss_4A1E8;
extern void* lbl_1_bss_4A204;
extern void* lbl_1_bss_967C;
extern u8 lbl_1_bss_365F8[];
extern u8* lbl_1_bss_730;
extern u8* lbl_1_bss_60E68;
extern Mode* lbl_1_bss_27C0;
extern u8* lbl_1_bss_1ED2C;
extern const float lbl_1_rodata_156E8;
extern const float lbl_1_rodata_156F8;
extern const float lbl_1_rodata_15710;
extern const float lbl_1_rodata_15714;

double cos(double x);
double sin(double x);
s32 fn_1_196CF0(u32 a, s32 b, s32 c);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_1_136A10(void* a, s32 b);
void fn_800A66FC(void* p);
void fn_1_D6A74(float* out, const float* in);
void fn_800AAF98(const Vec4f* q, IgMatrix* m);
s32 fn_1_232BAC(void*, void*, void*, s32, s32);
void fn_800AD76C(Vec3* v, Vec3* b);
void fn_800AAAA8(V4* q, const M44* m);
void* fn_1_D3118(void* obj, void* factory, void* a, void* b);
void* fn_1_D4EA0(void* obj, void* factory, void* a, void* b);
void* fn_1_DFB30(void* obj, void* factory, void* a, void* b, s32 kind);
void fn_1_2D6E8(void* a, void* b);
}

// Lazily initialised matrix row index, a function-local static in retail.
static inline s32 RowIndex(s32 offset, s32 value) {
    if (*(s8*)(lbl_1_bss_365F8 + offset + 4) == 0) {
        *(s32*)(lbl_1_bss_365F8 + offset) = value;
        lbl_1_bss_365F8[offset + 4] = 1;
    }
    return *(s32*)(lbl_1_bss_365F8 + offset);
}

static inline void Normalize(Vec3* v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        len = sqrtf(len);
    }
    float inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline void Lift(float* pos, const Vec3& n, float k) {
    pos[0] += n.x * k;
    pos[1] += n.y * k;
    pos[2] += n.z * k;
}

extern "C" void fn_1_D5C44(void* self, u32 src) {
    void* meta = lbl_1_bss_967C;
    s32 count = 0;

    Node* placement = (Node*)fn_1_196CF0(src, (s32)lbl_1_bss_4A1E8, 0);
    if (!(placement != 0 && fn_8005A5AC(placement, lbl_1_bss_4A1E8) != 0)) {
        placement = 0;
    }
    Node* flags = (Node*)fn_1_196CF0(src, (s32)lbl_1_bss_4A204, 0);
    if (!(flags != 0 && fn_8005A5AC(flags, lbl_1_bss_4A204) != 0)) {
        flags = 0;
    }

    if (placement != 0) {
        Pool* pool = (Pool*)fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
        Ground* ground = *(Ground**)(lbl_1_bss_60E68 + 0x74);
        IgMatrix mtx __attribute__((aligned(16)));
        fn_800A66FC(&mtx);

        for (s32 i = 0; i < placement->list->count; i++) {
            Entry* e = (Entry*)placement->list->data + i;
            Mode* mode = lbl_1_bss_27C0;
            s32 type = e->type;
            u8 use = type != 3 && type != 4 && type != 5 && type != 7 && type != 8;

            switch (mode->mode) {
            case 0:
                if (mode->sub == 6) {
                    use = type == 3 || type == 4 || type == 5;
                } else if (mode->sub == 5) {
                    use = use || type == 7 || type == 8;
                }
                break;
            case 1:
                use = 0;
                break;
            case 4:
                use = use || type == 7 || type == 8;
                break;
            }
            if (!use) {
                continue;
            }

            float angle = lbl_1_rodata_156E8 * e->angle;
            Rot rot __attribute__((aligned(16)));
            rot.w = (float)cos((double)angle);
            float s = (float)sin((double)angle);
            rot.v.x = e->axis[0] * s;
            rot.v.y = e->axis[1] * s;
            rot.v.z = e->axis[2] * s;
            rot.v.w = 0.0f; // retail stores a stale stack word; never read

            float pos[4] __attribute__((aligned(16)));
            pos[0] = e->pos[0];
            pos[1] = e->pos[1];
            pos[2] = e->pos[2];
            pos[3] = 1.0f;

            Vec4f quat __attribute__((aligned(16)));
            fn_1_D6A74(&quat.x, &rot.w);
            fn_800AAF98(&quat, &mtx);

            s32 rowSide = RowIndex(0x39C, 0);
            s32 rowUp = RowIndex(0x3A4, 1);
            s32 rowFwd = RowIndex(0x3AC, 2);

            Vec3 side = *(Vec3*)mtx.m[rowSide];
            Vec3 up = *(Vec3*)mtx.m[rowUp];
            Vec3 fwd = *(Vec3*)mtx.m[rowFwd];

            u8 snap = 1;
            if (flags != 0) {
                u32* data = (u32*)flags->list->data;
                Mode* m = lbl_1_bss_27C0;
                if ((data[i] & 2) && m->mode == 4 && m->sub == 0xF && m->unk84 == 0) {
                    continue;
                }
                u32 f = data[i];
                if ((f & 4) && m->mode == 4 && m->sub == 0xF && m->unk84 != 0) {
                    continue;
                }
                snap = f & 1;
            }

            if (snap) {
                float end[4] __attribute__((aligned(16)));
                end[0] = fwd.x * lbl_1_rodata_156F8 + pos[0];
                end[1] = fwd.y * lbl_1_rodata_156F8 + pos[1];
                end[2] = fwd.z * lbl_1_rodata_156F8 + pos[2];
                end[3] = 1.0f;

                if ((u8)fn_1_232BAC(ground, pos, end, 0, 0)) {
                    pos[0] = ground->hit[0];
                    pos[1] = ground->hit[1];
                    pos[2] = ground->hit[2];
                    pos[3] = ground->hit[3];
                    fwd = *(Vec3*)ground->normal;

                    Vec3 right = fwd;
                    fn_800AD76C(&right, &up);
                    Normalize(&right);

                    Vec3 newUp = fwd;
                    fn_800AD76C(&newUp, &right);
                    Normalize(&newUp);

                    *(Vec3*)mtx.m[rowSide] = right;
                    *(Vec3*)mtx.m[rowFwd] = fwd;
                    *(Vec3*)mtx.m[rowUp] = newUp;

                    V4 q __attribute__((aligned(16)));
                    fn_800AAAA8(&q, (const M44*)&mtx);
                    rot.w = -q.w;
                    rot.v.x = q.x;
                    rot.v.y = q.y;
                    rot.v.z = q.z;
                    rot.v.w = 1.0f;
                }
            }

            void* obj;
            switch (e->type) {
            case 0:
                Lift(pos, fwd, lbl_1_rodata_15710);
                obj = pool->alloc(0xE0);
                if (obj != 0) {
                    obj = fn_1_D3118(obj, pool, pos, &rot);
                }
                fn_1_2D6E8(meta, obj);
                break;
            case 6:
                Lift(pos, fwd, lbl_1_rodata_15714);
                obj = pool->alloc(0xE0);
                if (obj != 0) {
                    obj = fn_1_D3118(obj, pool, pos, &rot);
                }
                ((u8*)obj)[0xD0] = 1;
                fn_1_2D6E8(meta, obj);
                break;
            case 1:
                Lift(pos, fwd, lbl_1_rodata_15714);
                obj = pool->alloc(0xD0);
                if (obj != 0) {
                    obj = fn_1_D4EA0(obj, pool, pos, &rot);
                }
                fn_1_2D6E8(meta, obj);
                break;
            case 3:
            case 4:
            case 5: {
                Lift(pos, fwd, lbl_1_rodata_15714);
                count++;
                obj = pool->alloc(0xE0);
                if (obj != 0) {
                    obj = fn_1_DFB30(obj, pool, pos, &rot, e->type - 2);
                }
                fn_1_2D6E8(meta, obj);
                break;
            }
            }
        }
    }

    u8* stats = lbl_1_bss_1ED2C;
    *(s32*)(stats + 0x1A8) = count;
    *(s32*)(stats + 0x1AC) = 0;
}
