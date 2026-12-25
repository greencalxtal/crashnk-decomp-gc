// main_rel unit .text 0xA9EF0-0xA9F40
// Trigger of the enable/disable blaster event action (constructor fn_1_A9DF8).

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct EvtArg {
    u8 on;  // 0x00
};

struct BlasterAction {
    void* vtable;
    void* owner;  // 0x04
    s32 index;    // 0x08
    s32 enable;   // 0x0C
};

extern "C" {
extern void* lbl_1_bss_23338;
void fn_1_A17E4(void* self, s32 idx, u8 val);

s32 fn_1_A9EF0(BlasterAction* self, EvtArg* arg) {
    if (arg->on) {
        fn_1_A17E4(lbl_1_bss_23338, self->index, self->enable != 0);
    }
    return 1;
}
}
