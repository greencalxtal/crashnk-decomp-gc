// REL unit .text 0x246E88..0x246FD8 region (through
// fn_1_246FD8): fn_1_246E88 serializes the FastConstraintSolver
// action (BEGIN_ACTION/FastConstraintSolver pair,
// fn_1_242DE4 RB_COLLECTION block, DEACTIVATION_THRESHOLD
// float via fn_1_25AC40, END_ACTION); fn_1_246FD8 parses it
// (alloc 0x2C via fn_1_25A228, register, fn_1_242EA0,
// DEACTIVATION_THRESHOLD gated >=0x53C into fn_1_25AC18).
// Arguments checked against the retail registers
// (return-chained fn_1_2561E8 self).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_186A4;
extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_185F0[];
extern char lbl_1_rodata_18698[];
extern char lbl_1_rodata_18658[];
extern char lbl_1_rodata_18670[];
extern char lbl_1_rodata_18680[];

extern "C" {
void fn_1_246E88(void* arg0, void* arg1);
void fn_1_246FD8(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_242DE4(void* arg0, void* arg1, s32 depth);
f32 fn_1_25AC40(void* obj);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_25A228(void* arg0);
void fn_1_23A71C(void* list, void* obj);
void fn_1_242EA0(void* arg0, void* arg1);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void fn_1_25AC18(void* obj, f32 val);
}

extern "C" void fn_1_246E88(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf2C[3];
    u32 buf20[3];
    fn_1_252930(buf2C, lbl_1_rodata_18670, 0);
    fn_1_252930(buf20, lbl_1_rodata_18658, 0);
    void* p = fn_1_2561E8(arg1, buf2C);
    p = fn_1_2561E8(p, buf20);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf20, -1);
    fn_1_2528AC(buf2C, -1);
    fn_1_256A7C(arg1, 0);
    s32 temp_r5 = *(s32*)((char*)arg1 + 0x78);
    *(s32*)((char*)arg1 + 0x78) = temp_r5 + 1;
    fn_1_242DE4(arg0_, arg1, temp_r5);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_18680, 0);
    f32 temp_f31 = fn_1_25AC40(*(void**)(arg0 + 0x104));
    p = fn_1_2561E8(arg1, buf14);
    fn_1_256BC8(p, temp_f31);
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18698, 1);
    fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_246FD8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    f32 sp8 = lbl_1_rodata_186A4;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    char* made = (char*)fn_1_236D64(0x2C, 0x11);
    *(s32*)(made + 4) = 0x2C;
    void* res = made;
    if (made != 0) {
        res = fn_1_25A228(made);
    }
    *(void**)(arg0 + 0x104) = res;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0x104));
    fn_1_242EA0(arg0_, arg1);
    if (*(s32*)((char*)arg1 + 8) >= 0x53C) {
        u32 buf18[3];
        fn_1_252930(buf18, lbl_1_rodata_18680, 0);
        fn_1_25585C(arg1, buf18);
        fn_1_2528AC(buf18, -1);
        fn_1_255EA8(arg1, &sp8);
        fn_1_25AC18(*(void**)(arg0 + 0x104), sp8);
    }
    u32 bufC[3];
    fn_1_252930(bufC, lbl_1_rodata_18698, 0);
    fn_1_25585C(arg1, bufC);
    fn_1_2528AC(bufC, -1);
}
