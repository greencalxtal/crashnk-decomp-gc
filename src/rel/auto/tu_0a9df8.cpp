// main_rel unit .text 0xA9DF8-0xA9E94
// Constructor of the enable/disable blaster event action (fn_1_A9EF0 is its
// trigger).

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct BlasterAction {
    void* vtable;
    void* owner;  // 0x04
    s32 index;    // 0x08
    s32 enable;   // 0x0C
};

extern "C" {
extern void* lbl_1_data_104C4[];  // base vtable
extern void* lbl_1_data_108F8[];  // this class's vtable
u8 fn_1_179E94(void* reader, s32 row, s32 col);
s32 fn_1_179780(void* reader, s32 row, s32 col);

BlasterAction* fn_1_A9DF8(BlasterAction* self, void* owner, void* reader, s32 row, s32 col, u8 enable) {
    self->vtable = lbl_1_data_104C4;
    self->vtable = lbl_1_data_108F8;
    self->owner = owner;
    self->index = 0;
    self->enable = enable;
    if (!fn_1_179E94(reader, row, col)) {
        self->index = fn_1_179780(reader, row, col) - 1;
    }
    return self;
}
}
