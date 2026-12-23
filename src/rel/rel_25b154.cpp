// REL unit .text 0x25B154..0x25B260: constructor.
// Calls fn_1_239B08(self), stamps lbl_1_data_359B4,
// zeroes +0x2C..+0x40, stores lbl_1_rodata_19F00 at
// +0x44, (s32)(f32)ceil(lbl_1_rodata_19F08) at +0x48 and
// lbl_1_rodata_19F10 minus it at +0x4C, lbl_1_rodata_19F14
// at +0x50, repeats the ceil pair at +0x54/+0x58, sets
// byte +0x5C to 1 and copies four floats from
// lbl_1_data_358E8 to +0x1C..+0x28.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_359B4[];
extern float lbl_1_data_358E8[];
extern float lbl_1_rodata_19F00;
extern double lbl_1_rodata_19F08;
extern float lbl_1_rodata_19F10;
extern float lbl_1_rodata_19F14;

extern "C" {
void fn_1_25B154(void* self);
void fn_1_239B08(void* self);
double ceil(double x);
}

extern "C" void fn_1_25B154(void* self_) {
    char* self = (char*)self_;
    fn_1_239B08(self_);
    *(void**)(self + 0) = lbl_1_data_359B4;
    *(void**)(self + 0x2C) = 0;
    *(void**)(self + 0x30) = 0;
    *(void**)(self + 0x34) = 0;
    *(void**)(self + 0x38) = 0;
    *(void**)(self + 0x3C) = 0;
    *(void**)(self + 0x40) = 0;
    *(f32*)(self + 0x44) = lbl_1_rodata_19F00;
    f32 c1 = (f32)ceil(lbl_1_rodata_19F08);
    *(s32*)(self + 0x48) = (s32)c1;
    *(f32*)(self + 0x4C) = lbl_1_rodata_19F10 - c1;
    *(f32*)(self + 0x50) = lbl_1_rodata_19F14;
    f32 c2 = (f32)ceil(lbl_1_rodata_19F08);
    *(s32*)(self + 0x54) = (s32)c2;
    *(f32*)(self + 0x58) = lbl_1_rodata_19F10 - c2;
    *(u8*)(self + 0x5C) = 1;
    *(f32*)(self + 0x1C) = lbl_1_data_358E8[0];
    *(f32*)(self + 0x20) = lbl_1_data_358E8[1];
    *(f32*)(self + 0x24) = lbl_1_data_358E8[2];
    *(f32*)(self + 0x28) = lbl_1_data_358E8[3];
}
