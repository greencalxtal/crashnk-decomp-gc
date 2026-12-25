// main_rel unit .text 0xA9498-0xA954C
// Triggered action: show a model after `limit` triggers. Names are local
// placeholders; only offsets and call targets are verified.

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct EvtArg {
    u8 on;  // 0x00
};

struct CountAction {
    void* vtable;
    void* owner;  // 0x04
    void* model;  // 0x08
    s32 limit;    // 0x0C
    s32 count;    // 0x10
};

extern "C" {
extern void* lbl_1_bss_60E68;
void fn_1_23188C(void* a, void* model);
void fn_1_2319E4(void* self, void* model);

s32 fn_1_A9498(CountAction* self, EvtArg* arg) {
    if (arg->on) {
        self->count++;
        if (self->count >= self->limit) {
            fn_1_23188C(lbl_1_bss_60E68, self->model);
        }
    }
    return 1;
}

void fn_1_A94F4(CountAction* self) {
    self->count = 0;
    fn_1_23188C(lbl_1_bss_60E68, self->model);
    fn_1_2319E4(lbl_1_bss_60E68, self->model);
}
}
