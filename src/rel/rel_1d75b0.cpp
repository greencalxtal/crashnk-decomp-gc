// REL unit .text 0x1D75B0..0x1D7844.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Visibility search over a scene object's child list. arg1 is validated with
// fn_8005A5AC against lbl_1_bss_53290; arg2 (-1 means none) is first tried as
// an index into the object's +0x1C vector, then the +0x1C vector is scanned
// for the entry whose +0x20 equals arg2. The entry is revalidated against
// lbl_1_bss_53260 and its +0x28 vector is walked: each child gets its +0x3C
// handle lazily built once (+0x40 refcounted source, fn_1_1D7844, the usual
// count & 0x7FFFFF release through fn_800590E4), then fn_1_2BA3D4 tests the
// child against self's {+0, +8, +4} point (the fourth float is retail's
// uninitialised f31) and the {1,0,0} minimum; the first passing child's +0x20
// is returned, -1 when none.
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

s32 fn_1_1D75B0(Self* self, void* a, s32 idx) {
    void* valid = 0;
    if (a != 0 && fn_8005A5AC(a, lbl_1_bss_53290) != 0) {
        valid = a;
    }
    Obj* found = 0;
    if (idx != -1) {
        Obj* o = (Obj*)((Vec*)((Obj*)valid)->f1C)->items[idx];
        if (o != 0 && fn_8005A5AC(o, lbl_1_bss_53260) != 0) {
        } else {
            o = 0;
        }
        found = o;
        if (o != 0 && idx == o->f20) {
            goto found_label;
        }
    }
    {
        Vec* v = ((Obj*)valid)->f1C;
        for (s32 i = 0; i < v->count; i++) {
            Obj* o = (Obj*)v->items[i];
            if (o != 0 && fn_8005A5AC(o, lbl_1_bss_53260) != 0) {
            } else {
                o = 0;
            }
            if (o != 0 && idx != o->f20) {
                found = o;
                goto found_label;
            }
        }
    }
found_label:
    if (found == 0) {
        return -1;
    }
    void* q = 0;
    if (found != 0 && fn_8005A5AC(found, lbl_1_bss_53260) != 0) {
        q = found;
    }
    Obj* cur = (Obj*)q;
    f32 v[4] __attribute__((aligned(16)));
    v[0] = self->f00;
    v[1] = self->f08;
    v[2] = self->f04;
    v[3] = 0.0f;
    f32 min[3];
    min[0] = lbl_1_rodata_172C0;
    min[1] = lbl_1_rodata_172C4;
    min[2] = lbl_1_rodata_172C4;
    for (s32 i = 0;; i++) {
        if (cur != 0) {
            if (cur->f3C == 0) {
                fn_1_1DA200();
                Holder h;
                h.p = cur->f40;
                if (h.p != 0) {
                    h.p->count++;
                }
                cur->f3C = fn_1_1D7844(&h, 0);
                if (h.p != 0) {
                    h.p->count--;
                    if ((h.p->count & 0x7FFFFF) == 0) {
                        fn_800590E4(h.p);
                    }
                }
            }
            if (fn_1_2BA3D4(cur->f3C, v, min, 0) != 0) {
                return cur->f20;
            }
        }
        Vec* list = ((Obj*)found)->f28;
        if (i < list->count) {
            cur = (Obj*)list->items[i];
        } else {
            return -1;
        }
    }
}
}
