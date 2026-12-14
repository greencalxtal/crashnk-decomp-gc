// REL unit .text 0x262238..0x262398: fn_1_262238 lazily
// runs fn_1_262278 when byte +0x184 is zero, then tail
// calls fn_1_26265C. fn_1_262278 runs fn_1_2622C4 and
// fn_1_2627F8 over the sub-objects at +0x1B8/+0x34 and
// sets bytes +0x184/+0x185. fn_1_2622C4 calls
// fn_1_2636B8(arg1, *(arg2+4)) then transforms each
// *(arg2+8) element (fmadds triple with arg0 floats
// +0x190/+0x194/+0x198) into 12-byte records at
// *(arg1+8) with the element pointer at +8.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
void* fn_1_262238(void* arg0);
void fn_1_262278(void* arg0);
void fn_1_2622C4(void* arg0, void* arg1, void* arg2);
void* fn_1_2627F8(void* arg0, void* arg1);
void* fn_1_26265C(void* arg0);
void fn_1_2636B8(void* arg0, s32 index);
}

extern "C" void* fn_1_262238(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(u8*)(arg0 + 0x184) == 0) {
        fn_1_262278(arg0_);
    }
    return fn_1_26265C(arg0_);
}

extern "C" void fn_1_262278(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2622C4(arg0_, arg0 + 0x1B8, arg0 + 0x34);
    fn_1_2627F8(arg0_, arg0 + 0x1B8);
    *(u8*)(arg0 + 0x184) = 1;
    *(u8*)(arg0 + 0x185) = 1;
}

extern "C" void fn_1_2622C4(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    fn_1_2636B8(arg1_, *(s32*)(arg2 + 4));
    void** src = *(void***)(arg2 + 8);
    void** end = src + *(s32*)(arg2 + 4);
    char* dst = *(char**)(arg1 + 8);
    while (src != end) {
        char* obj = (char*)*src;
        *(f32*)(dst + 0) = *(f32*)(obj + 0x24) * *(f32*)(arg0 + 0x194) +
                            *(f32*)(obj + 0x20) * *(f32*)(arg0 + 0x190) +
                            *(f32*)(obj + 0x28) * *(f32*)(arg0 + 0x198);
        *(f32*)(dst + 4) = *(f32*)(obj + 0x34) * *(f32*)(arg0 + 0x194) +
                            *(f32*)(obj + 0x30) * *(f32*)(arg0 + 0x190) +
                            *(f32*)(obj + 0x38) * *(f32*)(arg0 + 0x198);
        *(void**)(dst + 8) = *src;
        src++;
        dst += 0xC;
    }
}
