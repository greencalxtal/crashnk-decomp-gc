// REL unit .text 0x1D73FC..0x1D75B0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Sibling of rel_1d75b0: validates the scene object, then returns the +0x20 of
// the first of its +0x1C entries (first lbl_1_bss_5361C of them) that passes
// the fn_1_2BA3D4 visibility test, -1 when none. The fourth float of the point
// is retail's uninitialised f31.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec {
    u8 pad00[0x8];
    s32 count;  // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
};

struct RefObj {
    u8 pad00[0x4];
    s32 count;  // 0x4
};

struct Holder {
    RefObj* p;  // 0x0
};

struct Obj {
    u8 pad00[0x1C];
    Vec* f1C;  // 0x1C
    s32 f20;   // 0x20
    u8 pad24[0x4];
    Vec* f28;  // 0x28
    u8 pad2C[0x10];
    void* f3C;   // 0x3C
    RefObj* f40;  // 0x40
};

struct Self {
    f32 f00;  // 0x0
    f32 f04;  // 0x4
    f32 f08;  // 0x8
};

extern "C" {
u8 fn_8005A5AC(void* obj, u32 id);
void* fn_1_1D7844(Holder* h, s32 x);
u8 fn_1_2BA3D4(void* handle, f32* v, f32* min, s32 z);
void fn_1_1DA200();
void fn_800590E4(RefObj* p);
extern u32 lbl_1_bss_53290;
extern u32 lbl_1_bss_53260;
extern f32 lbl_1_rodata_172C0;
extern f32 lbl_1_rodata_172C4;
extern s32 lbl_1_bss_5361C;

static inline void* checked(void* obj, u32 id) {
    if (obj != 0 && fn_8005A5AC(obj, id) != 0) {
        return obj;
    }
    return 0;
}

static inline void set(f32* v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

s32 fn_1_1D73FC(Self* self, void* a) {
    void* valid = checked(a, lbl_1_bss_53290);
    f32 v[4] __attribute__((aligned(16)));
    f32 w;  // retail never initialises it (f31)
    set(v, self->f00, self->f08, self->f04, w);
    for (s32 i = 0; i < lbl_1_bss_5361C; i++) {
        Obj* o = (Obj*)((Obj*)valid)->f1C->items[i];
        if (o != 0 && fn_8005A5AC(o, lbl_1_bss_53260) != 0) {
        } else {
            o = 0;
        }
        if (o != 0) {
            if (o->f3C == 0) {
                fn_1_1DA200();
                Holder h;
                h.p = o->f40;
                if (h.p != 0) {
                    h.p->count++;
                }
                o->f3C = fn_1_1D7844(&h, 0);
                if (h.p != 0) {
                    h.p->count--;
                    if ((h.p->count & 0x7FFFFF) == 0) {
                        fn_800590E4(h.p);
                    }
                }
            }
            f32 min[3] __attribute__((aligned(16)));
            min[0] = lbl_1_rodata_172C0;
            min[1] = lbl_1_rodata_172C4;
            min[2] = lbl_1_rodata_172C4;
            if (fn_1_2BA3D4(o->f3C, v, min, 0) != 0) {
                return o->f20;
            }
        }
    }
    return -1;
}
}
