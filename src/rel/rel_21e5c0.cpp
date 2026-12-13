// REL unit .text 0x21E5C0..0x21E788: clamp the segment count at
// arg1+0x20 to 1 (warning once), allocate the position array through
// fn_1_220F5C/fn_1_22110C, seed the three floats from arg1, then
// build each segment with fn_800AE710.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern float lbl_1_rodata_178A0;
extern u8 lbl_1_bss_5E598;
extern u8 lbl_1_bss_5E599;
extern char lbl_1_data_31BD8[];
extern char lbl_1_data_31C28[];

extern "C" {
int fn_80064508(const char* msg);
int fn_80064468(const char* msg);
void fn_1_220F5C(void* list, s32 count, u32 elem, void* out1, void* out2);
void fn_1_22110C(void* obj, s32 a, s32 b, f32 v);
void fn_800AE710(void* dst, void* src, void* base, f32 t);
}

extern "C" s32 fn_1_21E5C0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (*(s32*)(arg1 + 0x20) != 1) {
        if (lbl_1_bss_5E598 == 0) {
            int r = fn_80064508(lbl_1_data_31BD8);
            if (r != 1 && r == 2) {
                lbl_1_bss_5E598 = 1;
            }
        }
        *(s32*)(arg1 + 0x20) = 1;
    }
    *(s32*)(arg0 + 0x10) = *(s32*)(arg1 + 0x20);
    if (*(void**)(arg0 + 0x14) == 0) {
        if (lbl_1_bss_5E599 == 0) {
            int r = fn_80064468(lbl_1_data_31C28);
            if (r != 1 && r == 2) {
                lbl_1_bss_5E599 = 1;
            }
        }
        return 0;
    }
    *(s32*)(arg0 + 0x34) = *(s32*)(arg1 + 0x24);
    fn_1_220F5C(*(void**)(arg0 + 0x34), (*(s32*)(arg0 + 0x10) + 1) * 2, 2, arg0 + 0x38, arg0 + 0x3C);
    fn_1_22110C(*(void**)(arg0 + 0x40), *(s32*)(arg1 + 0x34), *(s32*)(arg1 + 0x38), lbl_1_rodata_178A0);
    s32 i = 0;
    s32 off = 0;
    char* seg40 = *(char**)(arg0 + 0x40);
    *(f32*)(seg40 + 0x18) = *(f32*)(arg1 + 0x28);
    *(f32*)(seg40 + 0x24) = *(f32*)(arg1 + 0x2C);
    *(f32*)(seg40 + 0x28) = *(f32*)(arg1 + 0x30);
    for (;;) {
        s32 count = *(s32*)(arg0 + 0x10);
        if (i > count) {
            break;
        }
        fn_800AE710(arg0 + off + 0x14, arg1_, arg1 + 0x10, (f32)i / (f32)count);
        i++;
        off += 0x10;
    }
    *(s32*)(arg0 + 0xC) = 1;
    return 1;
}
