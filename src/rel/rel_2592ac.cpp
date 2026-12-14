// REL unit .text 0x2592AC..0x259498: fn_1_2592AC and
// fn_1_2593F8 copy bytes +0/+1 and floats
// +4/+8/+0xC/+0x10/+0x14 from arg1 to arg0.
// fn_1_259434 copies floats at +0/+4/+8/+0x10/+0x14/
// +0x18/+0x1C/+0x20/+0x24/+0x28/+0x2C/+0x30/+0x34/+0x38.
// fn_1_2592E8 builds four local float quads from arg1
// fields (fourth element left uninitialized in retail,
// copied into the passed quads) and calls
// fn_1_2A028C(arg0, q4, q3, q2, q1).

typedef unsigned char u8;
typedef float f32;

extern "C" {
void fn_1_2592AC(void* dst, void* src);
void fn_1_2592E8(void* dst, void* src);
void fn_1_2593F8(void* dst, void* src);
void fn_1_259434(void* dst, void* src);
void fn_1_2A028C(void* dst, void* q4, void* q3, void* q2, void* q1);
}

extern "C" void fn_1_2592AC(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(u8*)(dst + 0) = *(u8*)(src + 0);
    *(u8*)(dst + 1) = *(u8*)(src + 1);
    *(f32*)(dst + 4) = *(f32*)(src + 4);
    *(f32*)(dst + 8) = *(f32*)(src + 8);
    *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
}

extern "C" void fn_1_2593F8(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(u8*)(dst + 0) = *(u8*)(src + 0);
    *(u8*)(dst + 1) = *(u8*)(src + 1);
    *(f32*)(dst + 4) = *(f32*)(src + 4);
    *(f32*)(dst + 8) = *(f32*)(src + 8);
    *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
}

extern "C" void fn_1_259434(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(f32*)(dst + 0x00) = *(f32*)(src + 0x00);
    *(f32*)(dst + 0x04) = *(f32*)(src + 0x04);
    *(f32*)(dst + 0x08) = *(f32*)(src + 0x08);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
    *(f32*)(dst + 0x1C) = *(f32*)(src + 0x1C);
    *(f32*)(dst + 0x20) = *(f32*)(src + 0x20);
    *(f32*)(dst + 0x24) = *(f32*)(src + 0x24);
    *(f32*)(dst + 0x28) = *(f32*)(src + 0x28);
    *(f32*)(dst + 0x2C) = *(f32*)(src + 0x2C);
    *(f32*)(dst + 0x30) = *(f32*)(src + 0x30);
    *(f32*)(dst + 0x34) = *(f32*)(src + 0x34);
    *(f32*)(dst + 0x38) = *(f32*)(src + 0x38);
}

extern "C" void fn_1_2592E8(void* dst_, void* src_) {
    char* src = (char*)src_;
    f32 q1[4];
    f32 q2[4];
    f32 q3[4];
    f32 q4[4];
    q1[0] = *(f32*)(src + 0x24);
    q1[1] = *(f32*)(src + 0x28);
    q1[2] = *(f32*)(src + 0x2C);
    q2[0] = *(f32*)(src + 0x18);
    q2[1] = *(f32*)(src + 0x1C);
    q2[2] = *(f32*)(src + 0x20);
    q3[0] = *(f32*)(src + 0xC);
    q3[1] = *(f32*)(src + 0x10);
    q3[2] = *(f32*)(src + 0x14);
    q4[0] = *(f32*)(src + 0);
    q4[1] = *(f32*)(src + 4);
    q4[2] = *(f32*)(src + 8);
    f32 c1[4];
    f32 c2[4];
    f32 c3[4];
    f32 c4[4];
    c1[0] = q1[0];
    c1[1] = q1[1];
    c1[2] = q1[2];
    c1[3] = q1[3];
    c2[0] = q2[0];
    c2[1] = q2[1];
    c2[2] = q2[2];
    c2[3] = q2[3];
    c3[0] = q3[0];
    c3[1] = q3[1];
    c3[2] = q3[2];
    c3[3] = q3[3];
    c4[0] = q4[0];
    c4[1] = q4[1];
    c4[2] = q4[2];
    c4[3] = q4[3];
    fn_1_2A028C(dst_, c4, c3, c2, c1);
}
