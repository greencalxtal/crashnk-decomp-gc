// main_rel unit .text 0xA9AF0-0xA9B44
// Trigger of the "resettimer" event action (constructor fn_1_A99F8).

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

struct Level {
    char pad[0x18];
    void* sequences;  // 0x18
};

extern "C" {
extern Level* lbl_1_bss_23338;
void* fn_1_A3FDC(void* list, s32 index);
void fn_1_A433C(void* sequence);

s32 fn_1_A9AF0(ResetTimerAction* self) {
    if (self->index == -1) return 1;
    void* sequence = fn_1_A3FDC(lbl_1_bss_23338->sequences, self->index);
    if (sequence != 0) {
        fn_1_A433C(sequence);
    }
    return 1;
}
}
