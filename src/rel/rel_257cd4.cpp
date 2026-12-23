// REL unit .text 0x257CD4..0x257E14: float transform over
// the +0/+0x10/+0x14/+0x18 fields of arg2 (negated middle
// fields) and arg1 into arg0, with the 0.5f factor from
// lbl_1_rodata_19C28. Expression shape from the retail asm.

typedef float f32;

extern float lbl_1_rodata_19C28;

extern "C" {
void fn_1_257CD4(void* out, void* b, void* a, f32 ambient);
}

extern "C" void fn_1_257CD4(void* out_, void* b_, void* a_, f32 ambient) {
    char* out = (char*)out_;
    char* b = (char*)b_;
    char* a = (char*)a_;
    f32 a1 = *(f32*)(a + 0x10);
    f32 a0 = *(f32*)(a + 0);
    f32 na1 = -a1;
    f32 a2 = *(f32*)(a + 0x14);
    f32 a3 = *(f32*)(a + 0x18);
    f32 b3 = *(f32*)(b + 0x18);
    f32 na2 = -a2;
    f32 b1 = *(f32*)(b + 0x10);
    f32 b0 = *(f32*)(b + 0);
    f32 b2 = *(f32*)(b + 0x14);
    f32 t5 = (b3 + b1) * (na1 - a2);
    f32 t6 = (b0 + b2) * (a0 + a3);
    f32 t7 = (b0 - b2) * (a0 - a3);
    f32 t8 = t7 + (t5 + t6);
    f32 t26 = lbl_1_rodata_19C28 * ((b3 - b1) * (na1 + a2) + t8);
    *(f32*)(out + 0) = ((b3 - b2) * (na2 + a3) + t26) - t5;
    *(f32*)(out + 0x10) = ((b0 + b1) * (a0 - a1) + t26) - t8;
    *(f32*)(out + 0x14) = ((b0 - b1) * (na2 - a3) + t26) - t7;
    *(f32*)(out + 0x18) = ((a0 + a1) * (b3 + b2) + t26) - t6;
    *(f32*)(out + 0x1C) = ambient;
}
