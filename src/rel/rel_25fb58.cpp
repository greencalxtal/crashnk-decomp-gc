// REL unit .text 0x25FB58..0x25FD00: builds a local
// bundle (fn_80007024 arrays at +0/+0x88, float pairs
// from lbl_1_rodata_1A1C8/lbl_1_rodata_1A1CC overwritten
// by arg0+0x24/+0x28 and arg0+0xB0..+0xC4 fields,
// fn_1_2592E8 transfers), then calls slot +0x34 on
// *(arg0+0x14) or creates a 0xC0 object via
// fn_1_259004/fn_1_236D64/fn_1_29BD34, and tears the
// first array down with fn_80006FAC.

typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_1A1C8;
extern float lbl_1_rodata_1A1CC;

typedef void (*Slot34Fn)(void* self, void* arg);

extern "C" {
void fn_1_25FB58(void* arg0, void* arg1);
void fn_80007024(void* ptr, void (*ctor)(void*), void (*dtor)(void*),
                 unsigned int size, unsigned int count);
void fn_1_25FD60(void* p);
void fn_1_25FD64(void* p);
void fn_1_25FDA8(void* p);
void fn_1_2A02F0(void* self);
void fn_1_2592E8(void* dst, void* src);
void fn_1_259004(void* self, s32* out);
void* fn_1_236D64(int size, int align);
void fn_1_29BD34(void* made, void* arg1, void* bundle, s32 v6, s32 v7);
void fn_80006FAC(void* ptr, void (*dtor)(void*), unsigned int size,
                 unsigned int count);
}

extern "C" void fn_1_25FB58(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char local[0xC0] __attribute__((aligned(16)));
    char* base = local;
    fn_80007024(base, fn_1_25FDA8, fn_1_25FD64, 0x40, 2);
    fn_80007024(base + 0x88, fn_1_25FD60, 0, 8, 3);
    *(f32*)(base + 0x80) = lbl_1_rodata_1A1C8;
    *(f32*)(base + 0x84) = lbl_1_rodata_1A1C8;
    fn_1_2A02F0(base);
    fn_1_2A02F0(base + 0x40);
    *(f32*)(base + 0x88) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x8C) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x90) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x94) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x98) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x9C) = lbl_1_rodata_1A1CC;
    *(f32*)(base + 0x84) = *(f32*)(arg0 + 0x24);
    *(f32*)(base + 0x80) = *(f32*)(arg0 + 0x28);
    fn_1_2592E8(base, arg0 + 0x30);
    fn_1_2592E8(base + 0x40, arg0 + 0x70);
    *(f32*)(base + 0x88) = *(f32*)(arg0 + 0xB0);
    *(f32*)(base + 0x8C) = *(f32*)(arg0 + 0xB4);
    *(f32*)(base + 0x90) = *(f32*)(arg0 + 0xB8);
    *(f32*)(base + 0x94) = *(f32*)(arg0 + 0xBC);
    *(f32*)(base + 0x98) = *(f32*)(arg0 + 0xC0);
    *(f32*)(base + 0x9C) = *(f32*)(arg0 + 0xC4);
    void* temp = *(void**)(arg0 + 0x14);
    if (temp != 0) {
        ((Slot34Fn*)(*(char**)temp))[13](temp, base);
    } else {
        s32 pair[2];
        fn_1_259004(arg0_, pair);
        char* made = (char*)fn_1_236D64(0xC0, 0);
        *(s32*)(made + 4) = 0xC0;
        void* var = made;
        if (var != 0) {
            fn_1_29BD34(made, arg1, base, pair[0], pair[1]);
        }
        *(void**)(arg0 + 0x14) = var;
    }
    fn_80006FAC(base, fn_1_25FD64, 0x40, 2);
}
