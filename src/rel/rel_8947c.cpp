// REL unit .text 0x8947C..0x894E4 (fn_1_8947C): registers self with the manager
// in lbl_1_bss_E78 (fn_1_6DD8, name lbl_1_data_F6BC) and sets self+0x8.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" char lbl_1_data_F6BC[];
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);

extern "C" void fn_1_8947C(char* self, void* arg) {
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_F6BC, arg, 0, 0, 0, 0, 0, 0);
    self[8] = 1;
}
