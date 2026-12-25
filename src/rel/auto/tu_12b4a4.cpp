// main_rel unit .text 0x12B4A4-0x12B4D4
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" void fn_1_127AAC(void* self, u8 flag);

extern "C" void fn_1_12B4A4(void* self, u8 flag) {
    if (*((u8*)self + 0x54) != flag) {
        fn_1_127AAC(self, flag);
    }
}
