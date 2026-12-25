// main_rel unit .text 0xA9D30-0xA9D74
// Trigger of the "smashnearbycrates" event action (constructor fn_1_A9BC8).

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct EvtArg {
    u8 on;  // 0x00
};

struct SmashAction {
    void* vtable;
    void* owner;  // 0x04
    f32 pos[3];   // 0x08
    f32 radius;   // 0x14
};

extern "C" {
extern void* lbl_1_bss_967C;
void fn_1_2B6F4(void* self, const f32* pos, f32 radius);

s32 fn_1_A9D30(SmashAction* self, EvtArg* arg) {
    if (arg->on) {
        fn_1_2B6F4(lbl_1_bss_967C, self->pos, self->radius);
    }
    return 1;
}
}
