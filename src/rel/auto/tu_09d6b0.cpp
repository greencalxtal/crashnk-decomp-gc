// REL unit .text 0x9D6B0..0x9D73C (Kart physics).
// fn_1_9D6B0: constructor. Runs fn_1_9AA24, sets the vtable lbl_1_data_FE10,
// clears the flag at +0xA0, stores the vector (0, 1, 0) at +0x70..+0x78, and
// calls fn_1_2921D8 on obj->+0x94 with 0x1000. Retail stores f31 at +0x7C, which
// this function never sets (a caller-saved leftover, uninitialised read);
// 0.0f is used here, as in fn_1_9C6C8.
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef float f32;

extern "C" {
extern char lbl_1_data_FE10;
void fn_1_9AA24(void* self, void* a, void* b, void* c);
void fn_1_2921D8(void* t, int v);
}

extern "C" void* fn_1_9D6B0(void* self, void* a, void* b, void* c) {
    fn_1_9AA24(self, a, b, c);
    *(void**)self = &lbl_1_data_FE10;
    *(u8*)((u8*)self + 0xA0) = 0;
    f32* v = (f32*)((u8*)self + 0x70);
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    void* obj = *(void**)((u8*)self + 0x2C);
    fn_1_2921D8(*(void**)((u8*)obj + 0x94), 0x1000);
    return self;
}
