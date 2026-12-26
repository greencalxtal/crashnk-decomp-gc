// REL unit .text 0xCCACC..0xCD800 (weapons: per-frame weapon update, hot
// census function; part of auto unit tu_0cc634, fn_1_CC634 stays auto).
//
// Per frame: two filtered list walks over the active weapon list update the
// +0x55 "locked" flag, then the item timer fires the 7-slot icon animation
// (+0x50 widget), the warp-pad state machine drives the +0x4C widget and the
// +0x3C bar, and the +0x24 cooldown widget eases toward the hit distance.
// All the widget state goes through the fn_1_6C* accessors; the +0x28 block
// is a 4-float basis and fn_1_CD800 copies it into the matrix handed to
// fn_1_6C3A8.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cc634.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#include "fake_tgmath.h"

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

// Object at self+8, the weapon mount of the kart.
struct WeaponMount {
    u8 pad0[0xC];
    f32 x;        // 0x0C
    f32 y;        // 0x10
    f32 z;        // 0x14
    u8 pad18[8];
    u32 f20;      // 0x20
    u32 f24;      // 0x24
    Vec4 basis;   // 0x28
    u8 pad38[4];
    s32 state;    // 0x3C
    u8 flag40;    // 0x40
    u8 pad41[3];
    u32 f44;      // 0x44
};

// Object returned by fn_1_4EDC8.
struct HitTarget {
    u8 pad0[0x58];
    f32 x;        // 0x58
    f32 y;        // 0x5C
    f32 z;        // 0x60
};

// Widget instance behind a handle.
struct Widget {
    u8 pad0[0x1C];
    u32 f1C;      // 0x1C
    u8 pad20[0x90];
    f32 fB0;      // 0xB0
    u8 padB4[0x38];
    f32 fEC;      // 0xEC
    f32 fF0;      // 0xF0
    f32 fF4;      // 0xF4
    u8 fF8;       // 0xF8
};

struct Handle {
    Widget* obj;  // 0x00
    u8 pad4[0x18];
    u8 b1C;       // 0x1C
    u8 pad1D;
    signed char b1E;  // 0x1E
};

// Sub-objects of a list node's payload.
struct NodeSub {
    u8 pad0[0xB1];
    u8 flagB1;    // 0xB1
};

struct NodeSub2 {
    u8 pad0[0x1E];
    signed char kind1E;  // 0x1E
};

struct NodeOwner {
    u8 pad0[8];
    NodeSub* sub;   // 0x08
    u8 bC;          // 0x0C
    u8 padD[3];
    u32 mask10;     // 0x10
    u8 pad14[0x28];
    NodeSub2* sub2; // 0x3C
};

struct Node {
    Node* next;      // 0x00
    u8 pad4[4];
    NodeOwner* owner; // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_1B804(List* list);   // end of list

// Same iterator source as the matched fn_1_57228 (rel_564b4.cpp): the u8 layer
// around the comparisons and the base class are what mwcc needs.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_1B804(list))) {
            NodeOwner* object = (NodeOwner*)cur.node->owner;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->mask10) ||
                filterType == object->bC) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct Self {
    u8 pad0[8];
    WeaponMount* mount;  // 0x08
    u8 padC[0x10];
    u32 f1C;             // 0x1C
    Handle* w20;         // 0x20
    Handle* w24;         // 0x24
    Handle* p28[5];      // 0x28..0x38
    Handle* w3C;         // 0x3C
    Handle* p40[3];      // 0x40..0x48
    Handle* w4C;         // 0x4C
    Handle* w50;         // 0x50
    u8 b54;              // 0x54
    u8 b55;              // 0x55
    u8 pad56[0x12];
    u32 handle68;        // 0x68
    u8 pad6C[4];
    s32 timer70;         // 0x70
    u8 b74;              // 0x74
};

// Global frame counter access: lbl_1_bss_84C0 -> +4 -> +8.
struct FrameSub {
    u8 pad0[8];
    u32 count;  // 0x08
};

struct FrameManager {
    void* f0;      // 0x00
    FrameSub* f4;  // 0x04
};

struct RaceCfg {
    u8 pad0[0x32C];
    f32 range32C;  // 0x32C
};

struct Manager {
    u8 pad0[0x60];
    s32 f60;       // 0x60
    u8 pad64[0x130];
    u8 f194;       // 0x194
};

// Lazily initialised constants at lbl_1_bss_33E48.
struct StaticFloats {
    u8 pad0[0x688];
    f32 f688;      // 0x688
    u8 f68C;       // 0x68C
    f32 f690;      // 0x690
    u8 f694;       // 0x694
    f32 f698;      // 0x698
    u8 f69C;       // 0x69C
};

extern "C" {

extern FrameManager* lbl_1_bss_84C0;
extern void* lbl_1_bss_12C5C;
extern Manager* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_3ECE4;
extern StaticFloats lbl_1_bss_33E48;

Iterator fn_1_4E498(void* pool, s32 mask, s32 type);
void* fn_1_4EDC8(void* list, s32 arg);
u8 fn_1_7FF08(Manager* manager, u32 a, s32 index);
s32 fn_1_801E8(Manager* manager, u32 b, s32 index);
u32 fn_1_1031B8(void* manager, const char* name, const Vec3* pos, s32 a,
                s32 b, f32 f1, f32 f2);
void fn_1_184708(void* self, void* arg);
void fn_1_CD800(f32* out, const f32* in);
void fn_1_6C33C(Handle* w, const Vec3* v);
void fn_1_6C3A8(Handle* w, const f32* m);
void fn_1_6C160(Handle* w, s32 a, s32 b);
void fn_1_6C43C(Handle* w, u32 enable);
void fn_1_6C4C0(Handle* w);
void fn_1_6C0D8(Handle* w);
u8 fn_1_6C468(Handle* w);
void fn_1_6C5CC(Handle* w, f32 value);

static void setColor(Handle* w, f32 r, f32 g, f32 b, f32 value) {
    Widget* o = w->obj;
    o->fF8 = 1;
    o->fEC = r;
    o->fF0 = g;
    o->fF4 = b;
    fn_1_184708((void*)o->f1C, o);
}

void fn_1_CCACC(Self* self) {
    WeaponMount* m = self->mount;
    f32 step = 0.001f * (f32)(s32)lbl_1_bss_84C0->f4->count;

    // Filtered walk of the active weapon list.
    if (self->b55 == 0) {
        Iterator it;
        it = fn_1_4E498(lbl_1_bss_12C5C, 4, 0xFF);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_1B804(it.list))) {
            if (it.cur.node->owner->sub->flagB1)
                self->b55 = 1;
            it.next(mask, type);
        }
    } else {
        Iterator it;
        it = fn_1_4E498(lbl_1_bss_12C5C, 4, 0xFF);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_1B804(it.list))) {
            NodeOwner* owner = it.cur.node->owner;
            if (!owner->sub->flagB1 && owner->sub2->kind1E != 0xE &&
                lbl_1_bss_1ED2C->f194 == 0 && lbl_1_bss_1ED2C->f60 == -1)
                self->b55 = 0;
            it.next(mask, type);
        }
    }

    // Item timer: fire the icon animation of the 7 slots.
    if (self->b54 != 0) {
        self->b54 = 0;
        if (self->w50 != 0) {
            for (s32 i = 0; i <= 6; i++) {
                if (!fn_1_7FF08(lbl_1_bss_1ED2C, m->f20, i))
                    continue;
                switch (fn_1_801E8(lbl_1_bss_1ED2C, m->f24, i)) {
                case 6:
                    setColor(self->w50, 0.0f, 0.33f, 1.0f, 0.33f);
                    break;
                case 7:
                    setColor(self->w50, 0.0f, 1.0f, 0.0f, 0.0f);
                    break;
                case 8:
                    setColor(self->w50, 1.0f, 0.0f, 0.0f, 1.0f);
                    break;
                case 9:
                    setColor(self->w50, 0.5f, 0.0f, 0.5f, 0.5f);
                    break;
                case 10:
                    setColor(self->w50, 1.0f, 1.0f, 0.0f, 1.0f);
                    break;
                }
                if (self->w50->obj->fF8 != 0)
                    break;
            }
        }
    }

    // Distance to the ray hit point (if the mount has a target).
    if (m->state != 0) {
        HitTarget* hit = (HitTarget*)fn_1_4EDC8(lbl_1_bss_12C5C, 0);
        if (hit != 0) {
            f32 dx = m->x - hit->x;
            f32 dy = m->y - hit->y;
            f32 dz = m->z - hit->z;
            f32 dist2 = dz * dz + (dx * dx + dy * dy);
            // Retail also normalises the direction into dead stack slots;
            // only the length is used below.
            f32 dist = sqrtf(dist2);
            if (lbl_1_bss_33E48.f68C == 0) {
                lbl_1_bss_33E48.f68C = 1;
                lbl_1_bss_33E48.f688 = 45.0f;
            }
            if (dist < ((RaceCfg*)lbl_1_bss_3ECE4)->range32C)
                self->b74 = 1;
        }
    }

    // Warp-pad state machine.
    s32 mode = 0;
    s32 enable = 0;
    s32 barEnable = 0;
    switch (m->state) {
    case 0:
        mode = 0;
        enable = 1;
        break;
    case 1:
        if (self->b74 != 0) {
            signed char k = self->w4C->b1E;
            if (k != 3 && k != 1) {
                Vec3 pos;
                pos.x = m->x;
                pos.y = m->y;
                pos.z = m->z;
                self->handle68 = fn_1_1031B8(
                    lbl_1_bss_43CDC, "warppad:activating", &pos, 0, 0, 0.0f,
                    1.0f);
                mode = 3;
            } else if (k == 3) {
                int ready = self->w4C->b1E == 3 && self->w4C->b1C != 0;
                mode = ready ? 1 : 3;
            } else if (k == 1) {
                mode = 1;
            }
        } else {
            mode = 2;
            enable = 1;
            barEnable = 1;
        }
        break;
    case 2:
        mode = 3;
        if ((self->w4C->b1E == 3 && self->w4C->b1C != 0) ||
            self->w4C->b1E == 1)
            mode = 1;
        break;
    case 3:
        mode = 1;
        break;
    default:
        mode = 0;
        enable = 1;
        break;
    }
    if (mode == 0 && m->flag40 != 0) {
        fn_1_6C43C(self->w4C, 1);
    } else {
        fn_1_6C43C(self->w4C, 0);
        fn_1_6C160(self->w4C, mode, 0);
    }

    // Position/basis of the mount to the three widgets.
    {
        Vec3 pos;
        f32 mat[4];
        pos.x = m->x;
        pos.y = m->y;
        pos.z = m->z;
        fn_1_6C33C(self->w4C, &pos);
        fn_1_CD800(mat, &m->basis.x);
        fn_1_6C3A8(self->w4C, mat);
        fn_1_6C4C0(self->w4C);
        fn_1_6C0D8(self->w4C);
    }
    if (self->w50 != 0) {
        Vec3 pos;
        f32 mat[4];
        pos.x = m->x;
        pos.y = m->y;
        pos.z = m->z;
        fn_1_6C33C(self->w50, &pos);
        fn_1_CD800(mat, &m->basis.x);
        fn_1_6C3A8(self->w50, mat);
        fn_1_6C160(self->w50, mode, 0);
        fn_1_6C43C(self->w50, enable);
        fn_1_6C4C0(self->w50);
        fn_1_6C0D8(self->w50);
    }
    {
        Vec3 pos;
        f32 mat[4];
        pos.x = m->x;
        pos.y = m->y;
        pos.z = m->z;
        fn_1_6C33C(self->w3C, &pos);
        fn_1_CD800(mat, &m->basis.x);
        fn_1_6C3A8(self->w3C, mat);
        fn_1_6C160(self->w3C, 1, 0);
        fn_1_6C43C(self->w3C, barEnable);
    }

    // Bar fill.
    if (self->b55 != 0) {
        if (fn_1_6C468(self->w3C) == 0) {
            if (lbl_1_bss_33E48.f694 == 0) {
                lbl_1_bss_33E48.f694 = 1;
                lbl_1_bss_33E48.f690 = 1.0718113f;
            }
            f32 value = self->w3C->obj->fB0 - step * lbl_1_bss_33E48.f690;
            if (value <= 0.0f) {
                fn_1_6C43C(self->w3C, 1);
                fn_1_6C5CC(self->w3C, 0.0f);
                for (s32 i = 0; i < 5; i++)
                    if (self->p28[i] != 0)
                        fn_1_6C5CC(self->p28[i], 0.0f);
            } else {
                fn_1_6C5CC(self->w3C, value);
                for (s32 i = 0; i < 5; i++)
                    if (self->p28[i] != 0)
                        fn_1_6C5CC(self->p28[i], value);
            }
        }
    } else if (fn_1_6C468(self->w3C) != 0 && barEnable == 0) {
        fn_1_6C5CC(self->w3C, 0.0f);
        for (s32 i = 0; i < 5; i++)
            if (self->p28[i] != 0)
                fn_1_6C5CC(self->p28[i], 0.0f);
    } else {
        f32 fill = self->w3C->obj->fB0;
        if (fill != 1.0f) {
            if (lbl_1_bss_33E48.f69C == 0) {
                lbl_1_bss_33E48.f69C = 1;
                lbl_1_bss_33E48.f698 = 0.53590566f;
            }
            fill += step * lbl_1_bss_33E48.f698;
            if (fill >= 1.0f)
                fill = 1.0f;
            fn_1_6C5CC(self->w3C, fill);
            for (s32 i = 0; i < 5; i++)
                if (self->p28[i] != 0)
                    fn_1_6C5CC(self->p28[i], fill);
        }
    }
    fn_1_6C4C0(self->w3C);
    fn_1_6C0D8(self->w3C);

    if (self->w20 != 0) {
        fn_1_6C160(self->w20, 7, 0);
        fn_1_6C0D8(self->w20);
    }

    // Cooldown widget: timer down, then fade by hit distance.
    if (self->w24 != 0 && barEnable == 0) {
        if (self->timer70 > 0) {
            self->timer70 -= lbl_1_bss_84C0->f4->count;
            if (self->timer70 <= 0) {
                self->timer70 = 0;
                fn_1_6C43C(self->w24, 0);
            }
        } else {
            HitTarget* hit = (HitTarget*)fn_1_4EDC8(lbl_1_bss_12C5C, 0);
            if (hit != 0) {
                f32 dx = hit->x - m->x;
                f32 dy = hit->y - m->y;
                f32 dz = hit->z - m->z;
                f32 fade = (dz * dz + (dx * dx + dy * dy) - 20.0f) / 200.0f;
                if (fade > 1.0f)
                    fade = 1.0f;
                if (fade < 0.0f)
                    fade = 0.0f;
                fn_1_6C5CC(self->w24, fade);
                setColor(self->w24, fade, fade, fade, fade);
            }
            fn_1_6C160(self->w24, 0, 0);
            fn_1_6C0D8(self->w24);
        }
    }

    for (s32 i = 0; i < 3; i++)
        if (self->p40[i] != 0)
            fn_1_6C0D8(self->p40[i]);
    for (s32 i = 0; i < 5; i++) {
        if (self->p28[i] != 0) {
            fn_1_6C160(self->p28[i], 0, 0);
            fn_1_6C0D8(self->p28[i]);
        }
    }
}

}  // extern "C"
