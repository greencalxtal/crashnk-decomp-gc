// REL unit .text 0x1A754..0x1B790: per-frame update of a player camera.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md). fn_1_1A754(self, outMat):
//   1. looks up the kart of player self->0x8 (list lbl_1_bss_12C5C) and returns
//      unless its flag bit 0x4 is set;
//   2. selects the parameter block (self->0xC) from the pad: input 0x1D
//      toggles the per-player view byte, input 0x1E and the game state add 2/4;
//   3. advances the timer 0x150 of state 0x14C;
//   4. kart state byte 0xB1 or self->0x148 set: animates the FOV and looks
//      along the node found in the object list, then returns;
//   5. otherwise runs the chase camera helpers and writes the look-at matrix.
//
// The call at pad vtable +0x34 returns an 8-byte pair in r3:r4; only the first
// word is used. The object search keeps the last visited object when nothing
// matches, as retail does. The direction at 0x2C0 is normalised without a zero
// check, as in retail.
//
// Names are local placeholders: only offsets, constants and calls are verified.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

struct V3 {
    f32 x, y, z;
    V3() {}
    V3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    V3(const V3& o) : x(o.x), y(o.y), z(o.z) {}
    V3& operator=(const V3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

inline V3 operator+(const V3& a, const V3& b) { return V3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline V3 operator-(const V3& a, const V3& b) { return V3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline V3 operator*(const V3& a, f32 s) { return V3(a.x * s, a.y * s, a.z * s); }
inline f32 length(const V3& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }

struct Node {
    Node* next;
    Node* prev;
    char* item;
};

struct Iter {
    void* list;
    Node* node;
    u32 mask;
    u8 key;
};

struct Pair {
    s32 a, b;
};

/* per-player byte at +0x30 of the view table, addressed as table + player */
struct ViewSlot {
    u8 pad[0x30];
    u8 toggled;
};

typedef f32 (*AxisFn)(void*, s32);
typedef Pair (*ButtonFn)(void*, s32);
typedef void (*SetParamsFn)(void*, void*);

extern "C" {
extern char* lbl_1_bss_12C5C;
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_7178;
extern char* lbl_1_bss_1E11C;
extern char* lbl_1_bss_28B0;
extern char* lbl_1_bss_4AD4;
extern char* lbl_1_bss_1ED2C;
extern char lbl_1_bss_50A0[];

char* fn_1_4ED10(void* list, s32 player);
char* fn_1_4EDD8(void* list, s32 player);
void* fn_1_20900(void* pads, s32 player);
void* fn_1_13EA0(void* cameras);
void* fn_1_150A8(void* owner, s32 a, s32 index);
void fn_1_13B8C(void* cameras, s32 player, s32 mode, f32 fov);
void fn_1_59DE8(void* kart, f32* mtx);
void fn_1_4E498(Iter* it, void* list, s32 mask, s32 key);
void fn_1_1B804(Node** end, void* list);
void fn_1_1B790(f32* quat, void* src);
u8 fn_1_6127C(void* kart);
void fn_1_18F78(void* self, void* kart, u8 b31, u8 moving, f32* mtx, V3* out, f32* speed);
void fn_1_18384(void* self, f32* mtx, V3* v, u8 b31, u8 b48, u8 moving, u8 b30, f32* out, f32 speed);
void fn_1_18248(void* self, u8 state13, f32* in, f32* out);
void fn_1_19370(void* self, f32* mtx, u8 b30, V3* up);
void fn_1_16590(void* self, void* kart, f32* mtx, u8 boost, V3* out, f32 speed);
void fn_1_177B8(void* self, f32* mtx, V3* up, V3* in, V3* eye, f32* a, f32* b, f32 speed);
void fn_1_1983C(void* self, u8 a, u8 b);
void fn_800A66FC(f32* mtx);
void fn_800A6E3C(void* dst, f32* src);
void fn_800A7B64(void* out, V3* eye, V3* target, V3* up);
void fn_800A8D9C(f32* mtx, V3* in, V3* out, s32 count);
void fn_800AAF98(f32* quat, f32* mtx);
void fn_1_1A754(char* self, void* outMat);
}

/* frame time in milliseconds */
#define FRAME_MS (AT(u32, AT(char*, lbl_1_bss_84C0, 4), 8))

static inline s32 viewIndex(char* self, u8 toggled) {
    return (AT(u8, self, 0x135) ? 4 : 0) + (AT(u8, self, 0x134) ? 2 : 0) + (toggled ? 1 : 0);
}

static inline bool isMoving(char* kart2) {
    f32 v = AT(f32, AT(char*, kart2, 4), 0x480);
    if (v < 0.0f)
        v = -v;
    return v > 0.01f;
}

void fn_1_1A754(char* self, void* outMat) {
    char* statics = lbl_1_bss_50A0;
    char* kart = fn_1_4ED10(lbl_1_bss_12C5C, AT(s32, self, 8));
    if (kart == 0 || !(AT(u32, kart, 0x10) & 4))
        return;

    char* kart2 = fn_1_4EDD8(lbl_1_bss_12C5C, AT(s32, self, 8));
    f32 dt = 0.001f * FRAME_MS;

    if (dt > 0.0f) {
        void* pad = fn_1_20900(lbl_1_bss_7178, AT(s32, self, 8));
        char* views = lbl_1_bss_1E11C;
        u8 toggled = ((ViewSlot*)(views + AT(s32, self, 8)))->toggled;
        s32 oldIndex = viewIndex(self, toggled);

        AT(u8, self, 0x135) = AT(s32, lbl_1_bss_28B0, 0x4C) == 2;
        AT(u8, self, 0x134) = AT(AxisFn, AT(char*, pad, 0), 0x30)(pad, 0x1E) > 0.5f;
        Pair pressed = AT(ButtonFn, AT(char*, pad, 0), 0x34)(pad, 0x1D);
        if (pressed.a > 0) {
            ViewSlot* slot = (ViewSlot*)(views + AT(s32, self, 8));
            toggled = toggled == 0;
            if (toggled != slot->toggled)
                AT(u8, views, 0x68) = 1;
            slot->toggled = toggled;
        }

        s32 newIndex = viewIndex(self, toggled);
        if (oldIndex != newIndex || AT(char*, self, 0xC) == 0) {
            void* params = fn_1_150A8(fn_1_13EA0(lbl_1_bss_4AD4), 1, newIndex);
            AT(SetParamsFn, AT(char*, self, 4), 0x14)(self, params);
        }
    }

    char* state = AT(char*, kart, 8);
    f32 kartMtx[16];
    fn_800A66FC(kartMtx);
    fn_1_59DE8(kart, kartMtx);

    AT(f32, self, 0x150) += 0.001f * FRAME_MS;
    switch (AT(s32, self, 0x14C)) {
    case 0:
        break;
    case 1: {
        f32 limit = AT(f32, AT(char*, self, 0xC), 0x1CC);
        if (AT(f32, self, 0x150) > limit) {
            AT(f32, self, 0x150) = limit;
            AT(s32, self, 0x14C) = 2;
        }
        break;
    }
    case 2:
        break;
    case 3: {
        f32 limit = AT(f32, AT(char*, self, 0xC), 0x1D0);
        if (AT(f32, self, 0x150) > limit) {
            AT(f32, self, 0x150) = limit;
            AT(s32, self, 0x14C) = 0;
        }
        break;
    }
    }

    if (AT(u8, state, 0xB1) || AT(u8, self, 0x148)) {
        fn_800A6E3C(self + 0x48, kartMtx);

        if (AT(u8, self, 0x148) ||
            (AT(u8, AT(char*, kart, 8), 0xB1) && AT(u8, lbl_1_bss_1ED2C, 0x181))) {
            AT(u8, self, 0x148) = 1;
            f32 t = 0.001f * (s32)FRAME_MS;
            if (!AT(u8, self, 0x149)) {
                AT(f32, self, 0x144) += AT(f32, AT(char*, self, 0xC), 0x1C0) * t;
                f32 limit = AT(f32, AT(char*, self, 0xC), 0x1BC);
                if (AT(f32, self, 0x144) > limit) {
                    AT(f32, self, 0x144) = limit;
                    AT(u8, self, 0x149) = 1;
                }
            } else {
                AT(f32, self, 0x144) -= AT(f32, AT(char*, self, 0xC), 0x1C4) * t;
                f32 limit = AT(f32, AT(char*, self, 0xC), 0x1C8);
                if (AT(f32, self, 0x144) < limit)
                    AT(f32, self, 0x144) = limit;
            }
            fn_1_13B8C(lbl_1_bss_4AD4, AT(s32, self, 8), -1, AT(f32, self, 0x144));
        }

        u32 wanted = AT(u32, kart2, 0x3C);
        char* item = 0;
        Iter first;
        fn_1_4E498(&first, lbl_1_bss_12C5C, 0x40, 0xFF);
        Iter it = first;
        for (;;) {
            Node* end;
            fn_1_1B804(&end, it.list);
            if (it.node == end)
                break;
            item = it.node->item;
            if (wanted == AT(u32, AT(char*, item, 8), 0x20))
                break;
            it.node = it.node->next;
            for (;;) {
                Node* innerEnd;
                fn_1_1B804(&innerEnd, it.list);
                if (it.node == innerEnd)
                    break;
                char* next = it.node->item;
                if (it.mask == 0xFFFFFFFF || (it.mask & AT(u32, next, 0x10)) ||
                    it.key == AT(u8, next, 0xC))
                    break;
                it.node = it.node->next;
            }
        }

        if (item == 0)
            return;
        char* node = AT(char*, item, 8);
        if (!AT(u8, node, 0x38))
            return;

        V3 target = AT(V3, node, 0xC);
        V3 eye = target;
        f32 quat[4];
        f32 nodeMtx[16];
        fn_1_1B790(quat, node + 0x28);
        fn_800A66FC(nodeMtx);
        fn_800AAF98(quat, nodeMtx);
        V3 up(nodeMtx[4], nodeMtx[5], nodeMtx[6]);
        V3 fwd(nodeMtx[8], nodeMtx[9], nodeMtx[10]);

        /* function-local statics of retail: value and guard byte */
        if (!AT(s8, statics, 0x530)) {
            AT(s8, statics, 0x530) = 1;
            AT(f32, statics, 0x52C) = 5.25f;
        }
        if (!AT(s8, statics, 0x538)) {
            AT(s8, statics, 0x538) = 1;
            AT(f32, statics, 0x534) = 1.0f;
        }
        up = up * 8.0f;
        eye = eye + up;
        fwd = fwd * AT(f32, statics, 0x52C);
        target = target + fwd;
        fwd = fwd * AT(f32, statics, 0x534);
        eye = eye + fwd;
        fn_800A7B64(outMat, &eye, &target, (V3*)(self + 0x3C));
        return;
    }

    if (AT(u8, state, 0x34))
        return;

    AT(f32, self, 0x8C) = AT(u8, state, 0x48) ? 0.0f : AT(f32, self, 0x8C) + dt;

    f32 t = 0.001f * FRAME_MS;
    u8 b40 = AT(u8, state, 0x40);
    AT(u8, self, 0x98) = AT(u8, state, 0x30);
    if (AT(u8, self, 0x98)) {
        AT(f32, self, 0x90) += t;
        AT(f32, self, 0x94) = 0.0f;
        if (b40 && !AT(u8, self, 0xA4)) {
            AT(u8, self, 0xA4) = 0;
            AT(f32, self, 0xA0) += t;
            AT(f32, self, 0x9C) = 0.0f;
        } else {
            AT(u8, self, 0xA4) = 1;
            AT(f32, self, 0xA0) = 0.0f;
            AT(f32, self, 0x9C) += t;
        }
    } else {
        AT(f32, self, 0x90) = 0.0f;
        AT(f32, self, 0x94) += t;
        AT(u8, self, 0xA4) = 0;
        AT(f32, self, 0xA0) += t;
        AT(f32, self, 0x9C) = 0.0f;
    }

    V3 v158, up, v140, eye, target;
    f32 speed, side, lift;
    f32 viewMtx[16], camMtx[16];

    fn_1_18F78(self, kart, AT(u8, state, 0x31), AT(u8, state, 0x48) || isMoving(kart2), kartMtx,
               &v158, &speed);
    fn_800A66FC(viewMtx);
    fn_1_18384(self, kartMtx, &v158, AT(u8, state, 0x31), AT(u8, state, 0x48), isMoving(kart2),
               AT(u8, state, 0x30), viewMtx, speed);
    fn_800A66FC(camMtx);
    fn_1_18248(self,
               AT(s32, AT(char*, fn_1_4EDD8(lbl_1_bss_12C5C, AT(s32, self, 8)), 4), 0x3E0) == 0xD,
               viewMtx, camMtx);
    fn_1_19370(self, camMtx, AT(u8, state, 0x30), &up);
    fn_1_16590(self, kart, camMtx, AT(f32, AT(char*, kart2, 4), 0x4C8) > 0.0f, &v140, speed);
    fn_1_177B8(self, camMtx, &up, &v140, &eye, &side, &lift, speed);

    char* params = AT(char*, self, 0xC);
    V3 offset = AT(V3, params, 0x28);
    offset.z += side * AT(f32, params, 0xBC);
    offset.z += lift * AT(f32, params, 0xC0);
    fn_800A8D9C(viewMtx, &offset, &offset, 1);
    target = offset;

    if (fn_1_6127C(kart)) {
        /* fixed camera: nearest of the four presets at +0x104 (eye +0, up +0x18) */
        V3 pos(camMtx[12], camMtx[13], camMtx[14]);
        s32 best = -1;
        f32 bestDist = -1.0f;
        for (s32 i = 0; i < 4; i++) {
            V3 d = pos - AT(V3, AT(char*, self, 0xC), 0x104 + i * 0x24);
            if (best == -1 || length(d) < bestDist) {
                best = i;
                bestDist = length(d);
            }
        }

        params = AT(char*, self, 0xC);
        eye = AT(V3, params, 0x104 + best * 0x24);
        up = AT(V3, params, 0x11C + best * 0x24);
        if (AT(u8, self, 0x160)) {
            f32 k = AT(f32, params, 0x194);
            if (AT(u8, params, 0x5C)) {
                f32 step = 0.001f * FRAME_MS;
                if (!AT(s8, statics, 0x4D8)) {
                    AT(s8, statics, 0x4D8) = 1;
                    AT(f32, statics, 0x4D4) = 150.0f;
                }
                k *= step * AT(f32, statics, 0x4D4);
                k = k < 1.0f ? k : 1.0f;
            }
            V3 last = AT(V3, self, 0x154);
            target = last + (target - last) * k;
        }
        AT(V3, self, 0x154) = target;
        AT(u8, self, 0x160) = 1;
    } else {
        AT(u8, self, 0x160) = 0;
    }

    if (outMat) {
        fn_1_1983C(self, AT(f32, AT(char*, kart2, 4), 0x4C8) > 0.0f,
                   AT(f32, AT(char*, kart2, 4), 0x4C8) > 0.0f);

        V3& dir = AT(V3, self, 0x2C0);
        dir = target;
        dir.x -= eye.x;
        dir.y -= eye.y;
        dir.z -= eye.z;
        f32 inv = 1.0f / length(dir);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        AT(V3, self, 0x2CC) = eye;
        AT(V3, self, 0x2D8) = up;
        fn_800A7B64(outMat, &eye, &target, &up);
    }
}
