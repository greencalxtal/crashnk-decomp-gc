// REL unit .text 0x258A30..0x258AA8: refcount release.
// When arg0 is non-null and *(arg0+4) is non-null,
// decrements ***(arg0+4); at zero frees *(arg0+0)
// through fn_80006B40 and *(arg0+4) through
// fn_80006E00. For s16 arg1 > 0 frees arg0 itself
// through fn_80006E00. Returns arg0.

typedef signed short s16;
typedef signed int s32;

extern "C" {
void* fn_1_258A30(void* arg0, s16 arg1);
void fn_80006B40(void* p);
void fn_80006E00(void* p);
}

extern "C" void* fn_1_258A30(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        if (*(void**)(arg0 + 4) != 0) {
            s32 rc = *(s32*)(*(char**)(arg0 + 4)) - 1;
            *(s32*)(*(char**)(arg0 + 4)) = rc;
            if (rc == 0) {
                fn_80006B40(*(void**)(arg0 + 0));
                fn_80006E00(*(void**)(arg0 + 4));
            }
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
