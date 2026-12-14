// REL unit .text 0x25FA8C..0x25FB50: constructor.
// Calls fn_1_258D58(self,arg1,arg2,6), stamps
// lbl_1_data_35C20, array-constructs at +0x30
// (fn_1_25FB54, size 0x40, count 2) and +0xB0
// (fn_1_25FB50, size 8, count 3) through
// fn_80007024, initializes both halves with
// fn_1_2F1758, then stores the alternating
// lbl_1_data_35B90/lbl_1_data_35B94 floats at
// +0xB0..+0xC4. Returns self.

typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35C20[];
extern float lbl_1_data_35B90;
extern float lbl_1_data_35B94;

extern "C" {
void* fn_1_25FA8C(void* self, void* arg1, void* arg2);
void fn_1_258D58(void* self, void* a, void* b, s32 n);
void fn_80007024(void* ptr, void (*ctor)(void*), void (*dtor)(void*),
                 unsigned int size, unsigned int count);
void fn_1_25FB50(void* p);
void fn_1_25FB54(void* p);
void fn_1_2F1758(void* self);
}

extern "C" void* fn_1_25FA8C(void* self_, void* arg1, void* arg2) {
    char* self = (char*)self_;
    fn_1_258D58(self_, arg1, arg2, 6);
    *(void**)(self + 0) = lbl_1_data_35C20;
    fn_80007024(self + 0x30, fn_1_25FB54, 0, 0x40, 2);
    fn_80007024(self + 0xB0, fn_1_25FB50, 0, 8, 3);
    fn_1_2F1758(self + 0x30);
    fn_1_2F1758(self + 0x70);
    *(f32*)(self + 0xB0) = lbl_1_data_35B90;
    *(f32*)(self + 0xB4) = lbl_1_data_35B94;
    *(f32*)(self + 0xB8) = lbl_1_data_35B90;
    *(f32*)(self + 0xBC) = lbl_1_data_35B94;
    *(f32*)(self + 0xC0) = lbl_1_data_35B90;
    *(f32*)(self + 0xC4) = lbl_1_data_35B94;
    return self_;
}
