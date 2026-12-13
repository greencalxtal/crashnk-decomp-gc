// REL unit .text 0x247DAC..0x247F74: fn_1_247DAC clears a
// 6-byte-element vector (empty destroy loop, count zeroed,
// buffer freed); fn_1_247E40 frees +8 pointers of 12-byte
// elements in reverse; fn_1_247EC0 destroys 12-byte
// elements via fn_1_247F78/fn_1_247F74 then frees their +8
// pointers and the buffer. Arguments checked against the
// retail registers.

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern "C" {
void* fn_1_247DAC(void* arg0, s16 arg1);
void fn_1_247E40(void* arg0);
void* fn_1_247EC0(void* arg0, s16 arg1);
void fn_1_236D24(void* p);
void fn_80006E00(void* arg0);
void fn_1_247F78(void* arg0);
void fn_1_247F74(void* arg0);
}

extern "C" void* fn_1_247DAC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        char* temp_r5 = *(char**)(arg0 + 8);
        char* temp_r4 = temp_r5 + *(s32*)(arg0 + 4) * 6;
        u32 var_ctr = (u32)((temp_r4 + 5) - temp_r5) / 6;
        if (temp_r4 > temp_r5) {
            do {
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        *(s32*)(arg0 + 4) = 0;
        if (*(void**)(arg0 + 8) != 0) {
            fn_1_236D24(*(void**)(arg0 + 8));
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void fn_1_247E40(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* temp_r31 = *(char**)(arg0 + 8);
    char* var_r30 = temp_r31 + *(s32*)(arg0 + 4) * 0xC;
    while (var_r30 > temp_r31) {
        var_r30 -= 0xC;
        int temp_cr0_eq = var_r30 == 0;
        if (temp_cr0_eq == 0 && temp_cr0_eq == 0 && temp_cr0_eq == 0 &&
            temp_cr0_eq == 0 && *(void**)(var_r30 + 8) != 0) {
            fn_1_236D24(*(void**)(var_r30 + 8));
        }
    }
    *(s32*)(arg0 + 4) = 0;
}

extern "C" void* fn_1_247EC0(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        char* temp_r30 = *(char**)(arg0 + 8);
        char* var_r31 = temp_r30 + *(s32*)(arg0 + 4) * 0xC;
        while (var_r31 > temp_r30) {
            var_r31 -= 0xC;
            int temp_cr0_eq = var_r31 == 0;
            if (temp_cr0_eq == 0 && temp_cr0_eq == 0 && temp_cr0_eq == 0 &&
                temp_cr0_eq == 0 && *(void**)(var_r31 + 8) != 0) {
                fn_1_247F78(var_r31);
                void* temp_r29 = *(void**)(var_r31 + 8);
                fn_1_247F74(var_r31);
                fn_1_236D24(temp_r29);
            }
        }
        *(s32*)(arg0 + 4) = 0;
        if (*(void**)(arg0 + 8) != 0) {
            fn_1_236D24(*(void**)(arg0 + 8));
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
