// REL unit .text 0x260124..0x260378: fn_1_260124 calls
// fn_1_258D58(self,a,b,7), stamps lbl_1_data_35D80,
// array-constructs at +0x30 (fn_1_25FB54, 0x40, 2) and
// +0xB0 (fn_1_2601AC, 0x18, 3), initializes both halves
// with fn_1_2F1758, returns self. fn_1_2601AC zeroes
// bytes +0/+1 and stores lbl_1_rodata_1A2C0 twice and
// lbl_1_rodata_1A2C4 at +4/+8/+0xC. fn_1_2601DC builds
// a local bundle (arrays, fn_1_2A02F0 inits, float pair
// lbl_1_rodata_1A2C4 at +0xC8/+0xCC), transfers through
// fn_1_29F4AC (arg6 as stack arg), copies out with
// fn_1_259434/fn_1_2593F8 and tears down with
// fn_80006FAC. fn_1_260314 tears down arg0's array via
// fn_80006FAC and frees arg0 for s16 arg1 > 0.

typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern char lbl_1_data_35D80[];
extern float lbl_1_rodata_1A2C0;
extern float lbl_1_rodata_1A2C4;

extern "C" {
void* fn_1_260124(void* self, void* a, void* b);
void fn_1_2601AC(void* self);
void fn_1_2601DC(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5, void* arg6);
void* fn_1_260314(void* arg0, s16 arg1);
void fn_1_258D58(void* self, void* a, void* b, s32 n);
void fn_80007024(void* ptr, void (*ctor)(void*), void (*dtor)(void*),
                 unsigned int size, unsigned int count);
void fn_1_25FB54(void* p);
void fn_1_25FD64(void* p);
void fn_1_25FDA8(void* p);
void fn_1_2603D8(void* p);
void fn_1_2F1758(void* self);
void fn_1_259004(void* self, s32* out);
void fn_1_2A02F0(void* self);
void fn_1_29F4AC(void* bundle, s32 p0, s32 p1, void* a1, void* a2,
                 void* a3, void* a4, void* a5, void* a6);
void fn_1_259434(void* dst, void* src);
void fn_1_2593F8(void* dst, void* src);
void fn_80006FAC(void* ptr, void (*dtor)(void*), unsigned int size,
                 unsigned int count);
void fn_80006E00(void* p);
}

extern "C" void* fn_1_260124(void* self_, void* a, void* b) {
    char* self = (char*)self_;
    fn_1_258D58(self_, a, b, 7);
    *(void**)(self + 0) = lbl_1_data_35D80;
    fn_80007024(self + 0x30, fn_1_25FB54, 0, 0x40, 2);
    fn_80007024(self + 0xB0, fn_1_2601AC, 0, 0x18, 3);
    fn_1_2F1758(self + 0x30);
    fn_1_2F1758(self + 0x70);
    return self_;
}

extern "C" void fn_1_2601AC(void* self_) {
    char* self = (char*)self_;
    *(u8*)(self + 0) = 0;
    *(u8*)(self + 1) = 0;
    *(f32*)(self + 4) = lbl_1_rodata_1A2C0;
    *(f32*)(self + 8) = lbl_1_rodata_1A2C0;
    *(f32*)(self + 0xC) = lbl_1_rodata_1A2C4;
}

extern "C" void fn_1_2601DC(void* arg0_, void* arg1, void* arg2,
                            void* arg3, void* arg4, void* arg5,
                            void* arg6) {
    char* arg0 = (char*)arg0_;
    s32 pair[2];
    fn_1_259004(arg0_, pair);
    char local[0xD0] __attribute__((aligned(16)));
    char* base = local;
    fn_80007024(base, fn_1_25FDA8, fn_1_25FD64, 0x40, 2);
    fn_80007024(base + 0x80, fn_1_2603D8, 0, 0x18, 3);
    fn_1_2A02F0(base);
    fn_1_2A02F0(base + 0x40);
    *(f32*)(base + 0xC8) = lbl_1_rodata_1A2C4;
    *(f32*)(base + 0xCC) = lbl_1_rodata_1A2C4;
    fn_1_29F4AC(base, pair[0], pair[1], arg1, arg2, arg3, arg4, arg5,
                arg6);
    fn_1_259434(arg0 + 0x30, base);
    fn_1_259434(arg0 + 0x70, base + 0x40);
    fn_1_2593F8(arg0 + 0xB0, base + 0x80);
    fn_1_2593F8(arg0 + 0xC8, base + 0x98);
    fn_1_2593F8(arg0 + 0xE0, base + 0xB0);
    fn_80006FAC(base, fn_1_25FD64, 0x40, 2);
}

extern "C" void* fn_1_260314(void* arg0_, s16 arg1) {
    if (arg0_ != 0) {
        if (arg0_ != 0) {
            fn_80006FAC(arg0_, fn_1_25FD64, 0x40, 2);
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
