// REL unit .text 0x277900..0x2779F8 region:
// fn_1_277900 resizes the 0x18-element list at arg0
// (+4 count, +8 data) to arg1 elements: grow through
// fn_1_279C44 with a fn_1_2779F8 temp (released by
// fn_1_2759A4(tmp,0)), shrink through fn_1_279AB8.
// fn_1_277994 deleting dtor: fn_1_2759A4(arg0,0),
// fn_80006E00(arg0) when the s16 flag is positive.

typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void fn_1_277900(void* arg0, u32 arg1);
void* fn_1_277994(void* arg0, s16 arg1);
void fn_1_2779F8(void* tmp);
void fn_1_279AB8(void* list, void* begin, void* end);
void fn_1_279C44(void* list, void* pos, u32 count, void* tmp);
void fn_1_2759A4(void* handle, int zero);
void fn_80006E00(void* ptr);
}

extern "C" void fn_1_277900(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        char tmp[0x20];
        fn_1_2779F8(tmp);
        fn_1_279C44(arg0_,
                    *(char**)(arg0 + 8) + count * 0x18,
                    arg1 - count, tmp);
        fn_1_2759A4(tmp, 0);
        return;
    }
    if (arg1 < count) {
        char* data = *(char**)(arg0 + 8);
        fn_1_279AB8(arg0_, data + arg1 * 0x18, data + count * 0x18);
    }
}

extern "C" void* fn_1_277994(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        fn_1_2759A4(arg0, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
