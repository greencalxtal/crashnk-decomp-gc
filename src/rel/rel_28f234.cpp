// REL unit .text 0x28F234..0x28F478 region:
// fn_1_28F234: when arg0+0x138 byte is clear, call
// slot 0x34(arg0) and return 0 when it returns 0,
// else set the byte. Copy arg0+0x120..0x12C floats
// to arg1, scale the matrix words at arg0+0xF0..
// +0x118 (skipping +0xFC/+0x10C offsets, leaving
// those locals uninitialized) by *(arg0+0x134),
// run fn_1_2396A0(out,scaled,0x30,scale), copy the
// 12-word out to arg2 and *(arg0+0x130) to *arg3.
// Returns 1. fn_1_28F3D0 copies the byte at +0x138
// and, when set, the 18 words at +0xF0..+0x134.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef u8 (*Slot34Fn)(void* self);

extern "C" {
s32 fn_1_28F234(void* arg0, void* arg1, void* arg2, f32* arg3);
void fn_1_28F3D0(void* arg0, void* arg1);
void fn_1_2396A0(f32* out, f32* scaled, s32 size, f32 scale);
}

extern "C" s32 fn_1_28F234(void* arg0_, void* arg1_, void* arg2_,
                           f32* arg3) {
    char* arg0 = (char*)arg0_;
    f32* arg1 = (f32*)arg1_;
    f32* arg2 = (f32*)arg2_;
    f32 scaled[12];
    f32 out[12];
    f32 scale;
    if (*(u8*)(arg0 + 0x138) == 0) {
        if (((Slot34Fn*)(*(char**)arg0_))[13](arg0_) == 0) {
            return 0;
        }
        *(u8*)(arg0 + 0x138) = 1;
    }
    arg1[0] = *(f32*)(arg0 + 0x120);
    arg1[1] = *(f32*)(arg0 + 0x124);
    arg1[2] = *(f32*)(arg0 + 0x128);
    arg1[3] = *(f32*)(arg0 + 0x12C);
    scale = *(f32*)(arg0 + 0x134);
    scaled[0] = *(f32*)(arg0 + 0xF0) * scale;
    scaled[1] = *(f32*)(arg0 + 0xF4) * scale;
    scaled[2] = *(f32*)(arg0 + 0xF8) * scale;
    scaled[4] = *(f32*)(arg0 + 0x100) * scale;
    scaled[5] = *(f32*)(arg0 + 0x104) * scale;
    scaled[6] = *(f32*)(arg0 + 0x108) * scale;
    scaled[8] = *(f32*)(arg0 + 0x110) * scale;
    scaled[9] = *(f32*)(arg0 + 0x114) * scale;
    scaled[10] = *(f32*)(arg0 + 0x118) * scale;
    fn_1_2396A0(out, scaled, 0x30, scale);
    arg2[0] = out[0];
    arg2[1] = out[1];
    arg2[2] = out[2];
    arg2[3] = out[3];
    arg2[4] = out[4];
    arg2[5] = out[5];
    arg2[6] = out[6];
    arg2[7] = out[7];
    arg2[8] = out[8];
    arg2[9] = out[9];
    arg2[10] = out[10];
    arg2[11] = out[11];
    *arg3 = *(f32*)(arg0 + 0x130);
    return 1;
}

extern "C" void fn_1_28F3D0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    s32 i;
    *(u8*)(arg0 + 0x138) = *(u8*)(arg1 + 0x138);
    if (*(u8*)(arg0 + 0x138) == 0) {
        return;
    }
    for (i = 0; i < 0x12; i++) {
        *(s32*)(arg0 + 0xF0 + i * 4) =
            *(s32*)(arg1 + 0xF0 + i * 4);
    }
}
