// REL unit .text 0x107D98..0x10826C (game audio): look up a table row by name,
// build its oriented box corners and hand them to the emitter; clamp the
// emitter's gain and move the shared "current" pointer.
//
// Names are local placeholders: offsets, calls and arguments are from retail.

#include "rel/sound_entry.h"

#include "fake_tgmath.h"

extern "C" double cos(double);
extern "C" double sin(double);

extern "C" {
extern const f32 lbl_1_rodata_15E88;
extern const f32 lbl_1_rodata_15E8C;
extern const f32 lbl_1_rodata_15E90;
extern const f32 lbl_1_rodata_15E94;
extern const char lbl_1_data_15EA0[];

extern void* lbl_1_bss_4A268;
extern void* lbl_1_bss_5D550;
extern void* lbl_1_bss_44288;

void fn_1_17D24(f32* q, f32* v);
void fn_1_17E3C(f32* out, f32* q, f32* v);
void* fn_1_13A638(void* self, void* a, void* b, void* c, void* d, void* e);
s32 fn_1_13B048(void* list, void* item);
f32 fn_1_13A70C(void* obj, f32* vec, f32 a, f32 b);
void fn_1_213C60(void* self, s32 kind);
}

struct TblEntry {
    u8 pad00[8];
    const char* name; // 0x08
    f32 ax, ay, az;   // 0x0C, 0x10, 0x14: rotation axis
    f32 angle;        // 0x18
    f32 pos[3];       // 0x1C
    f32 size[3];      // 0x28
};

struct TblList {
    u8 pad00[8];
    s32 count;        // 0x08
    u8 pad0C[4];
    TblEntry** items; // 0x10
};

struct TblMgr {
    u8 pad00[8];
    TblList* list; // 0x08
};

struct Emit {
    void* p0;        // 0x00
    void* obj;       // 0x04
    f32 scale;       // 0x08
    s32 kind;        // 0x0C
    f32 clamp;       // 0x10
    char name[0x20]; // 0x14
};

extern "C" {
Emit* fn_1_107D98(Emit* self, void* p4, void* table, s32 row, void* list) {
    char buf[0x20];
    f32 q[8]; // quaternion: w at [0], axis at [4..6]
    f32 out[4];
    f32 pts[4][3]; // P0, P1, P2, centre
    f32 size[3];
    f32 pos[3];
    f32 v70[3], v60[3], v50[3];

    self->p0 = p4;
    self->obj = 0;
    fn_1_179B38(table, row, 0, self->name, 0x20);
    self->scale = lbl_1_rodata_15E88 / fn_1_1798B0(table, row, 1);
    fn_1_179B38(table, row, 2, buf, 0x20);
    if (strcmp(buf, lbl_1_data_15EA0) == 0) {
        self->kind = 0;
    } else if (strcmp(buf, lbl_1_data_15EA0 + 4) == 0) {
        self->kind = 1;
    } else if (strcmp(buf, lbl_1_data_15EA0 + 0xC) == 0) {
        self->kind = 2;
    } else if (strcmp(buf, lbl_1_data_15EA0 + 0x14) == 0) {
        self->kind = 3;
    } else {
        self->kind = 0;
    }

    TblMgr* mgr = (TblMgr*)lbl_1_bss_4A268;
    if (mgr == 0) {
        return self;
    }
    TblList* lst = mgr->list;
    s32 count = lst->count;
    for (s32 i = 0; i < count; i++) {
        TblEntry* e = lst->items[i];
        if (strcmp(self->name, e->name) != 0) {
            continue;
        }
        f32 c90 = lbl_1_rodata_15E90;
        pos[0] = e->pos[0];
        pos[1] = e->pos[1];
        pos[2] = e->pos[2];
        size[0] = e->size[0];
        size[1] = e->size[1];
        size[2] = e->size[2];

        f32 half = lbl_1_rodata_15E8C * e->angle;
        f32 w = (f32)cos(half);
        f32 s = (f32)sin(half);
        q[0] = w;
        q[4] = e->ax * s;
        q[5] = e->ay * s;
        q[6] = e->az * s;

        fn_1_17E3C(out, q, size);
        pos[0] -= lbl_1_rodata_15E8C * out[0];
        pos[1] -= lbl_1_rodata_15E8C * out[1];
        pos[2] -= lbl_1_rodata_15E8C * out[2];

        v70[0] = size[0]; v70[1] = c90; v70[2] = c90;
        v60[0] = c90; v60[1] = size[1]; v60[2] = c90;
        v50[0] = c90; v50[1] = c90; v50[2] = size[2];
        fn_1_17D24(q, v70);
        fn_1_17D24(q, v60);
        fn_1_17D24(q, v50);

        for (s32 k = 0; k < 3; k++) {
            pts[0][k] = pos[k] + v50[k];
            pts[1][k] = pos[k] + v60[k];
            pts[2][k] = pos[k] + v70[k];
            pts[3][k] = pos[k];
        }
        self->obj = fn_1_13A638(self->p0, pts[3], pts[2], pts[1], pts[0], 0);
        fn_1_13B048(list, self->obj);
        return self;
    }
    return self;
}

void fn_1_108188(Emit* self, f32* vec) {
    f32 tmp[3] = {vec[0], vec[1], vec[2]};
    f32 r = fn_1_13A70C(self->obj, tmp, vec[1], vec[0]);
    f32 v = r * self->scale;

    // clamp to [C1, C0]: m = min(v, C0), then C1 if m <= C1, C0 if v >= C0
    f32 c0 = lbl_1_rodata_15E88;
    f32 c1 = lbl_1_rodata_15E90;
    f32 m = v < c0 ? v : c0;
    if (m <= c1) {
        v = c1;
    } else if (v >= c0) {
        v = c0;
    }
    self->clamp = v;

    if (!(r >= lbl_1_rodata_15E94) && lbl_1_bss_44288 != (void*)self) {
        fn_1_213C60(*(void**)((u8*)lbl_1_bss_5D550 + 0x10), self->kind);
        lbl_1_bss_44288 = self;
    }
}
}
