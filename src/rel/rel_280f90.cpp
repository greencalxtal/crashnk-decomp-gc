// REL unit .text 0x280F90..0x280FB4: copy four floats
// from arg1+0x20..0x2C to arg0+0..0xC.

typedef float f32;
extern "C" void fn_1_280F90(char* arg0, char* arg1) {
    f32 b = *(f32*)(arg1 + 0x24);
    f32 a = *(f32*)(arg1 + 0x20);
    *(f32*)arg0 = a;
    f32 c = *(f32*)(arg1 + 0x28);
    *(f32*)(arg0 + 4) = b;
    f32 d = *(f32*)(arg1 + 0x2C);
    *(f32*)(arg0 + 8) = c;
    *(f32*)(arg0 + 0xC) = d;
}
