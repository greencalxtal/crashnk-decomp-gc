// main_rel unit .text 0xA9BC8-0xA9CD4
// Constructor of the "smashnearbycrates" event action (fn_1_A9D30 is its
// trigger).

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct SmashAction {
    void* vtable;
    void* owner;  // 0x04
    Vec3 pos;     // 0x08
    f32 radius;   // 0x14
};

extern "C" {
extern void* lbl_1_data_104C4[];  // base vtable
extern void* lbl_1_data_108D0[];  // this class's vtable
f32 fn_1_1798B0(void* reader, s32 row, s32 col);

SmashAction* fn_1_A9BC8(SmashAction* self, void* owner, void* reader, s32 row, s32 col) {
    self->vtable = lbl_1_data_104C4;
    self->vtable = lbl_1_data_108D0;
    self->owner = owner;
    self->pos.x = 0.0f;
    self->pos.y = 0.0f;
    self->pos.z = 0.0f;
    self->radius = 20.0f;
    f32 z = fn_1_1798B0(reader, row, col + 2);
    f32 y = fn_1_1798B0(reader, row, col + 1);
    f32 x = fn_1_1798B0(reader, row, col);
    f32 pos[3];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    self->pos = *(Vec3*)pos;
    self->radius = fn_1_1798B0(reader, row, col + 3);
    return self;
}
}
