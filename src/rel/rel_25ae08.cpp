// REL unit .text 0x25AE08..0x25AED4: erase one word
// element at arg1 from the array at *(arg0+8) with
// count *(arg0+4): shifts the following words left by
// one (compiler-chunked copy in retail), decrements the
// count, returns arg1.

typedef signed int s32;

extern "C" {
void* fn_1_25AE08(void* arg0, void* arg1);
}

extern "C" void* fn_1_25AE08(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* elem = (char*)arg1_;
    s32 count = *(s32*)(arg0 + 4);
    char* end = *(char**)(arg0 + 8) + count * 4;
    s32 remaining = (s32)(end - elem) / 4 - 1;
    if (remaining > 0) {
        void** dst = (void**)elem;
        void** src = (void**)elem + 1;
        for (s32 i = 0; i < remaining; i++) {
            *dst++ = *src++;
        }
    }
    *(s32*)(arg0 + 4) = count - 1;
    return arg1_;
}
