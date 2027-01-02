// REL unit .text 0x257084..0x257128: fn_1_257084 releases
// the holder at arg0+0x14 (refcount at *(ptr-0xC)+8,
// fn_1_2396E0 on the header when it goes negative) and,
// for s16 arg1 > 0, frees arg0 through
// fn_1_236F64(arg0,0x20,0x18); returns arg0. The holder
// test is retail's addic on arg0+0x14 itself.
// fn_1_2570FC bumps the lbl_1_bss_65390 counter at +8,
// points arg0+0x14 at the pool sub-object (+0xC) and
// zeroes +0x18/+0x1C.

typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

extern char lbl_1_bss_65390[];

extern "C" {
void* fn_1_257084(void* arg0, s16 arg1);
void* fn_1_2570FC(void* arg0);
void fn_1_2396E0(void* hdr);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void* fn_1_257084(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        if (arg0 + 0x14 != 0) {
            char* hdr = *(char**)(arg0 + 0x14) - 0xC;
            s32 rc = *(s32*)(hdr + 8) - 1;
            *(s32*)(hdr + 8) = rc;
            if (rc < 0) {
                fn_1_2396E0(hdr);
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, (void*)0x20, 0x18);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2570FC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* pool = lbl_1_bss_65390;
    *(s32*)(pool + 8) = *(s32*)(pool + 8) + 1;
    *(void**)(arg0 + 0x14) = pool + 0xC;
    *(void**)(arg0 + 0x1C) = 0;
    *(void**)(arg0 + 0x18) = 0;
    return arg0_;
}
