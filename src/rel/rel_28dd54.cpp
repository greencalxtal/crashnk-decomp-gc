// REL unit .text 0x28DD54..0x28DE88: allocate
// 0x1F0, build the local float table from
// lbl_1_bss_68BC0 (floats 0,1,2,4,5,6,8,9,10) and
// lbl_1_bss_68C50 (floats 0,1,2), call
// fn_1_28EB44(made,0x100,arg1,local,
// &lbl_1_rodata_1AEE8,&lbl_1_bss_68C50,
// &lbl_1_bss_68BC0, rodata/BSS float args),
// stamp lbl_1_data_366E8, copy *(arg0+0x1E0) to
// made+0x1E0, zero made+0x1E4 byte, and copy
// +0x1D0/+0x58/+0x54 from arg0. Returns made.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_366E8[];
extern float lbl_1_rodata_1AEE8[];
extern float lbl_1_bss_68BC0[];
extern float lbl_1_bss_68C50[];

extern "C" {
void* fn_1_28DD54(void* arg0, void* arg1);
void* fn_1_236D64(s32 size, s32 align);
void fn_1_28EB44(void* arg0, s32 size, void* arg1, f32* local,
                 void* a, void* b, void* c, f32 f1, f32 f2,
                 f32 f3, f32 f4, f32 f5, f32 f6, f32 f7,
                 f32 f8, f32 f9, f32 f10, f32 f11);
}

extern "C" void* fn_1_28DD54(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* made = (char*)fn_1_236D64(0x1F0, 8);
    *(s32*)(made + 4) = 0x1F0;
    if (made != 0) {
        f32 local[12];
        s32 saved1E0 = *(s32*)(arg0 + 0x1E0);
        f32* bc0 = lbl_1_bss_68BC0;
        f32* c50 = lbl_1_bss_68C50;
        local[0] = bc0[0];
        local[1] = bc0[1];
        local[2] = bc0[2];
        local[3] = bc0[4];
        local[4] = bc0[5];
        local[5] = bc0[6];
        local[6] = bc0[8];
        local[7] = bc0[9];
        local[8] = bc0[10];
        local[9] = c50[0];
        local[10] = c50[1];
        local[11] = c50[2];
        fn_1_28EB44(made, 0x100, arg1, local,
                    lbl_1_rodata_1AEE8, lbl_1_bss_68C50,
                    lbl_1_bss_68BC0, lbl_1_rodata_1AEE8[0],
                    c50[1], c50[0], bc0[10], bc0[9], bc0[8],
                    bc0[6], bc0[5], bc0[4], bc0[2], bc0[1]);
        *(void**)made = lbl_1_data_366E8;
        *(s32*)(made + 0x1E0) = saved1E0;
        *(u8*)(made + 0x1E4) = 0;
    }
    *(s32*)(made + 0x1D0) = *(s32*)(arg0 + 0x1D0);
    *(u8*)(made + 0x58) = *(u8*)(arg0 + 0x58);
    *(s32*)(made + 0x54) = *(s32*)(arg0 + 0x54);
    return made;
}
