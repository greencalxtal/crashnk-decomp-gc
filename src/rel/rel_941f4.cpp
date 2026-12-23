// main_rel unit .text 0x941F4-0x94C10: kart physics state helpers.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
#include "dolphin/types.h"

struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
};

struct Info {
    char pad0[0x30];
    f32 x30, y34, z38;
    char pad3c[0x1B0 - 0x3C];
    f32 f1B0;
};

struct Body {
    char pad0[0x20];
    Vec4 up;  // +0x20
    char pad30[0x40 - 0x30];
    f32 vx, vy, vz; // +0x40
    char pad4c[0x94 - 0x4C];
    Info* info; // +0x94
};

struct Handle {
    Body* body;
};

// Object with its vtable pointer at +4.
struct Listener {
    void* x0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34(s32 a);
    virtual void v38();
    virtual void v3C(Vec4* a, Vec4* b);
};

struct Table {
    s32 x0;
    s32 x4;
    s32 count;
    s32 xC;
    void** items;
};

struct List {
    s32 x0;
    s32 x4;
    Table* table;
};

struct Kart {
    char pad0[0x2C];
    Handle* handle; // +0x2C
    char pad30[0x38 - 0x30];
    Listener* listener; // +0x38
    char pad3c[0xA8 - 0x3C];
    List* listA8;
    List* listAC;
    char padb0[0xE0 - 0xB0];
    f32 fE0;
    char pade4[0x140 - 0xE4];
    f32 f140;
    s32 f144;
    char pad148[4];
    f32 f14C;
    char pad150[0x274 - 0x150];
    f32 f274;
    char pad278[0x390 - 0x278];
    f32 f390;
    char pad394[0x3E0 - 0x394];
    s32 state; // +0x3E0
    char pad3e4[0x402 - 0x3E4];
    u8 f402;
    char pad403[0x428 - 0x403];
    u8 f428;
    char pad429[0x434 - 0x429];
    f32 f434;
    char pad438[0x450 - 0x438];
    u8 f450;
    u8 f451;
    char pad452[0x464 - 0x452];
    s32 f464;
    s32 f468;
    s32 f46C;
    char pad470[0x480 - 0x470];
    f32 f480;
    f32 f484;
    f32 f488;
    u8 f48C;
    char pad48d[0x49C - 0x48D];
    f32 f49C;
    s32 f4A0;
    char pad4a4[0x4AC - 0x4A4];
    f32 f4AC;
    char pad4b0[0x4C8 - 0x4B0];
    f32 f4C8;
    char pad4cc[4];
    s32 f4D0;
    f32 f4D4;
    u8 f4D8;
    char pad4d9[0x4E0 - 0x4D9];
    f32 f4E0;
    char pad4e4[0x4EC - 0x4E4];
    f32 f4EC;
    u8 f4F0;
    char pad4f1[0x520 - 0x4F1];
    f32 f520;
    f32 f524;
    char pad528[4];
    f32 f52C;
    f32 f530;
    f32 f534;
    f32 f538;
    s32 f53C;
    s32 f540;
    f32 f544;

    bool charging() const { return state == 6 || state == 5; }
};

extern "C" const f32 lbl_1_rodata_14AD0; // 0.0f
extern "C" const f32 lbl_1_rodata_14AD4; // -1.0f
extern "C" const f32 lbl_1_rodata_14AF8; // 1.0f
extern "C" const f32 lbl_1_rodata_14B08; // 0.1f
extern "C" const f32 lbl_1_rodata_14B10; // 2.0f
extern "C" const f32 lbl_1_rodata_14B38; // 2.75f
extern "C" void* lbl_1_bss_4A10C[];
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_B130;
extern "C" Vec4 lbl_1_bss_68C50;

extern "C" void fn_1_2319B8(void* a, Body* body);
extern "C" void fn_1_2E9D8(Body* body, Vec4* impulse);
extern "C" u8 fn_1_37860(void* s, s32 kind, Body* body, Vec4* outA, Vec4* outB);
extern "C" void fn_1_37C78(Body* body, Vec4* v);
extern "C" void fn_1_8B78C(Body* body, Vec4* v);
extern "C" void fn_1_8C68C(Kart* self, s32 state, void* arg);
extern "C" void fn_1_8C9C8(Kart* self, s32 state, s32 arg);
extern "C" void fn_1_92038(Kart* self, s32 idx, f32 t);
// Defined with one parameter in rel_94c10; retail still loads r4/r5 here.
extern "C" void fn_1_94C10(Body* body, Vec4* a, Vec4* b);
extern "C" s32 fn_1_196FB0(void* obj, Vec3* pos);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);

static inline void* dynCast(void* obj, void* meta) {
    if (obj && fn_8005A5AC(obj, meta)) {
        return obj;
    }
    return 0;
}

static inline void resetTimers(Kart* self) {
    self->f4C8 = lbl_1_rodata_14AD4;
    self->f4D4 = lbl_1_rodata_14B10 * self->f274;
    self->f4D8 = 0;
    if (self->listener) {
        self->listener->v34(0);
    }
    self->f4D0 = 0;
}

extern "C" s32 fn_1_941F4(Kart* self, f32 margin) {
    if (!self->charging()) {
        return 0;
    }
    f32 v = self->f4AC;
    f32 a = v < 0.0f ? -v : v;
    if (a <= self->f14C - margin) {
        return 0;
    }
    if (self->state == 6 && v < 0.0f) {
        return 1;
    }
    if (self->state == 5 && v > 0.0f) {
        return 1;
    }
    return 0;
}

extern "C" f32 fn_1_942A4(Kart* self) {
    if (self->charging()) {
        if (self->f4A0 >= self->f144 || self->f49C > self->f140) {
            return lbl_1_rodata_14AD0;
        }
        return self->f49C / self->f140;
    }
    if (self->state == 1 || self->state == 13) {
        return self->f4E0;
    }
    return lbl_1_rodata_14AD0;
}

extern "C" f32 fn_1_94320(Kart* self) {
    if (self->charging()) {
        if (self->f4A0 < self->f144 && self->f49C <= self->f140) {
            return self->f49C;
        }
    } else if (self->state == 1 || self->state == 13) {
        return self->f4E0;
    }
    return lbl_1_rodata_14AD0;
}

extern "C" void fn_1_94390(Kart* self, s32 a, s32 b, f32 x, f32 y, f32 z) {
    self->f530 = lbl_1_rodata_14AD0;
    self->f534 = z;
    self->f538 = y;
    self->f53C = a;
    self->f540 = b;
    self->f544 = x;
    fn_1_8C9C8(self, 12, 0);
}

extern "C" void fn_1_943D8(Kart* self, f32 t) {
    self->f52C = t;
    fn_1_2319B8(lbl_1_bss_60E68, self->handle->body);
    fn_1_8C9C8(self, 11, 0);
}

extern "C" void fn_1_9442C(Kart* self, f32 a, f32 b) {
    self->f520 = a;
    self->f524 = b + self->fE0;
    fn_1_8C9C8(self, 10, 0);
    resetTimers(self);
    self->f480 = lbl_1_rodata_14AD0;
    self->f484 = lbl_1_rodata_14AD0;
    self->f48C = 0;
    self->f488 = lbl_1_rodata_14AD0;
    self->f4EC = lbl_1_rodata_14AD0;
    self->f4F0 = 1;
}

extern "C" void fn_1_944E4(Kart* self, u8 full) {
    if (full) {
        resetTimers(self);
        fn_1_8C9C8(self, 14, 0);
    } else {
        fn_1_8C9C8(self, 1, 0);
    }
}

extern "C" void fn_1_94584(Kart* self, s32 index) {
    if (self->listA8 == 0) {
        return;
    }
    if (index == -1) {
        self->f464 = -1;
        self->f468 = -1;
        self->f46C = -1;
        return;
    }
    self->f464 = index;
    Info* info = self->handle->body->info;
    Vec3 pos(info->x30, info->y34, info->z38);
    void* obj = dynCast(self->listA8->table->items[self->f464], lbl_1_bss_4A10C[0]);
    self->f468 = fn_1_196FB0(obj, &pos);
    self->f46C = -1;
    if (self->listAC) {
        Table* table = self->listAC->table;
        if (table->count > self->f464) {
            void* other = dynCast(table->items[self->f464], lbl_1_bss_4A10C[0]);
            if (other) {
                self->f46C = fn_1_196FB0(other, &pos);
            }
        }
    }
}

extern "C" void fn_1_946F4(Kart* self) {
    if (self->state == 8) {
        fn_1_8C9C8(self, 2, 0);
    }
    resetTimers(self);
}

#pragma dont_inline on
extern "C" void fn_1_94784(Kart* self, u32 kind) {
    switch (kind) {
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 14:
        fn_1_9442C(self, lbl_1_rodata_14B38, self->f390);
        break;
    case 6:
        fn_1_8C68C(self, 7, 0);
        break;
    }
}
#pragma dont_inline reset

extern "C" void fn_1_947E0(Kart* self, s32 kind) {
    switch (kind) {
    case 3:
    case 5:
    case 6:
        fn_1_8C68C(self, 7, 0);
        break;
    case 4:
        break;
    }
}

extern "C" void fn_1_94828(Kart* self, s32 kind, u8 alt, u8 withArg) {
    switch (kind) {
    case 1:
        if (alt) {
            fn_1_92038(self, 10, lbl_1_rodata_14AF8);
        } else {
            fn_1_92038(self, 9, lbl_1_rodata_14AF8);
        }
        break;
    case 3:
        if (withArg) {
            fn_1_8C68C(self, 7, (char*)self + 0x1BC);
        } else {
            fn_1_8C68C(self, 7, 0);
        }
        break;
    case 10:
        fn_1_8C68C(self, 7, 0);
        break;
    }
}

extern "C" void fn_1_948CC(Kart* self, f32 speed) {
    if (self->f428) {
        Body* body = self->handle->body;
        f32 dot = body->up.x * body->vx + body->up.y * body->vy + body->up.z * body->vz;
        f32 cur = 0.0f;
        if (cur > dot) {
        } else {
            cur = dot;
        }
        f32 delta = speed - cur;
        if (delta > 0.0f) {
            Vec4 impulse = body->up;
            f32 s = delta * self->handle->body->info->f1B0;
            impulse.x *= s;
            impulse.y *= s;
            impulse.z *= s;
            fn_1_2E9D8(self->handle->body, &impulse);
        }
    } else {
        Body* body = self->handle->body;
        f32 cur = 0.0f;
        if (cur > body->vz) {
        } else {
            cur = body->vz;
        }
        f32 delta = speed - cur;
        if (delta > 0.0f) {
            Vec4 impulse;
            f32 z = delta * body->info->f1B0;
            impulse.x = 0.0f;
            impulse.y = 0.0f;
            impulse.z = z;
            fn_1_2E9D8(self->handle->body, &impulse);
        }
    }
}

extern "C" void fn_1_94A14(Kart* self) {
    self->f450 = 1;
    self->f451 = 1;
    self->f434 = lbl_1_rodata_14B08;
    {
        Vec4 v = lbl_1_bss_68C50;
        fn_1_37C78(self->handle->body, &v);
    }
    {
        Vec4 v = lbl_1_bss_68C50;
        fn_1_8B78C(self->handle->body, &v);
    }
    resetTimers(self);
    fn_1_8C9C8(self, 2, 0);
}

extern "C" void fn_1_94B3C(Kart* self, s32 kind) {
    Vec4 b;
    Vec4 a;
    if (fn_1_37860(lbl_1_bss_B130, kind, self->handle->body, &a, &b)) {
        fn_1_94C10(self->handle->body, &a, &b);
        Vec4 v = lbl_1_bss_68C50;
        fn_1_8B78C(self->handle->body, &v);
        self->f402 = 0;
        if (self->listener) {
            self->listener->v3C(&a, &b);
        }
    }
}
