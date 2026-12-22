// REL unit .text 0xE477C..0xE4A50 (HUD, tail of auto/tu_0e4400):
// fn_1_E477C switches the HUD state byte and passes the new child (or null) to
// the node under +0x550; fn_1_E4854 is the HUD constructor.

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct Owner {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // vtable +0x1C
};

struct RefObj {
    u8 pad00[4];
    s32 count;  // 0x4
};

struct Holder {
    u8 pad00[0x14];
    void* node;  // 0x14
};

struct Globals {
    u8 pad00[0x70];
    void* pool;  // 0x70
};

struct Hud {
    Owner* owner;  // 0x000
    s32 f04;
    s32 f08;
    u8 pad0C[4];
    RefObj* f10;
    u8 pad14[0x320];
    s32 f334;
    void* f338;
    u8 f33C[0x68];
    u8 f3A4[0xF0];
    s32 f494;
    s32 f498;
    s32 f49C;
    u8 state;  // 0x4A0, not set by the constructor
    u8 pad4A1[3];
    s32 f4A4;
    u8 pad4A8[0xA8];
    Holder* f550;
    void* f554;
    s32 f558;
    s32 f55C;
    s32 f560;
    s32 f564;
    s32 f568;
    s32 f56C;
    s32 f570;
};

extern "C" {
extern void* lbl_1_bss_4A4EC;
extern void* lbl_1_bss_3B46C;
extern Globals* lbl_1_bss_730;
extern f32 lbl_1_rodata_15978;

u8 fn_8005A5AC(void* obj, void* type);
void fn_800590E4(void* obj);
RefObj* fn_80145498(void* pool);
void fn_80144990(RefObj* obj, s32 a, s32 b, s32 c, f32* v);
void fn_1_198818(void* node, void* child);
void* fn_1_E9448(void* mem, Owner* owner);
void* fn_1_13545C(void* mem, Owner* owner);
void fn_1_E3838(Hud* self);
void* memset(void* dst, int value, u32 size);
}

static inline void* asType(void* obj) {
    if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_4A4EC) != 0) {
        return obj;
    }
    return 0;
}

static inline void setChild(Holder* holder, void* child) {
    fn_1_198818(asType(holder->node), child);
}

extern "C" void fn_1_E477C(Hud* self, u8 state) {
    if (state == self->state) {
        return;
    }
    if (state != 0) {
        setChild(self->f550, self->f554);
    } else {
        setChild(self->f550, 0);
    }
    self->state = state;
}

extern "C" Hud* fn_1_E4854(Hud* self, Owner* owner) {
    self->owner = owner;
    self->f10 = 0;
    self->f494 = 0;
    self->f498 = 0;
    self->f550 = 0;
    self->f554 = 0;
    self->f558 = 0;
    self->f55C = 0;
    self->f560 = 0;
    self->f564 = 0;
    self->f568 = 0;
    self->f56C = 0;
    self->f570 = 0;

    if (lbl_1_bss_3B46C == 0) {
        void* p = owner->alloc(0x468);
        if (p != 0) {
            p = fn_1_E9448(p, owner);
        }
        lbl_1_bss_3B46C = p;
    }

    f32 v[4];
    f32 zero = lbl_1_rodata_15978;
    v[0] = zero;
    v[1] = zero;
    v[2] = zero;
    v[3] = zero;

    void* pool = lbl_1_bss_730->pool;
    RefObj* old = self->f10;
    if (old != 0) {
        old->count--;
        if ((old->count & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    self->f10 = fn_80145498(pool);
    fn_80144990(self->f10, 0, 0, 0, v);
    fn_80144990(self->f10, 1, 0, 0, v);
    fn_80144990(self->f10, 0, 1, 0, v);
    fn_80144990(self->f10, 1, 1, 0, v);
    fn_80144990(self->f10, 0, 0, 1, v);

    Owner* o = self->owner;
    void* p = o->alloc(0x1A4);
    if (p != 0) {
        p = fn_1_13545C(p, o);
    }
    self->f338 = p;
    self->f334 = 0;
    self->f4A4 = 0;
    fn_1_E3838(self);
    self->f49C = 0;
    self->f04 = 0;
    self->f08 = 0;
    memset(self->f33C, 0, sizeof(self->f33C));
    memset(self->f3A4, 0, sizeof(self->f3A4));
    return self;
}
