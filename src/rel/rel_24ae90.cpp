// REL unit .text 0x24AE90..0x24B074: marker parse fragment.
// Reads TRANSLATION (fn_1_255C2C) and ROTATION
// (fn_1_255B18 quat, fn_1_2F2114 to 3x3), stores the 3x3
// plus translation into arg0+0x100.., then consumes
// END_MARKER.

typedef unsigned int u32;
typedef float f32;

extern char lbl_1_rodata_18BD8[];
extern char lbl_1_rodata_18BE4[];
extern char lbl_1_rodata_18BF0[];

extern "C" {
void fn_1_24AE90(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void fn_1_2528AC(void* str, int n);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255B18(void* a, void* quat);
void fn_1_2F2114(void* out, void* quat);
}

extern "C" void fn_1_24AE90(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_18BD8, 0);
    fn_1_25585C(arg1, buf28);
    fn_1_2528AC(buf28, -1);
    f32 pos[4];
    fn_1_255C2C(arg1, pos);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_18BE4, 0);
    fn_1_25585C(arg1, buf1C);
    fn_1_2528AC(buf1C, -1);
    f32 quat[4];
    fn_1_255B18(arg1, quat);
    f32 mat[9];
    fn_1_2F2114(mat, quat);
    *(f32*)(arg0 + 0x100) = mat[0];
    *(f32*)(arg0 + 0x104) = mat[1];
    *(f32*)(arg0 + 0x108) = mat[2];
    *(f32*)(arg0 + 0x10C) = mat[3];
    *(f32*)(arg0 + 0x110) = mat[4];
    *(f32*)(arg0 + 0x114) = mat[5];
    *(f32*)(arg0 + 0x118) = mat[6];
    *(f32*)(arg0 + 0x11C) = mat[7];
    *(f32*)(arg0 + 0x120) = mat[8];
    *(f32*)(arg0 + 0x124) = pos[0];
    *(f32*)(arg0 + 0x128) = pos[1];
    *(f32*)(arg0 + 0x12C) = pos[2];
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_18BF0, 0);
    fn_1_25585C(arg1, buf10);
    fn_1_2528AC(buf10, -1);
}
