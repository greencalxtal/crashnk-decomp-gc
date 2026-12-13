// REL unit .text 0x2390FC..0x2392B4 region (3 functions):
// fn_1_2390FC teardown (vtable stamps 341B0->340F8->
// 3CF0, frees +0x38/+0x40 and +0x2C/+0x34 buffer pairs
// via fn_1_236F64(buf,count&0x7FFFFFFF,4) when count has
// no sign bit, fn_1_236F64(arg0,*(arg0+4),3) if s16>0);
// fn_1_2391C8 gap-buffer insert (grow via
// fn_1_236A84(arg0,need*2,1) when need>cap, backward
// byte copies shifting the tail and copying src,
// *(arg0+4)=need); fn_1_2392B4 formatting wrapper
// (fn_1_2396A0(&va,arg3,0xC) then
// vsnprintf(arg0,arg1,arg2,&va)). Arguments checked
// against the retail registers.

typedef signed short s16;
typedef signed int s32;

extern char lbl_1_data_340F8[];
extern char lbl_1_data_341B0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_2390FC(void* arg0, s16 arg1);
void fn_1_2391C8(void* arg0, s32 arg1, void* arg2, void* arg3);
void fn_1_2392B4(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_236F64(void* p, s32 count, int flag);
void fn_1_236A84(void* self, s32 size, int flag);
void fn_1_2396A0(void* buf, void* a, int size);
int vsnprintf(char* str, unsigned int size, const char* fmt, void* ap);
}

extern "C" void* fn_1_2390FC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_341B0;
        s32 cap40 = *(s32*)(arg0 + 0x40);
        if ((cap40 & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0x38), cap40 & 0x7FFFFFFF, 4);
        }
        s32 cap34 = *(s32*)(arg0 + 0x34);
        if ((cap34 & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0x2C), cap34 & 0x7FFFFFFF, 4);
        }
        *(void**)(arg0 + 0) = lbl_1_data_340F8;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 3);
        }
    }
    return arg0_;
}

extern "C" void fn_1_2391C8(void* arg0_, s32 arg1, void* arg2_, void* arg3) {
    (void)arg3;
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    s32 count0 = *(s32*)(arg0 + 4);
    s32 count2 = *(s32*)(arg2 + 4);
    s32 cap = *(s32*)(arg0 + 8) & 0x7FFFFFFF;
    s32 need = count2 + count0;
    if (need > cap && cap < need) {
        if (need > cap) {
            cap = need;
        }
        fn_1_236A84(arg0_, cap * 2, 1);
    }
    s32 tailLen = count0 - arg1;
    {
        char* srcPtr = *(char**)(arg0 + 0) + arg1 + (tailLen - 1);
        char* dstPtr = *(char**)(arg0 + 0) + arg1 + count2 + (tailLen - 1);
        s32 ctr = tailLen;
        if (tailLen - 1 >= 0) {
            do {
                *dstPtr = *srcPtr;
                srcPtr -= 1;
                dstPtr -= 1;
                ctr -= 1;
            } while (ctr != 0);
        }
    }
    {
        char* srcPtr = *(char**)(arg2 + 0) + (count2 - 1);
        char* dstPtr = *(char**)(arg0 + 0) + arg1 + (count2 - 1);
        s32 ctr = count2;
        if (count2 - 1 >= 0) {
            do {
                *dstPtr = *srcPtr;
                srcPtr -= 1;
                dstPtr -= 1;
                ctr -= 1;
            } while (ctr != 0);
        }
    }
    *(s32*)(arg0 + 4) = need;
}

extern "C" void fn_1_2392B4(void* arg0, void* arg1, void* arg2, void* arg3) {
    char vaBuf[0xC];
    fn_1_2396A0(vaBuf, arg3, 0xC);
    vsnprintf((char*)arg0, (unsigned int)arg1, (const char*)arg2, vaBuf);
}
