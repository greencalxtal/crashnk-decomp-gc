// main_rel unit .text 0xA7D50-0xA8570

#include "rel/evt_a6560.h"

#include "fake_tgmath.h"

struct RefNode {
    u32 unk0;
    u32 refs;       // 0x04
};

extern "C" void fn_800590E4(RefNode* node);

static inline void release(RefNode* node) {
    if (node != 0) {
        node->refs--;
        if ((node->refs & 0x7FFFFF) == 0) {
            fn_800590E4(node);
        }
    }
}

struct Ref {
    RefNode* node;
    Ref(RefNode* n) : node(n) {
        if (node != 0) {
            node->refs++;
        }
    }
    ~Ref() { release(node); }
};

struct Vec3 { f32 x, y, z; };
struct Vec4 { f32 x, y, z, w; };
struct Mtx44 { Vec4 row[4]; };

struct Target {
    u8 pad0[0x10];
    Vec3 position;  // 0x10
};

struct TetherAction : Action {
    f32 unk8;       // 0x08
    f32 unkC;       // 0x0C
    f32 unk10;      // 0x10
    s32 unk14;      // 0x14
    s32 unk18;      // 0x18
    f32 unk1C;      // 0x1C
    Ref ref;        // 0x20
    Ent* target;    // 0x24
    u32 time;       // 0x28
};

struct Clock {
    u8 pad0[0xC];
    u32 now;
};
struct ClockOwner {
    u32 unk0;
    Clock* clock;
};
struct Scene {
    u8 pad0[0x60];
    void* world;
};
struct Global80242144 {
    u8 pad0[8];
    s32 unk8;
};

extern "C" void* lbl_1_data_10710[];
extern "C" f32 lbl_1_rodata_14F44;
extern "C" f32 lbl_1_rodata_14F48;
extern "C" f32 lbl_1_rodata_14F4C;
extern "C" f32 lbl_1_rodata_14F50;
extern "C" f32 lbl_1_rodata_14F54;
extern "C" Ids13 lbl_1_rodata_14F10;
extern "C" char* lbl_1_bss_2B3D4;
extern "C" ClockOwner* lbl_1_bss_84C0;
extern "C" Scene* lbl_1_bss_730;
extern "C" void* lbl_802408D8;
extern "C" Global80242144* lbl_80242144;
extern "C" s32 fn_1_AAAC0(char* self, char* name);
extern "C" void* fn_1_AAB3C(char* self, s32 index);
extern "C" void* fn_1_6C3DC(void* list, s32 index);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" RefNode* fn_80130544(void* world);
extern "C" void fn_80112E94(void* obj, RefNode* node);
extern "C" void fn_800A6E3C(Mtx44* dst, const void* src);
extern "C" void fn_1_94390(Kart* kart, void* callback, void* user, f32 x, f32 y, f32 z);
extern "C" void fn_1_574A4(Ent* ent, s32 value);
extern "C" void fn_1_A82E4(TetherAction* self, Vec4* out, f32 w);

extern "C" TetherAction* fn_1_A7D50(TetherAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    char name[0x100];
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10710;
    self->allocator = allocator;
    self->unk8 = lbl_1_rodata_14F44;
    self->unkC = lbl_1_rodata_14F48;
    self->unk10 = lbl_1_rodata_14F4C;
    self->unk14 = -1;
    self->unk18 = 0;
    self->unk1C = lbl_1_rodata_14F50;
    self->ref.node = 0;
    if (self->ref.node != 0) {
        self->ref.node->refs++;
    }
    self->target = 0;
    self->time = 0;
    if (!fn_1_179E94(src, line, column)) {
        self->unk8 = fn_1_1798B0(src, line, column);
    }
    if (!fn_1_179E94(src, line, column + 1)) {
        self->unkC = fn_1_1798B0(src, line, column + 1);
    }
    if (!fn_1_179E94(src, line, column + 2)) {
        self->unk10 = fn_1_1798B0(src, line, column + 2);
    }
    fn_1_179B38(src, line, column + 3, name, 0x100);
    self->unk14 = fn_1_AAAC0(lbl_1_bss_2B3D4, name);
    if (self->unk14 == -1) {
        return self;
    }
    self->unk18 = fn_1_179E94(src, line, column + 4) ? 0 : fn_1_179780(src, line, column + 4);
    if (!fn_1_179E94(src, line, column + 5)) {
        self->unk1C = fn_1_1798B0(src, line, column + 5);
    }
    return self;
}

extern "C" TetherAction* fn_1_A7F58(TetherAction* self, short flags) {
    if (self != 0) {
        self->vtbl = lbl_1_data_10710;
        release(self->ref.node);
        self->ref.node = 0;
        self->ref.~Ref();
        if (self != 0) {
            self->vtbl = lbl_1_data_104C4;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_A8024(TetherAction* self, Event* event) {
    if (event->entered) {
        u32 now = lbl_1_bss_84C0->clock->now;
        if (now - self->time <= (u32)(lbl_1_rodata_14F54 * self->unk8)) {
            return 1;
        }
        if (!beginHit(event->kart->ent->effects, lbl_1_rodata_14F10)) {
            return 1;
        }
        self->time = now;
        self->target = event->kart->ent;
        fn_1_94390(event->kart, (void*)fn_1_A82E4, self, self->unk10, self->unk8, lbl_1_rodata_14F50);
        fn_1_574A4(self->target, (s32)(lbl_1_rodata_14F54 * self->unkC));
    }
    return 1;
}

extern "C" void fn_1_A8218(TetherAction* self) {
    if (self->unk14 != -1) {
        void* obj = fn_1_6C3DC(fn_1_AAB3C(lbl_1_bss_2B3D4, self->unk14), self->unk18);
        if (!(obj != 0 && fn_8005A5AC(obj, lbl_802408D8))) {
            obj = 0;
        }
        void* world = lbl_1_bss_730->world;
        release(self->ref.node);
        self->ref.node = fn_80130544(world);
        fn_80112E94(obj, self->ref.node);
    }
}

// Path callback of fn_1_94390. The two early-return paths store f1 (the first
// float argument, w) into out->w, as retail does. The main path stores a value
// retail computes in f31 that is not reproduced here; out->w is left alone.
extern "C" void fn_1_A82E4(TetherAction* self, Vec4* out, f32 w) {
    if (self->ref.node == 0) {
        out->x = lbl_1_rodata_14F50;
        out->y = lbl_1_rodata_14F50;
        out->z = lbl_1_rodata_14F50;
        out->w = w;
        return;
    }
    if (self->target == 0) {
        out->x = lbl_1_rodata_14F50;
        out->y = lbl_1_rodata_14F50;
        out->z = lbl_1_rodata_14F50;
        out->w = w;
        return;
    }
    Mtx44 local;
    Mtx44 m;
    fn_800A6E3C(&local, (u8*)self->ref.node + lbl_80242144->unk8);
    fn_800A6E3C(&m, &local);
    out->x = m.row[3].x;
    out->y = m.row[3].y;
    out->z = m.row[3].z;
    Vec3 target = ((Target*)self->target)->position;
    f32 dx = target.x - out->x;
    f32 dy = target.y - out->y;
    f32 dz = target.z - out->z;
    f32 dist = dx * dx + dy * dy + dz * dz;
    if (dist > lbl_1_rodata_14F50) {
        dist = sqrtf(dist);
    }
    if (dist <= self->unk1C) {
        fn_1_574A4(self->target, 0);
    }
}

extern "C" void fn_1_A8554(TetherAction* self, Ent* ent) {
    if (self->target == ent) {
        self->target = 0;
        self->time = 0;
    }
}
