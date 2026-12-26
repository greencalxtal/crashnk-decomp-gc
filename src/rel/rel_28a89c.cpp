// REL unit .text 0x28A89C..0x28AC40 region:
// fn_1_28A89C tail-calls fn_1_2881F8(arg0-0x14).
// fn_1_28A8A4 calls fn_1_28EB44(arg0,arg4,arg1,
// arg3,arg4,f1) with retail register passthrough,
// stamps lbl_1_data_36604, stores arg2 at +0x1E0
// and zeroes +0x1E4..+0x1F4.
// fn_1_28A914 deleting dtor (vt 3683C/3663C,
// fn_1_2A6B1C(arg0,1) twice with vt 33E84 between,
// fn_1_2321F8(arg0+8,0), vt 3CF0).
// fn_1_28A9E4 deleting dtor variant: vt 36604,
// per-flag singleton releases through
// fn_1_264330()+fn_1_264468/2649A0/264C68/
// 264F48/2652E0(singleton,*(arg0+0x1E0)) for the
// words at +0x1E4..+0x1F4, then the same vt chain.
// fn_1_28AB44 allocates 0x200, constructs it via
// fn_1_28A8A4(made,arg1,*(arg0+0x1E0),arg0+0x60,
// *(arg0+0x14),*(arg0+0x134)), conditionally calls
// fn_1_28AFDC/28B02C/28B07C/28B0CC/28B11C(made),
// copies through fn_1_28F3D0, and copies
// +0x1D0/+0x58/+0x54.

typedef unsigned char u8;
typedef short s16;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_36604[];
extern char lbl_1_data_3663C[];
extern char lbl_1_data_3683C[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_1_28A89C(void* arg0, s16 arg1);
void* fn_1_28A8A4(void* arg0, void* arg1, void* arg2, void* arg3,
                  void* arg4, f32 farg0);
void* fn_1_28A914(void* arg0, s16 arg1);
void* fn_1_28A9E4(void* arg0, s16 arg1);
void* fn_1_28AB44(void* arg0, void* arg1);

void fn_1_2881F8(void* arg0, s16 arg1);
void fn_1_28EB44(void* arg0, void* size, void* arg1, void* a,
                 void* b, f32 farg0);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* ptr, s32 size, s32 align);
void* fn_1_236D64(s32 size, s32 align);
void* fn_1_264330();
void fn_1_264468(void* singleton, void* arg);
void fn_1_2649A0(void* singleton, void* arg);
void fn_1_264C68(void* singleton, void* arg);
void fn_1_264F48(void* singleton, void* arg);
void fn_1_2652E0(void* singleton, void* arg);
void fn_1_28AFDC(void* obj);
void fn_1_28B02C(void* obj);
void fn_1_28B07C(void* obj);
void fn_1_28B0CC(void* obj);
void fn_1_28B11C(void* obj);
void fn_1_28F3D0(void* dest, void* src);
}

extern "C" void fn_1_28A89C(void* arg0, s16 arg1) {
    fn_1_2881F8((char*)arg0 - 0x14, arg1);
}

extern "C" void* fn_1_28A8A4(void* arg0, void* arg1, void* arg2,
                             void* arg3, void* arg4, f32 farg0) {
    char* obj = (char*)arg0;
    fn_1_28EB44(arg0, arg4, arg1, arg3, arg4, farg0);
    *(void**)obj = lbl_1_data_36604;
    *(void**)(obj + 0x1E0) = arg2;
    *(s32*)(obj + 0x1E8) = 0;
    *(s32*)(obj + 0x1E4) = 0;
    *(s32*)(obj + 0x1EC) = 0;
    *(s32*)(obj + 0x1F0) = 0;
    *(s32*)(obj + 0x1F4) = 0;
    return arg0;
}

extern "C" void* fn_1_28A914(void* arg0, s16 arg1) {
    char* obj = (char*)arg0;
    if (arg0 != 0) {
        *(void**)obj = lbl_1_data_3683C;
        *(void**)obj = lbl_1_data_3663C;
        fn_1_2A6B1C(arg0, 1);
        *(void**)obj = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0, 1);
        fn_1_2321F8(obj + 8, 0);
        *(void**)obj = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32*)(obj + 4), 8);
        }
    }
    return arg0;
}

extern "C" void* fn_1_28A9E4(void* arg0, s16 arg1) {
    char* obj = (char*)arg0;
    if (arg0 != 0) {
        *(void**)obj = lbl_1_data_36604;
        if (*(s32*)(obj + 0x1E4) != 0) {
            fn_1_264468(fn_1_264330(), *(void**)(obj + 0x1E0));
        }
        if (*(s32*)(obj + 0x1E8) != 0) {
            fn_1_2649A0(fn_1_264330(), *(void**)(obj + 0x1E0));
        }
        if (*(s32*)(obj + 0x1EC) != 0) {
            fn_1_264C68(fn_1_264330(), *(void**)(obj + 0x1E0));
        }
        if (*(s32*)(obj + 0x1F0) != 0) {
            fn_1_264F48(fn_1_264330(), *(void**)(obj + 0x1E0));
        }
        if (*(s32*)(obj + 0x1F4) != 0) {
            fn_1_2652E0(fn_1_264330(), *(void**)(obj + 0x1E0));
        }
        *(void**)obj = lbl_1_data_3683C;
        *(void**)obj = lbl_1_data_3663C;
        fn_1_2A6B1C(arg0, 1);
        *(void**)obj = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0, 1);
        fn_1_2321F8(obj + 8, 0);
        *(void**)obj = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32*)(obj + 4), 8);
        }
    }
    return arg0;
}

extern "C" void* fn_1_28AB44(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* made = (char*)fn_1_236D64(0x200, 8);
    *(s32*)(made + 4) = 0x200;
    if (made != 0) {
        fn_1_28A8A4(made, arg1, *(void**)(arg0 + 0x1E0),
                    arg0 + 0x60, *(void**)(arg0 + 0x14),
                    *(f32*)(arg0 + 0x134));
    }
    if (*(s32*)(arg0 + 0x1E4) != 0) {
        fn_1_28AFDC(made);
    }
    if (*(s32*)(arg0 + 0x1E8) != 0) {
        fn_1_28B02C(made);
    }
    if (*(s32*)(arg0 + 0x1EC) != 0) {
        fn_1_28B07C(made);
    }
    if (*(s32*)(arg0 + 0x1F0) != 0) {
        fn_1_28B0CC(made);
    }
    if (*(s32*)(arg0 + 0x1F4) != 0) {
        fn_1_28B11C(made);
    }
    fn_1_28F3D0(made, arg0_);
    *(s32*)(made + 0x1D0) = *(s32*)(arg0 + 0x1D0);
    *(u8*)(made + 0x58) = *(u8*)(arg0 + 0x58);
    *(s32*)(made + 0x54) = *(s32*)(arg0 + 0x54);
    return made;
}
