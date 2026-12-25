// main_rel unit .text 0xA99F8-0xA9A94
// Constructor of the "resettimer" event action (fn_1_A9AF0 is its trigger).

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct ResetTimerAction {
    void* vtable;
    void* owner;  // 0x04
    s32 index;    // 0x08 (-1: none)
};

extern "C" {
extern void* lbl_1_data_104C4[];  // base vtable
extern void* lbl_1_data_108A8[];  // this class's vtable
u8 fn_1_179E94(void* reader, s32 row, s32 col);
s32 fn_1_179780(void* reader, s32 row, s32 col);

ResetTimerAction* fn_1_A99F8(ResetTimerAction* self, void* owner, void* reader, s32 row, s32 col) {
    self->vtable = lbl_1_data_104C4;
    self->vtable = lbl_1_data_108A8;
    self->owner = owner;
    self->index = -1;
    if (!fn_1_179E94(reader, row, col)) {
        self->index = fn_1_179780(reader, row, col);
        self->index--;
    }
    return self;
}
}
