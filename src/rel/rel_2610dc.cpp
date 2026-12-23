// Only .text 0x2610DC..0x2612A8; the neighbours live in other units.
// REL unit .text 0x2610DC..0x261484: fn_1_2610DC inits
// arg0 (fn_1_239B08, stamp lbl_1_data_35F0C, reciprocal
// floats at +0x1C/+0x20 from lbl_1_rodata_1A3C0, ceil of
// lbl_1_rodata_1A3C8 (twice) differences against
// lbl_1_rodata_1A3D0 at +0x24..+0x30, byte +0x34=1).
// fn_1_2611C8 destructor (stamp chain
// 35F0C/341F0/33EE0/33EC4/33E84, fn_1_2A6B1C,
// fn_1_2321F8 on +8, 3CF0, free for arg1 > 0).
// fn_1_2612A8 expands arg0 bounds from arg2 when the
// computed corner sums exceed +0x1C/+0x20, testing
// entries through fn_1_2929A4 and slot+0x1C.

typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_341F0[];
extern char lbl_1_data_35F0C[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1A3C0;
extern double lbl_1_rodata_1A3C8;
extern float lbl_1_rodata_1A3D0;

typedef void (*Slot3Fn)(void* self, int zero, int one);

extern "C" {
void* fn_1_2610DC(void* arg0, f32 farg0, f32 farg1);
void* fn_1_2611C8(void* arg0, s16 arg1);
void fn_1_2612A8(void* arg0, void* arg1, void* arg2);
void fn_1_239B08(void* self);
double ceil(double x);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_236F64(void* p, void* a, int flag);
s32 fn_1_2AA8D8(void* list);
void* fn_1_2AA8E0(void* list, s32 index);
u8 fn_1_2929A4(void* self, void* pair, s32 flag1, s32 flag2, s32 zero);
}

extern "C" void* fn_1_2610DC(void* arg0_, f32 farg0, f32 farg1) {
    char* arg0 = (char*)arg0_;
    fn_1_239B08(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35F0C;
    *(f32*)(arg0 + 0x1C) = lbl_1_rodata_1A3C0 / farg0;
    *(f32*)(arg0 + 0x20) = lbl_1_rodata_1A3C0 / farg1;
    f32 c1 = (f32)ceil(lbl_1_rodata_1A3C8);
    *(f32*)(arg0 + 0x28) = lbl_1_rodata_1A3D0 - c1;
    *(s32*)(arg0 + 0x24) = (s32)c1;
    f32 c2 = (f32)ceil(lbl_1_rodata_1A3C8);
    *(s32*)(arg0 + 0x2C) = (s32)c2;
    *(f32*)(arg0 + 0x30) = lbl_1_rodata_1A3D0 - c2;
    *(u8*)(arg0 + 0x34) = 1;
    return arg0_;
}

extern "C" void* fn_1_2611C8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35F0C;
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_341F0;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33EE0;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_33EC4;
                    if (arg0 != 0) {
                        *(void**)(arg0 + 0) = lbl_1_data_33E84;
                        fn_1_2A6B1C(arg0_, 1);
                        if (arg0 + 8 != 0) {
                            if (arg0 + 8 != 0) {
                                if (arg0 + 8 != 0) {
                                    fn_1_2321F8(arg0 + 8, 0);
                                }
                            }
                        }
                        if (arg0 != 0) {
                            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void fn_1_2612A8(void* arg0_, void* arg1, void* arg2_);
