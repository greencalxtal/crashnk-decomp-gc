// REL unit .text 0x5FEEC..0x60F44 (hot census functions, "Unidentified race
// code"): kart camera / lean update helpers.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5FEEC: same normalized-direction / speed output through three
//   pointer outputs; mwcc colours the float temporaries differently.
// - fn_1_60030: matches.
// - fn_1_6010C: same item-box scan, target choice and fn_1_E3420 call; the
//   list walk and the flag tests are laid out differently.
// - fn_1_60484: same state reset and widget clears; register allocation only.
// - fn_1_606D0: same two-widget lean update with the 0.5 threshold
//   hysteresis; the paired-single vector code is written as scalar C.
// - fn_1_60C6C: same lean fraction and fn_1_1DE3EC submit.
//
// Offsets, calls and arguments from the retail disassembly (tu_05feec.s).
// fn_1_6C4B4 takes one argument (rel_6c4b4.cpp); extra float arguments m2c
// prints for it are caller register leftovers.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

struct Item {
    u8 pad0[0xC];
    u8 type;       // 0x0C
    u8 padD[3];
    u32 flags;     // 0x10
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Item* obj;     // 0x08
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
            Item* object = (Item*)cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
void fn_1_1DDBF4(void* self, f32 dt);
void fn_1_1DE3EC(u32, f32*, f32*, f32);
Iterator fn_1_4E498(s32, s32, s32);
void* fn_1_4EDD8(s32, s32);
void fn_1_6C0D8(void*);
void fn_1_6C160(void*, s32, s32);
void* fn_1_6C4B4(void*);
void fn_1_E3420(s32, void*, void*, s32);
void fn_1_184708(s32, void*);
void fn_800A6E3C(f32*, void*);
void fn_800AD880(f32*, f32*, void*);
void fn_800AD840(f32*, const f32*, const f32*, f32);
}

extern s32 lbl_1_bss_12C5C;
extern u8 lbl_1_bss_13AE8[];
extern s32 lbl_1_bss_3A794;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_B834;
static f32 lbl_1_data_CBB0 = 0.5f;

static s32 mode_slot(s32 mode) {
    switch (mode) {
    case 1: case 2: case 3: case 14: return 0;
    case 4: case 5: case 6: case 13: return 1;
    case 10: case 11: case 12: case 15: return 2;
    case 7: case 8: case 9: case 16: return 3;
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26: return 4;
    default: return 0;
    }
}

// r3 = self, r4..r7 = direction output, speed output, normalized dir, misc.
extern "C" void fn_1_5FEEC(void* self_, f32* out_speed, f32* dir, f32* misc) {
    u8* self = (u8*)self_;
    f32 x, y, z;
    if (A<u8>(self, 0x84) != 0) {
        f32 vx = A<f32>(dir, 0), vy = A<f32>(dir, 4), vz = A<f32>(dir, 8);
        x = A<f32>(self, 0x74);
        y = A<f32>(self, 0x78);
        z = A<f32>(self, 0x7C);
        f32 len2 = (vz * vz) + ((vx * vx) + (vy * vy));
        if (len2 > 0.0f) {
            f64 r = __frsqrte(len2);
            r = 0.5 * r * -(((f64)len2 * (r * r)) - 3.0);
            r = 0.5 * r * -(((f64)len2 * (r * r)) - 3.0);
            len2 = (f32)((f64)len2 * (0.5 * r * -(((f64)len2 * (r * r)) - 3.0)));
        }
        f32 inv = 1.0f / len2;
        A<f32>(dir, 0) = A<f32>(dir, 0) * inv;
        A<f32>(dir, 4) = A<f32>(dir, 4) * inv;
        A<f32>(dir, 8) = A<f32>(dir, 8) * inv;
        *out_speed = len2;
        s32 idx = A<s32>(self, 0x890) - 1;
        if (idx < 0) idx = 0x3F;
        *misc = A<f32>(B(self, idx << 5), 0x98);
    } else {
        u8* src = A<u8*>(self, 8);
        *out_speed = A<f32>(src, 0x6C);
        x = A<f32>(src, 0x60);
        y = A<f32>(src, 0x64);
        z = A<f32>(src, 0x68);
        *misc = A<f32>(src, 0x84);
    }
    A<f32>(dir, 0) = x;
    A<f32>(dir, 4) = y;
    A<f32>(dir, 8) = z;
}

extern "C" void fn_1_6010C(void* self_);
extern "C" void fn_1_606D0(void* self_, f32* dir, f32 dt, f32 arg1, f32 arg2);
extern "C" void fn_1_60C6C(void* self_, f32* dir, f32 dt, f32 a, f32 b);

extern "C" void fn_1_60030(void* self_) {
    u8* self = (u8*)self_;
    f32 ms = 0.001f * (f32)A<u32>(A<void*>(lbl_1_bss_84C0, 4), 8);
    f32 dir[3];
    f32 speed;
    f32 misc;
    fn_1_5FEEC(self_, &speed, dir, &misc);
    fn_1_6010C(self_);
    fn_1_606D0(self_, dir, 2.0f * ms, speed, misc);
    f32 tmp[3];
    tmp[0] = dir[0];
    tmp[1] = dir[1];
    tmp[2] = dir[2];
    fn_1_60C6C(self_, tmp, ms, speed, misc);
}

// Item-box scan and target selection; the item list is walked through the
// fn_1_1B804 pair of iterators.
extern "C" void fn_1_6010C(void* self_) {
    u8* self = (u8*)self_;
    u8* src = A<u8*>(self, 8);
    if (A<u8>(self, 0x960) != 0) return;
    if (mode_slot(A<u8>(self, 0xC)) == 4) return;
    void* p40 = A<void*>(self, 0x40);
    if (p40 == 0) return;

    u8 found = 0;
    u32 flags = A<u32>(A<void*>(src, 0x88), 4);
    if (flags & 0x1000) {
        Iterator it;
        it = fn_1_4E498(lbl_1_bss_12C5C, 0x10, 0xFF);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_1B804(it.list))) {
            Item* entry = it.cur.node->obj;
            if (entry->type == 0x1E && A<u8*>(entry, 0x18) == self) {
                found = 1;
                break;
            }
            it.next(mask, type);
        }
    }

    u8 enable;
    if (A<s32>(self, 0xCD8) <= 1 || A<u8>(src, 0x40) != 0 || A<u8>(src, 0x9A) != 0 ||
        A<u8>(src, 0x9B) != 0) {
        enable = 0;
    } else if (A<u8>(src, 0x48) != 0 || A<u8>(src, 0x31) != 0) {
        enable = A<u8>(self, 0x8E7);
    } else if (A<u8>(src, 0x30) != 0) {
        enable = 0;
    } else {
        u32 f = A<u32>(A<void*>(src, 0x88), 4);
        if ((f & 0x8000) || (f & 0x400)) {
            enable = A<u8>(self, 0x8E7);
        } else if (found != 0) {
            enable = A<u8>(self, 0x8E7);
        } else if (A<f32>(src, 0x6C) > A<f32>(self, 0x8F0) && A<f32>(src, 0x50) > 0.8f) {
            enable = A<u8>(self, 0x8E7);
        } else {
            u8* xf = (u8*)fn_1_6C4B4(A<void*>(self, 0x3C));
            f32 qx = A<f32>(xf, 0), qy = A<f32>(xf, 4), qz = A<f32>(xf, 8);
            f32 dot = A<f32>(src, 0x5C) * qz + (A<f32>(src, 0x54) * qx + A<f32>(src, 0x58) * qy);
            f32 a = dot < 0.0f ? -dot : dot;
            if (a > A<f32>(self, 0x8F4)) {
                enable = A<u8>(self, 0x8E7);
            } else {
                enable = 0;
            }
        }
    }

    s32 kind;
    u8* s8 = A<u8*>(self, 8);
    u32 f2 = A<u32>(A<void*>(s8, 0x88), 4);
    if (A<u8>(s8, 0x30) != 0 || A<u32>(s8, 0x2C) == 0x16 || (f2 & 0x8000) || (f2 & 0x400)) {
        kind = 1;
    } else if (found != 0) {
        kind = 2;
    } else {
        kind = 0;
    }
    s32 arg = -1;
    if (enable != 0) arg = kind;
    fn_1_E3420(lbl_1_bss_3A794, A<void*>(self, 0x900), self_, arg);
}

extern "C" void fn_1_60484(void* self_) {
    u8* self = (u8*)self_;
    A<f32>(self, 0x74) = 0.0f;
    A<f32>(self, 0x78) = 0.0f;
    A<f32>(self, 0x7C) = 0.0f;
    A<f32>(self, 0x80) = 0.0f;
    A<u8>(self, 0x8E4) = 0;
    A<u8>(self, 0x8E5) = 0;
    A<u8>(self, 0x8E6) = 0;
    A<s32>(self, 0x908) = -1;
    A<s32>(self, 0x90C) = 0;
    A<u8>(self, 0x914) = 0;
    A<u8>(self, 0x8E7) = 0;
    A<f32>(self, 0x964) = 0.0f;
    A<s32>(self, 0xC60) = 0;
    A<s32>(self, 0xC68) = 0;
    A<u8>(self, 0xC6C) = 0;
    A<s32>(self, 0xC70) = 0;
    A<f32>(self, 0x8E0) = 0.0f;
    A<s32>(self, 0xC84) = 0;
    A<u8>(self, 0xC8C) = 0;
    A<u8>(self, 0xC7C) = 0;
    A<u8>(self, 0xC7D) = 0;
    A<u8>(self, 0xC7E) = 0;
    A<u8>(self, 0xC7F) = 0;
    A<u8>(self, 0xC80) = 0;
    A<u8>(self, 0xC81) = 0;
    A<u8>(self, 0xC82) = 0;
    A<s32>(self, 0xC90) = 0;
    A<u8>(self, 0xCA0) = 0;
    A<u8>(self, 0xCA1) = 0;
    A<u8>(self, 0xCA2) = 0;
    A<u8>(self, 0xCC8) = 0;
    A<s32>(self, 0xCCC) = 0;
    A<s32>(self, 0xCD0) = 0;
    A<u8>(self, 0xD04) = 0;
    A<s32>(self, 0xD08) = 0x4E20;
    A<s32>(self, 0xD0C) = 0;
    A<s32>(self, 0xD10) = -1;
    A<s32>(self, 0xD14) = 0;
    A<s32>(self, 0xD18) = 0x2AF8;

    if (A<u8>(self, 0xC74) != 0) {
        A<u8>(self, 0xC74) = 0;
        u8* o = *(u8**)A<void*>(self, 0x38);
        A<f32>(o, 0xEC) = 1.0f;
        A<f32>(o, 0xF0) = 1.0f;
        A<f32>(o, 0xF4) = 1.0f;
        fn_1_184708(A<s32>(o, 0x1C), o);
        A<u8>(*(u8**)A<void*>(self, 0x38), 0xF8) = 0;
        u8* w40 = A<u8*>(self, 0x40);
        if (w40 != 0) {
            u8* o2 = *(u8**)w40;
            A<f32>(o2, 0xEC) = 1.0f;
            A<f32>(o2, 0xF0) = 1.0f;
            A<f32>(o2, 0xF4) = 1.0f;
            fn_1_184708(A<s32>(o2, 0x1C), o2);
            A<u8>(*(u8**)A<void*>(self, 0x40), 0xF8) = 0;
        }
    }
    fn_1_6C160(A<void*>(self, 0x38), 0, 0);
    fn_1_6C0D8(A<void*>(self, 0x38));
    A<s32>(self, 0xC64) = 0;
    if (mode_slot(A<u8>(self, 0xC)) != 4) {
        A<s32>(A<void*>(self, 0x40), 0x18) = -1;
        if (A<u8>(A<void*>(self, 8), 0x30) != 0) {
            fn_1_6C160(A<void*>(self, 0x40), 1, 1);
        } else {
            fn_1_6C160(A<void*>(self, 0x40), 0, 1);
        }
    }
    fn_1_6C160(A<void*>(self, 0x3C), 0, 0);
    fn_1_6C0D8(A<void*>(self, 0x3C));
}

struct Widget;
struct WidgetVTable {
    u8 pad[0xA8];
    void (*fnA8)(Widget*);      // 0xA8
    u8 pad2[4];
    void (*fnB0)(Widget*);      // 0xB0
    u8 pad3[8];
    void (*fnBC)(Widget*, u32, f32, f32, f32); // 0xBC
};
struct Widget {
    WidgetVTable* vt;
};

extern "C" void fn_1_606D0(void* self_, f32* dir, f32 dt, f32 arg1, f32 arg2) {
    u8* self = (u8*)self_;
    if (A<u32>(self, 0x40) == 0) return;
    u8* src = A<u8*>(self, 8);
    f32 blend = arg2;

    u8 c3 = 0, c4 = 0, c5 = 0;
    if (A<u8>(src, 0x30) == 0 && A<s32>(self, 0xCD8) == 2) c3 = 1;
    if (c3 != 0 && !(A<u32>(A<void*>(src, 0x88), 4) & 0x10)) c4 = 1;
    if (c4 != 0 && A<s32>(lbl_1_bss_B834, 0x154) == 1) c5 = 1;

    for (s32 i = 0, off = 0; i < 2; i++, off += 0x1C) {
        A<u8>(A<void*>(B(self, off), 0x920), 0x120) = c5;
    }
    if (c5 == 0) return;

    f32 up[3] = {0.0f, 0.0f, 1.0f};
    f32 side[3] = {0.0f, -1.0f, 0.0f};
    fn_800AD880(up, up, fn_1_6C4B4(A<void*>(self, 0x3C)));
    fn_800AD880(side, side, fn_1_6C4B4(A<void*>(self, 0x3C)));
    side[2] += up[2] * lbl_1_data_CBB0;
    side[0] += up[0] * lbl_1_data_CBB0;
    side[1] += up[1] * lbl_1_data_CBB0;

    if (A<s8>(lbl_1_bss_13AE8, 0x7C8) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7C8) = 1; A<f32>(lbl_1_bss_13AE8, 0x7C4) = 0.3f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x7D0) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7D0) = 1; A<f32>(lbl_1_bss_13AE8, 0x7CC) = 0.2f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x7D8) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7D8) = 1; A<f32>(lbl_1_bss_13AE8, 0x7D4) = 0.05f; }

    f32 dx = -dir[0], dy = -dir[1], dz = dir[2];
    f32 dot = dir[2] * side[2] + (dir[0] * side[0] + dir[1] * side[1]);
    if (dot > A<f32>(lbl_1_bss_13AE8, 0x7C4)) {
        blend = 0.0f;
        f32 k = arg1 * A<f32>(lbl_1_bss_13AE8, 0x7CC);
        if (k >= 1.0f) k = 1.0f;
        f32 inv = 1.0f - k;
        side[2] = 0.0f * k + (side[2] * inv);
        side[0] = dx * k + (side[0] * inv);
        side[1] = dy * k + (side[1] * inv);
    } else if (blend <= 0.0f) {
        blend = 0.0f;
        f32 k = arg1 * A<f32>(lbl_1_bss_13AE8, 0x7D4);
        if (k >= 1.0f) k = 1.0f;
        f32 inv = 1.0f - k;
        side[2] = 0.0f * k + (side[2] * inv);
        side[0] = dx * k + (side[0] * inv);
        side[1] = dy * k + (side[1] * inv);
    }

    for (s32 i = 0, off = 0; i < 2; i++, off += 0x1C) {
        u32 active = 0;
        s32 id;
        if (A<u8>(A<void*>(self, 8), 0x38) == 0 && (id = A<s32>(self, 0x8B0)) != -1) {
            u8* k = (u8*)fn_1_4EDD8(lbl_1_bss_12C5C, id);
            active = A<f32>(k, 8) / A<f32>(k, 0xC) >= 0.5f;
            if ((active && A<f32>(k, 0x44) < 0.5f) || (!active && A<f32>(k, 0x44) > 0.5f)) {
                Widget* w = A<Widget*>(self, off + 0x920);
                w->vt->fnA8(w);
                w = A<Widget*>(self, off + 0x920);
                w->vt->fnB0(w);
            }
        }
        f32 px, py, pz;
        if (mode_slot(A<u8>(self, 0xC)) == 4) {
            if (i == 0) { px = -0.535f; py = -1.0379f; pz = 0.6777f; }
            else { px = 0.535f; py = -1.0379f; pz = 0.6777f; }
        } else {
            if (i == 0) { px = -0.2833f; py = -0.8974f; pz = 0.7016f; }
            else { px = 0.2833f; py = -0.8974f; pz = 0.7016f; }
        }
        u8* o = B(self, off);
        A<f32>(o, 0x924) = px;
        A<f32>(o, 0x928) = py;
        A<f32>(o, 0x92C) = pz;
        A<f32>(o, 0x930) = side[0];
        A<f32>(o, 0x934) = side[1];
        A<f32>(o, 0x938) = side[2];
        Widget* w = *(Widget**)B(o, 0x920);
        w->vt->fnBC(w, active, dt, arg1, blend);
    }
}

extern "C" void fn_1_60C6C(void* self_, f32* dir, f32 dt, f32 a, f32 b) {
    u8* self = (u8*)self_;
    (void)dt; (void)b;
    if (A<u32>(self, 0x40) == 0) return;
    if (A<u32>(self, 0x958) == 0) return;
    fn_1_1DDBF4(A<void*>(self, 0x958), dt);
    if (A<u32>(A<void*>(self, 8), 0x2C) != 0x11 || A<s32>(self, 0xCD8) != 2) return;

    if (A<s8>(lbl_1_bss_13AE8, 0x7E0) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7E0) = 1; A<f32>(lbl_1_bss_13AE8, 0x7DC) = 0.7f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x7E8) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7E8) = 1; A<f32>(lbl_1_bss_13AE8, 0x7E4) = 10.0f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x7F0) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7F0) = 1; A<f32>(lbl_1_bss_13AE8, 0x7EC) = 0.2f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x7F8) == 0) { A<s8>(lbl_1_bss_13AE8, 0x7F8) = 1; A<f32>(lbl_1_bss_13AE8, 0x7F4) = 0.2f; }
    if (A<s8>(lbl_1_bss_13AE8, 0x800) == 0) { A<s8>(lbl_1_bss_13AE8, 0x800) = 1; A<f32>(lbl_1_bss_13AE8, 0x7FC) = 1.0f; }

    f32 m[16];
    fn_800A6E3C(m, fn_1_6C4B4(A<void*>(self, 0x3C)));
    f32 frac = a / A<f32>(lbl_1_bss_13AE8, 0x7E4);
    f32 lo = -A<f32>(lbl_1_bss_13AE8, 0x7F4);
    f32 hi = A<f32>(lbl_1_bss_13AE8, 0x7F4);
    f32 v[3];
    v[0] = m[12];
    v[1] = m[13];
    v[2] = m[14] + A<f32>(lbl_1_bss_13AE8, 0x7DC);
    A<f32>(dir, 8) = 0.0f;
    struct VTable { u8 pad[0x2C]; s32 (*fn)(void*); };
    u8* vtobj = B(lbl_1_bss_13AE8, 0x760);
    s32 r = (*(VTable**)vtobj)->fn(vtobj);
    f32 k = ((hi - lo) * ((f32)r / 2.1474836e9f)) + lo;
    v[0] += m[0] * k;
    v[1] += m[1] * k;
    v[2] += 0.0f * k;
    if ((0.0f * A<f32>(dir, 8)) + (m[4] * A<f32>(dir, 0) + m[5] * A<f32>(dir, 4)) < 0.0f) {
        v[2] += A<f32>(dir, 8) * A<f32>(lbl_1_bss_13AE8, 0x7FC);
        v[0] += A<f32>(dir, 0) * A<f32>(lbl_1_bss_13AE8, 0x7FC);
        v[1] += A<f32>(dir, 4) * A<f32>(lbl_1_bss_13AE8, 0x7FC);
    }
    fn_1_1DE3EC(A<u32>(self, 0x958), dir, v, frac);
}
