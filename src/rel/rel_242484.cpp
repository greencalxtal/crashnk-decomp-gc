// REL unit .text 0x242484..0x242508: frees the +8 word,
// then the +0 word, through fn_1_236D24; frees the object
// through fn_1_236F64(arg0, 0x10, 0xD) when arg1 > 0.

typedef signed short s16;

extern "C" {
void* fn_1_242484(void* arg0, s16 arg1);
void fn_1_236D24(void* p);
void fn_1_236F64(void* arg0, void* sizeWord, int align);
}

extern "C" void* fn_1_242484(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        if ((arg0 + 8) != 0 && *(void**)(arg0 + 8) != 0) {
            fn_1_236D24(*(void**)(arg0 + 8));
        }
        if (arg0_ != 0 && *(void**)(arg0 + 0) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, (void*)0x10, 0xD);
        }
    }
    return arg0_;
}
