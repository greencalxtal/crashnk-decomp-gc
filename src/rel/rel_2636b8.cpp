// REL unit .text 0x2636B8..0x263718: array index adjust
// over 12-byte elements at *(arg0+8), count at +4.
// arg1 > count: fn_1_263EA8(arg0, arr+count*12,
// arg1-count, &tmp, arr); arg1 < count:
// fn_1_263CE8(arg0, arr+arg1*12, arr+count*12, arr).

typedef signed int s32;

extern "C" {
void fn_1_2636B8(void* arg0, s32 arg1);
void fn_1_263EA8(void* arg0, void* a, s32 n, void* tmp, void* arr);
void fn_1_263CE8(void* arg0, void* a, void* b, void* arr);
}

extern "C" void fn_1_2636B8(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 count = *(s32*)(arg0 + 4);
    if ((unsigned int)arg1 > (unsigned int)count) {
        char tmp[12];
        fn_1_263EA8(arg0_, *(char**)(arg0 + 8) + count * 12,
                    arg1 - count, tmp, *(void**)(arg0 + 8));
    } else if ((unsigned int)arg1 < (unsigned int)count) {
        fn_1_263CE8(arg0_, *(char**)(arg0 + 8) + arg1 * 12,
                    *(char**)(arg0 + 8) + count * 12,
                    *(void**)(arg0 + 8));
    }
}
