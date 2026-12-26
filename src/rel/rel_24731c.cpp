// REL unit .text 0x24731C..0x24736C: when the +0xEC byte is
// clear and arg1 is nonzero, calls fn_1_2481AC on the
// +0x154 word and sets the byte; returns the +0x150 word.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
s32 fn_1_24731C(void* arg0, u32 arg1);
void fn_1_2481AC(void* arg0, void* arg1);
}

extern "C" s32 fn_1_24731C(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    if (*(u8*)(arg0 + 0xEC) == 0 && arg1 != 0) {
        fn_1_2481AC(*(void**)(arg0 + 0x154), (void*)arg1);
        *(u8*)(arg0 + 0xEC) = 1;
    }
    return *(s32*)(arg0 + 0x150);
}
