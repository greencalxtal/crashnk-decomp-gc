// REL unit .text 0x277200..0x277318 region:
// fn_1_277200 resizes the 0x34-element list at arg0
// (+4 count, +8 data) to arg1 elements: grow through
// fn_1_2794AC with a fn_1_277318 temp, release the
// temp handle at tmp+0x24 through fn_1_2759A4(tmp+0x24,0),
// shrink through fn_1_2792E0(list,begin,end).
// fn_1_2772A4 deleting dtor: fn_1_2759A4(arg0+0x24,0),
// fn_80006E00(arg0) when the s16 flag is positive.

typedef short s16;
typedef unsigned int u32;

extern "C" {
void fn_1_277200(void* arg0, u32 arg1);
void* fn_1_2772A4(void* arg0, s16 arg1);
void fn_1_277318(void* tmp);
void fn_1_2792E0(void* list, void* begin, void* end);
void fn_1_2794AC(void* list, void* pos, u32 count, void* tmp);
void fn_1_2759A4(void* handle, int zero);
void fn_80006E00(void* ptr);
}

extern "C" void fn_1_277200(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        char tmp[0x40];
        fn_1_277318(tmp);
        fn_1_2794AC(arg0_,
                    *(char**)(arg0 + 8) + count * 0x34,
                    arg1 - count, tmp);
        fn_1_2759A4(tmp + 0x24, 0);
        return;
    }
    if (arg1 < count) {
        char* data = *(char**)(arg0 + 8);
        fn_1_2792E0(arg0_, data + arg1 * 0x34,
                    data + count * 0x34);
    }
}

extern "C" void* fn_1_2772A4(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        fn_1_2759A4((char*)arg0 + 0x24, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
