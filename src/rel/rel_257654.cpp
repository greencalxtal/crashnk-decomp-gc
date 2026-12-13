// REL unit .text 0x257654..0x25778C: float transform over
// the +0/+0x10/+0x14/+0x18 fields of arg1/arg2 into arg0
// (same offsets, +0x1C from the float argument), with the
// 0.5f factor from lbl_1_rodata_19BF8. Expression shape
// from the retail asm (register-live intermediates).

typedef float f32;

extern float lbl_1_rodata_19BF8;

extern "C" {
void fn_1_257654(void* out, void* a, void* b, f32 ambient);
}

extern "C" void fn_1_257654(void* out_, void* a_, void* b_, f32 ambient) {
    char* out = (char*)out_;
    char* a = (char*)a_;
    char* b = (char*)b_;
    f32 a3 = *(f32*)(a + 0x18);
    f32 a1 = *(f32*)(a + 0x10);
    f32 a0 = *(f32*)(a + 0);
    f32 a2 = *(f32*)(a + 0x14);
    f32 b1 = *(f32*)(b + 0x10);
    f32 b2 = *(f32*)(b + 0x14);
    f32 b0 = *(f32*)(b + 0);
    f32 b3 = *(f32*)(b + 0x18);
    f32 t28 = (a3 + a1) * (b1 + b2);
    f32 t4 = (a0 + a2) * (b0 - b3);
    f32 t27 = (a0 - a2) * (b0 + b3);
    f32 t26 = t27 + (t28 + t4);
    f32 t10 = lbl_1_rodata_19BF8 * ((a3 - a1) * (b2 - b3) + t26);
    *(f32*)(out + 0) = ((a3 - a2) * (b2 - b3) + t10) - t28;
    *(f32*)(out + 0x10) = ((a0 + a1) * (b0 + b1) + t10) - t26;
    *(f32*)(out + 0x14) = ((a0 - a1) * (b2 + b3) + t10) - t27;
    *(f32*)(out + 0x18) = ((b0 - b1) * (a3 + a2) + t10) - t4;
    *(f32*)(out + 0x1C) = ambient;
}
