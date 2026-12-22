// REL unit .text 0x163A4..0x164F8 (Camera): destructor of the chase camera
// built by BigJumpCamera's constructor, and its parameter-block setter.
//
// Names are local placeholders: only offsets and call targets are from retail.

typedef float f32;
typedef int s32;
typedef unsigned char u8;

struct Vec3 {
    f32 x, y, z;
    void set(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
};

struct Params {
    u8 pad0[8];
    Vec3 offset;            // 0x08
};

struct Camera {
    void* pool;             // 0x000
    const void* vtable;     // 0x004
    s32 unk8;               // 0x008
    Params* params;         // 0x00C
    u8 pad10[0x14];
    Vec3 pos;               // 0x024
    Vec3 unk30;             // 0x030
    u8 pad3C[0x140];
    void* enter[40];        // 0x17C
    void* exit[40];         // 0x21C
};

extern "C" {
extern const void* lbl_1_data_23E8[];
extern const void* lbl_1_data_248C[];
extern s32 lbl_1_data_241C;             // live cameras
extern const f32 lbl_1_rodata_13E28;    // 0.0f
extern const f32 lbl_1_rodata_13E2C;    // 1.0f
void fn_1_13A6D8(void* p);
void fn_80006E00(void* p);
}

static inline void BaseDtor(Camera* self) {
    if (self) self->vtable = lbl_1_data_23E8;
}

extern "C" Camera* fn_1_163A4(Camera* self, short flag) {
    if (self) {
        self->vtable = lbl_1_data_248C;
        for (s32 i = 0; i < 40; i++) {
            if (self->enter[i]) fn_1_13A6D8(self->enter[i]);
            if (self->exit[i]) fn_1_13A6D8(self->exit[i]);
        }
        lbl_1_data_241C--;
        BaseDtor(self);
        if (flag > 0) fn_80006E00(self);
    }
    return self;
}

// Snaps the camera to the new block's offset when there was no block, or when
// the offset changes from one side of the target to the other (y).
extern "C" void fn_1_16460(Camera* self, Params* params) {
    Params* old = self->params;
    self->params = params;
    bool snap;
    if (old) {
        snap = (old->offset.y > lbl_1_rodata_13E28) != (self->params->offset.y > lbl_1_rodata_13E28);
    } else {
        snap = true;
    }
    if (snap) {
        self->pos = self->params->offset;
        self->unk30.set(lbl_1_rodata_13E28, lbl_1_rodata_13E2C, lbl_1_rodata_13E28);
    }
}
