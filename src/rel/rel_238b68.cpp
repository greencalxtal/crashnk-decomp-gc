// REL unit .text 0x238B68..0x238BCC: if the last byte of the
// buffer is nonzero and the length is below 0xFF, copy the
// buffer to a stack buffer and NUL-terminate the copy (the copy
// itself is unused); returns the length, or 0 for null length.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;

extern "C" {
void* memcpy(void* dst, void* src, u32 n);
}

extern "C" u32 fn_1_238B68(void* arg0, u8* arg1, u32 arg2) {
    (void)arg0;
    if (arg2 == 0) {
        return 0;
    }
    if ((s8)arg1[arg2 - 1] != 0 && arg2 < 0xFF) {
        volatile u8 buf[256];
        memcpy((void*)buf, arg1, arg2);
        buf[arg2] = 0;
    }
    return arg2;
}
