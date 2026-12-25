// REL unit .text 0x23C490..0x23C8C8: fn_1_23C490 constructs the
// component object (allocating the +8/+0xC/+0x10/+0x14/+0x18/+0x1C
// members through fn_1_236D64 with their initialisers, linking
// them through fn_1_2AC118/fn_1_2AA680/fn_1_23A71C);
// fn_1_23C698 tears it down; fn_1_23C72C normalises arg3's
// vector and forwards through fn_1_29117C/fn_1_288404/
// fn_1_27B0C8; fn_1_23C880 forwards through fn_1_2A6B1C/
// fn_1_288524/fn_1_27B13C.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_data_342E0;
extern char lbl_1_data_342E4[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_23C490(void* arg0, s32 arg1, void* arg2);
void* fn_1_23C698(void* arg0, s16 arg1);
void fn_1_23C72C(void* arg0, void* arg1, s32 arg2, void* arg3);
void fn_1_23C880(void* arg0, void* arg1);
void* fn_1_236D64(int size, int align);
void fn_1_236F64(void* p, u32 size, int n);
void* fn_1_2ABEC8(void* obj, void* arg);
void* fn_1_2AA0C4(void* obj, void* arg);
void* fn_1_2A8BA8(void* obj, void* arg);
void* fn_1_293D7C(void* arg0);
void* fn_1_27AF40(void* obj, f32 val);
void* fn_1_2399E8(void* arg0);
void* fn_1_23A598(void* arg0);
void fn_1_2AC118(void* a, void* b);
void fn_1_2AA680(void* a, void* b);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2A6B1C(void* obj, int one);
void fn_1_29117C(void* arg1, s32 arg2, void* vec, f32 f1, f32 f2, f32 f3, f32 f4);
void fn_1_288404(void* obj, void* arg);
void fn_1_27B0C8(void* obj, void* arg);
void fn_1_288524(void* obj, void* arg);
void fn_1_27B13C(void* obj, void* arg);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void* fn_1_23C490(void* arg0_, s32 arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_342E4;
    char* created8 = (char*)fn_1_236D64(0x28, 0xD);
    *(s32*)(created8 + 4) = 0x28;
    if (created8 != 0) {
        created8 = (char*)fn_1_2ABEC8(created8, arg2);
    }
    *(void**)(arg0 + 8) = created8;
    char* createdC;
    if (arg1 == 0) {
        createdC = (char*)fn_1_236D64(0x90, 0xD);
        *(s32*)(createdC + 4) = 0x90;
        if (createdC != 0) {
            createdC = (char*)fn_1_2AA0C4(createdC, *(void**)(arg0 + 8));
        }
        *(void**)(arg0 + 0xC) = createdC;
    } else {
        createdC = (char*)fn_1_236D64(0x90, 0xD);
        *(s32*)(createdC + 4) = 0x90;
        if (createdC != 0) {
            createdC = (char*)fn_1_2A8BA8(createdC, *(void**)(arg0 + 8));
        }
        *(void**)(arg0 + 0xC) = createdC;
    }
    fn_1_2AC118(*(void**)(arg0 + 8), *(void**)(arg0 + 0xC));
    char* created10 = (char*)fn_1_236D64(0xA8, 8);
    *(s32*)(created10 + 4) = 0xA8;
    if (created10 != 0) {
        created10 = (char*)fn_1_293D7C(created10);
    }
    *(void**)(arg0 + 0x10) = created10;
    ((void (**)(void*, void*, void*))*(void**)*(void**)(arg0 + 0xC))[0x1C / 4](
        *(void**)(arg0 + 0xC), *(void**)(arg0 + 0x10), arg2);
    char* created14 = (char*)fn_1_236D64(0x18, 0x13);
    *(s32*)(created14 + 4) = 0x18;
    if (created14 != 0) {
        created14 = (char*)fn_1_27AF40(created14, lbl_1_data_342E0);
    }
    *(void**)(arg0 + 0x14) = created14;
    *(void**)(*(char**)(arg0 + 0xC) + 0x70) = *(void**)(arg0 + 0x14);
    char* created18 = (char*)fn_1_236D64(0x2C, 0x10);
    *(s32*)(created18 + 4) = 0x2C;
    if (created18 != 0) {
        created18 = (char*)fn_1_2399E8(created18);
    }
    *(void**)(arg0 + 0x18) = created18;
    fn_1_2AA680(*(void**)(arg0 + 0xC), *(void**)(arg0 + 0x18));
    char* created1C = (char*)fn_1_236D64(0x14, 0xD);
    *(s32*)(created1C + 4) = 0x14;
    if (created1C != 0) {
        created1C = (char*)fn_1_23A598(created1C);
    }
    *(void**)(arg0 + 0x1C) = created1C;
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 8));
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0xC));
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0x10));
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0x14));
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0x18));
    return arg0_;
}

extern "C" void* fn_1_23C698(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_342E4;
        void* inner = *(void**)(arg0 + 0x1C);
        if (inner != 0) {
            ((void (**)(void*, int))*(void**)inner)[8 / 4](inner, 1);
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xD);
        }
    }
    return arg0_;
}

extern "C" void fn_1_23C72C(void* arg0_, void* arg1, s32 arg2, void* arg3_) {
    char* arg0 = (char*)arg0_;
    char* arg3 = (char*)arg3_;
    char local[0x20] __attribute__((aligned(16)));
    *(f32*)(local + 0) = *(f32*)(arg3 + 0);
    *(f32*)(local + 0x10) = *(f32*)(arg3 + 0x10);
    *(f32*)(local + 0x14) = *(f32*)(arg3 + 0x14);
    *(f32*)(local + 0x18) = *(f32*)(arg3 + 0x18);
    *(f32*)(local + 0x1C) = *(f32*)(arg3 + 0x1C);
    *(f32*)((char*)arg1 + 0x1A0) = 0.0f;
    f32 lenSq = *(f32*)(local + 0x10) * *(f32*)(local + 0x10) +
                *(f32*)(local + 0x14) * *(f32*)(local + 0x14) +
                *(f32*)(local + 0x18) * *(f32*)(local + 0x18) +
                *(f32*)(local + 0) * *(f32*)(local + 0);
    f32 len = lenSq;
    if (lenSq > 0.0f) {
        len = sqrtApprox(lenSq);
    }
    f32 vxScaled = *(f32*)(local + 0) / len;
    *(f32*)(local + 0) = vxScaled;
    f32 inv = 1.0f / len;
    *(f32*)(local + 0x10) = *(f32*)(local + 0x10) * inv;
    *(f32*)(local + 0x14) = *(f32*)(local + 0x14) * inv;
    *(f32*)(local + 0x18) = *(f32*)(local + 0x18) * inv;
    fn_1_29117C(arg1, arg2, local, *(f32*)(local + 0x14), *(f32*)(local + 0x10), inv,
                vxScaled);
    fn_1_288404(*(void**)(arg0 + 0x10), arg1);
    fn_1_27B0C8(*(void**)(arg0 + 0x14), arg1);
}

extern "C" void fn_1_23C880(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_2A6B1C(arg1, 1);
    fn_1_288524(*(void**)(arg0 + 0x10), arg1);
    fn_1_27B13C(*(void**)(arg0 + 0x14), arg1);
}
