// REL unit .text 0x25274C..0x252764: returns whether the
// +4 words of arg0 and arg1 are equal.

typedef unsigned int u32;
typedef signed int s32;

extern "C" {
s32 fn_1_25274C(void* arg0, void* arg1);
}

extern "C" s32 fn_1_25274C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    return *(u32*)(arg0 + 4) == *(u32*)(arg1 + 4) ? 1 : 0;
}
