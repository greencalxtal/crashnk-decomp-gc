// REL unit .text 0x266414..0x2665BC: fn_1_266414 fills
// arg1 from arg0 counts (+0x10/+0xC) and the max of
// 0x1C and the two byte spans ((joint+0x24 ptr +
// count10*6) - arg0, (joint+0x18 ptr + countC*0x10) -
// arg0) into arg1+8. fn_1_266474 bounds-checks and
// returns the old *arg1 (or -1). fn_1_2664A4 expands
// three u16 indices at joint+0x24+idx*6 into 16-byte
// records from joint+0x18 (index*0x10 masked) copying
// four floats each into arg2. fn_1_266540 zeroes the
// first two words. fn_1_266550 destroys arg0 through
// fn_1_266ED0(arg0, fn_1_2665B4()) and frees it for
// s16 arg1 > 0; returns arg0.

typedef signed int s32;
typedef unsigned short u16;
typedef float f32;
typedef signed short s16;

extern "C" {
void fn_1_266414(void* arg0, void* arg1);
s32 fn_1_266474(void* arg0, s32* arg1);
void fn_1_2664A4(void* arg0, s32 arg1, void* arg2);
void fn_1_266540(void* arg0);
void* fn_1_266550(void* arg0, s16 arg1);
void* fn_1_2665B4();
void fn_1_266ED0(void* owner, void* node);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void fn_1_266414(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    s32 var = 0x1C;
    *(s32*)(arg1 + 0) = *(s32*)(arg0 + 0x10);
    *(s32*)(arg1 + 4) = *(u16*)(arg0 + 0xC);
    char* joint = *(char**)(arg0 + 0x18);
    s32 span1 = (s32)((*(char**)(joint + 0x24) + *(s32*)(arg0 + 0x10) * 6) - arg0);
    if (span1 > 0x1C) {
        var = span1;
    }
    s32 span2 = (s32)((*(char**)(joint + 0x18) + *(u16*)(arg0 + 0xC) * 0x10) - arg0);
    if (span2 > var) {
        var = span2;
    }
    *(s32*)(arg1 + 8) = var;
}

extern "C" s32 fn_1_266474(void* arg0_, s32* arg1) {
    char* arg0 = (char*)arg0_;
    s32 v = *arg1;
    if (v < 0 || v >= *(s32*)(arg0 + 0x10)) {
        return -1;
    }
    *arg1 = v + 1;
    return v;
}

extern "C" void fn_1_2664A4(void* arg0_, s32 arg1, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    char* joint = *(char**)(arg0 + 0x18);
    char* base = *(char**)(joint + 0x18);
    u16* row = (u16*)(*(char**)(joint + 0x24) + arg1 * 6);
    char* elem0 = base + ((row[0] * 0x10) & 0xFFFF0);
    char* elem1 = base + ((row[1] * 0x10) & 0xFFFF0);
    char* elem2 = base + ((row[2] * 0x10) & 0xFFFF0);
    *(f32*)(arg2 + 0) = *(f32*)(elem0 + 0);
    *(f32*)(arg2 + 4) = *(f32*)(elem0 + 4);
    *(f32*)(arg2 + 8) = *(f32*)(elem0 + 8);
    *(f32*)(arg2 + 0xC) = *(f32*)(elem0 + 0xC);
    *(f32*)(arg2 + 0x10) = *(f32*)(elem1 + 0);
    *(f32*)(arg2 + 0x14) = *(f32*)(elem1 + 4);
    *(f32*)(arg2 + 0x18) = *(f32*)(elem1 + 8);
    *(f32*)(arg2 + 0x1C) = *(f32*)(elem1 + 0xC);
    *(f32*)(arg2 + 0x20) = *(f32*)(elem2 + 0);
    *(f32*)(arg2 + 0x24) = *(f32*)(elem2 + 4);
    *(f32*)(arg2 + 0x28) = *(f32*)(elem2 + 8);
    *(f32*)(arg2 + 0x2C) = *(f32*)(elem2 + 0xC);
}

extern "C" void fn_1_266540(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = 0;
    *(void**)(arg0 + 4) = 0;
}

extern "C" void* fn_1_266550(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        fn_1_266ED0(arg0, fn_1_2665B4());
        if (arg1 > 0) {
            fn_1_236F64(arg0, (void*)8, 0x15);
        }
    }
    return arg0;
}
