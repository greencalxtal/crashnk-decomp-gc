// main_rel unit .text 0xFE214-0xFE2A8: HUD element destructor (FE214).
// Re-points the vptr at +4 to the base class table, drops the reference on
// the shared resource at +0x5C (freed when the low 23 bits reach zero), resets
// the widget through fn_1_EFC8C and frees the block when flag > 0.

typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" char lbl_1_data_15134[];

extern "C" void fn_1_EFC8C(void* self, s32 flag);
extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);

extern "C" void fn_1_FE214(void* self, s32 flag) {
    char* s = (char*)self;
    if (s == 0) {
        return;
    }
    *(void**)(s + 4) = (void*)lbl_1_data_15134;
    if (s + 0x5C != 0) {
        char* res = *(char**)(s + 0x5C);
        if (res != 0) {
            s32* rc = (s32*)(res + 4);
            *rc -= 1;
            if ((*rc & 0x7FFFFF) == 0) {
                fn_800590E4(res);
            }
        }
    }
    fn_1_EFC8C(self, 0);
    if ((s16)flag > 0) {
        fn_80006E00(self);
    }
}
