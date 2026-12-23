// REL unit .text 0x237CDC..0x237DA8: reads bytes through
// fn_1_238788(stream at arg0+8) into arg1 until the terminator
// byte arg3 (consuming one extra byte when the terminator is
// CR), the read fails, or arg2-1 bytes have been stored; the
// output is NUL-terminated and arg0 is returned.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed long s32;

extern "C" {
u32 fn_1_238788(void* stream, u8* out, int n);
}

extern "C" void* fn_1_237CDC(void* arg0_, u8* arg1, s32 arg2, u8 arg3) {
    char* arg0 = (char*)arg0_;
    void* stream = *(void**)(arg0 + 8);
    s8 term = (s8)arg3;
    s32 count = 0;
    u8* out = arg1;
    for (;;) {
        if (count >= arg2 - 1) {
            break;
        }
        u8 byte;
        if (fn_1_238788(stream, &byte, 1) == 0) {
            break;
        }
        s32 store = 0;
        if ((s8)byte != term) {
            store = 1;
        } else if (byte == 0xD) {
            fn_1_238788(stream, &byte, 1);
        }
        if (store != 1) {
            break;
        }
        out[count] = byte;
        count++;
    }
    arg1[count] = 0;
    return arg0_;
}
