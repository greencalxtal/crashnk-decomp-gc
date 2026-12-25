// main_rel unit .text 0x7DC84-0x7E6A8
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Quat {
    f32 s;
    u8 pad4[0xC];
    f32 x, y, z, w; // 0x10
};

struct Object {
    u8 pad0[8];
    u8 type; // 0x08
    u8 pad9[7];
    Vec3 pos; // 0x10
    u8 pad1C[0x1C];
    u32 flags; // 0x38
    u8 pad3C[4];
    // 0x40: quaternion for types 43 and 47; 0x60: for types 27..30. The ranges
    // overlap, so they are read through accessors.
    const Quat* rotA() const { return (const Quat*)((const u8*)this + 0x40); }
    const Quat* rotB() const { return (const Quat*)((const u8*)this + 0x60); }
    s32 size() const { return *(const s32*)((const u8*)this + 0x70); }
    u8 flag() const { return *((const u8*)this + 0xD0); }
};

struct Node {
    Node* next; // 0x00
    s32 unk4;
    Object* object; // 0x08
};

struct Iter {
    void* list;  // 0x00
    Node* cur;   // 0x04
    u32 mask;    // 0x08
    u8 type;     // 0x0C
};

struct Spawn {
    s32 kind; // 0x00
    Vec3 pos; // 0x04
    Vec3 axis; // 0x10
    f32 angle; // 0x1C
};

struct Self {
    u8 pad0[0x38];
    s32 count;     // 0x38
    Spawn* spawns; // 0x3C
};

extern "C" void* lbl_1_bss_967C;
extern "C" f32 lbl_1_rodata_14A0C;
extern "C" f32 lbl_1_rodata_14A10;
extern "C" f32 lbl_1_rodata_14A28;
extern "C" void fn_1_2D79C(Iter* out, void* manager, s32 mask, s32 type);
extern "C" void fn_1_2B4A0(Node** out, void* list);
extern "C" void fn_1_7E6A8(Quat* out, const Quat* in);
extern "C" double fn_80082188(double x);

static inline void Fill(Spawn* out, s32 kind, const Object* object, const Quat* rot) {
    out->kind = kind;
    out->pos = object->pos;
    Quat q;
    fn_1_7E6A8(&q, rot);
    f32 s = lbl_1_rodata_14A10 - q.s * q.s;
    if (s > lbl_1_rodata_14A0C) {
        s = sqrtf(s);
    }
    f32 c = q.s;
    if (c < lbl_1_rodata_14A0C) {
        s = -s;
    }
    f32 inv = lbl_1_rodata_14A10 / s;
    f32 x = inv * q.x;
    f32 y = inv * q.y;
    f32 z = inv * q.z;
    f32 angle = (f32)fn_80082188(c > lbl_1_rodata_14A0C ? c : -c) * lbl_1_rodata_14A28;
    out->axis.x = x;
    out->axis.y = y;
    out->axis.z = z;
    out->angle = angle;
}

extern "C" void fn_1_7DC84(Self* self) {
    Spawn* out = self->spawns;
    s32 used = 0;
    Iter it;
    fn_1_2D79C(&it, lbl_1_bss_967C, -1, 0xFF);
    Node* cur = it.cur;
    Node* end;
    for (;;) {
        fn_1_2B4A0(&end, it.list);
        if (cur == end) {
            break;
        }
        Object* object = cur->object;
        switch (object->type) {
        case 27:
            Fill(out, object->flag() ? 3 : 2, object, object->rotB());
            out++;
            used++;
            break;
        case 28:
            Fill(out, 1, object, object->rotB());
            out++;
            used++;
            break;
        case 29:
            Fill(out, 5, object, object->rotB());
            out++;
            used++;
            break;
        case 30:
            Fill(out, 4, object, object->rotB());
            out++;
            used++;
            break;
        case 43:
            Fill(out, 6, object, object->rotA());
            out++;
            used++;
            break;
        case 47: {
            s32 kind;
            switch (object->size()) {
            case 1:
                kind = 7;
                break;
            case 2:
                kind = 8;
                break;
            case 5:
                kind = 9;
                break;
            default:
                kind = 0;
                break;
            }
            if (kind) {
                Fill(out, kind, object, object->rotA());
                out++;
                used++;
            }
            break;
        }
        }
        cur = cur->next;
        for (;;) {
            fn_1_2B4A0(&end, it.list);
            if (cur == end) {
                break;
            }
            Object* skip = cur->object;
            if (it.mask == 0xFFFFFFFF || (it.mask & skip->flags) || it.type == skip->type) {
                break;
            }
            cur = cur->next;
        }
    }
    for (s32 i = used; i < self->count; i++) {
        out->kind = 0;
        out++;
    }
}
