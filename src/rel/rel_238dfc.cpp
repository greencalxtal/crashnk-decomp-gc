// REL unit .text 0x238DFC..0x239080 region (4 functions):
// fn_1_238DFC teardown (vtable stamps 34198->341A4->
// 34068->3CF0, frees the +8 sub-object buffer via
// fn_1_236F64(buf,count*4,4) when its +8 count has no
// sign bit, fn_80006E00, fn_1_236F64(arg0,*(arg0+4),0xB)
// when s16 arg positive); fn_1_238EC8 creator (alloc
// 0x44/3, fn_1_238F50(made,arg1,arg2,arg3), append via
// fn_1_2374E8(arg0,res,1), *(arg0)=&1A60);
// fn_1_238F50 init (fn_1_238584(self), vtable 341B0,
// zeroed fields with 0x80000000 sentinels at +0x34/+0x40,
// optional owned copy of arg1 bytes into a fresh
// fn_1_236D64(arg2,4) buffer, *(+0xC) points at buffer
// or arg1, +0x10=0, +0x14/+0x18=arg2);
// fn_1_239080 (fn_1_2391C8(arg0+0x2C,*(arg0+0x30)-1,
// &localArg1,arg0), conditional fn_1_236F64 free,
// returns arg2). Arguments checked against the retail
// registers.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern char lbl_1_data_1A60[];
extern char lbl_1_data_34068[];
extern char lbl_1_data_34198[];
extern char lbl_1_data_341A4[];
extern char lbl_1_data_341B0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_238DFC(void* arg0, s16 arg1);
void* fn_1_238EC8(void* arg0, void* arg1, void* arg2, void* arg3);
void* fn_1_238F50(void* arg0, void* arg1, s32 arg2, u8 arg3);
s32 fn_1_239080(void* arg0, void* arg1, s32 arg2);
void* fn_1_236D64(int size, int align);
void fn_1_236F64(void* p, s32 count, int flag);
void fn_80006E00(void* p);
void* fn_1_2374E8(void* list, void* item, int one);
void fn_1_238584(void* self);
s32 fn_1_2391C8(void* a, s32 b, void* c, void* d);
}

extern "C" void* fn_1_238DFC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34198;
        char* sub = *(char**)(arg0 + 8);
        if (sub != 0) {
            s32 cnt = *(s32*)(sub + 8);
            if ((cnt & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(sub + 0), cnt * 4, 4);
            }
            fn_80006E00(sub);
        }
        *(void**)(arg0 + 8) = 0;
        *(void**)(arg0 + 0) = lbl_1_data_341A4;
        *(void**)(arg0 + 0) = lbl_1_data_34068;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0xB);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_238EC8(void* arg0_, void* arg1, void* arg2, void* arg3) {
    char* made = (char*)fn_1_236D64(0x44, 3);
    *(s32*)(made + 4) = 0x44;
    void* res = made;
    if (made != 0) {
        res = fn_1_238F50(made, arg1, (s32)(unsigned int)arg2, (u8)(unsigned int)arg3);
    }
    fn_1_2374E8(arg0_, res, 1);
    *(void**)((char*)arg0_ + 0) = lbl_1_data_1A60;
    return arg0_;
}

extern "C" void* fn_1_238F50(void* arg0_, void* arg1, s32 arg2, u8 arg3) {
    char* arg0 = (char*)arg0_;
    fn_1_238584(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_341B0;
    *(void**)(arg0 + 0x2C) = 0;
    *(void**)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x34) = (s32)0x80000000;
    *(void**)(arg0 + 0x38) = 0;
    *(void**)(arg0 + 0x3C) = 0;
    *(s32*)(arg0 + 0x40) = (s32)0x80000000;
    if (arg3 != 0) {
        void* src = arg1;
        s32 spC = arg2;
        s32 sp10 = arg2 | (s32)0x80000000;
        s32 cap = *(s32*)(arg0 + 0x40);
        if ((cap & 0x7FFFFFFF) < arg2) {
            if ((cap & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 0x38), cap & 0x7FFFFFFF, 4);
            }
            *(void**)(arg0 + 0x38) = fn_1_236D64(spC, 4);
            *(s32*)(arg0 + 0x40) = spC;
        }
        *(s32*)(arg0 + 0x3C) = spC;
        char* dst = *(char**)(arg0 + 0x38);
        char* srcPtr = (char*)src;
        s32 ctr = spC;
        if (spC > 0) {
            do {
                *dst = *srcPtr;
                srcPtr += 1;
                dst += 1;
                ctr -= 1;
            } while (ctr != 0);
        }
        if ((sp10 & 0x80000000) == 0) {
            fn_1_236F64(src, sp10 & 0x7FFFFFFF, 4);
        }
        *(void**)(arg0 + 0xC) = *(void**)(arg0 + 0x38);
    } else {
        *(void**)(arg0 + 0xC) = arg1;
    }
    *(void**)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = arg2;
    *(s32*)(arg0 + 0x18) = arg2;
    return arg0_;
}

extern "C" s32 fn_1_239080(void* arg0_, void* arg1, s32 arg2) {
    struct { void* sp8; s32 spC; s32 sp10; } at8; // contiguous in retail, read through its address
    char* arg0 = (char*)arg0_;
    at8.sp8 = arg1;
    at8.spC = arg2;
    at8.sp10 = arg2 | (s32)0x80000000;
    (void)at8.spC;
    fn_1_2391C8(arg0 + 0x2C, *(s32*)(arg0 + 0x30) - 1, &at8.sp8, arg0_);
    if ((at8.sp10 & 0x80000000) == 0) {
        fn_1_236F64(at8.sp8, at8.sp10 & 0x7FFFFFFF, 4);
    }
    return arg2;
}
