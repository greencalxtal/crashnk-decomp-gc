// REL unit .text 0x23C364..0x23C424: vector erase-range over
// 16-byte elements (vec4s): copies [arg2, end) down to arg1
// (forward, ctr-counted), runs the empty spin loop retail
// keeps, adjusts the count at +4 and returns arg1.

typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" {
void* fn_1_23C364(void* arg0, void* arg1, void* arg2);
}

extern "C" void* fn_1_23C364(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (arg1 == arg2) {
        return arg1_;
    }
    char* end = *(char**)(arg0 + 8) + *(s32*)(arg0 + 4) * 0x10;
    s32 n = (s32)(end - arg2) / 16;
    if (n != 0) {
        char* src = arg2;
        char* dst = arg1;
        u32 ctr = (u32)((end + 0xF - src) >> 4);
        if (src < end) {
            do {
                *(f32*)(dst + 0) = *(f32*)(src + 0);
                *(f32*)(dst + 4) = *(f32*)(src + 4);
                *(f32*)(dst + 8) = *(f32*)(src + 8);
                *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
                src += 0x10;
                dst += 0x10;
                ctr--;
            } while (ctr != 0);
        }
    }
    {
        char* spin = arg1 + n * 0x10;
        u32 ctr2 = (u32)((end + 0xF - spin) >> 4);
        if (spin < end) {
            do {
                ctr2--;
            } while (ctr2 != 0);
        }
    }
    *(s32*)(arg0 + 4) = *(s32*)(arg0 + 4) - (s32)(arg2 - arg1) / 16;
    return arg1_;
}
