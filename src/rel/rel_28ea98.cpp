// REL unit .text 0x28EA98..0x28EB14: transform arg1
// by the matrix at arg0+0xA0 (fn_1_2F1DAC), return
// (out0*arg0[0x1E0] + out1*arg0[0x1E4] +
//  out2*arg0[0x1E8] < arg0[0x1F0]) as 0/1 (mfcr bit).

typedef unsigned int u32;
typedef float f32;

extern "C" {
u32 fn_1_28EA98(void* arg0, void* arg1);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
}

extern "C" u32 fn_1_28EA98(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    f32 out[4];
    f32 dot;
    fn_1_2F1DAC(out, arg0 + 0xA0, arg1);
    dot = out[0] * *(f32*)(arg0 + 0x1E0) +
          out[1] * *(f32*)(arg0 + 0x1E4);
    dot = out[2] * *(f32*)(arg0 + 0x1E8) + dot;
    return dot < *(f32*)(arg0 + 0x1F0);
}
