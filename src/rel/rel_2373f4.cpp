// REL unit .text 0x2373F4..0x2374C8: byte readers that pull
// 1 or 4 bytes from the stream at arg0+8 through fn_1_238788;
// the 4-byte forms reverse the byte order (the float form
// returns the reversed word as float bits).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" {
u8 fn_1_2373F4(void* arg0);
s32 fn_1_237424(void* arg0);
f32 fn_1_237474(void* arg0);
void fn_1_238788(void* obj, void* out, int n);
}

extern "C" u8 fn_1_2373F4(void* arg0_) {
    char* arg0 = (char*)arg0_;
    u8 result;
    fn_1_238788(*(void**)(arg0 + 8), &result, 1);
    return result;
}

extern "C" s32 fn_1_237424(void* arg0_) {
    char* arg0 = (char*)arg0_;
    u8 buf[4];
    fn_1_238788(*(void**)(arg0 + 8), buf, 4);
#ifndef PORT  // the stream is already little-endian
    u8 t0 = buf[0];
    u8 t1 = buf[1];
    buf[0] = buf[3];
    buf[3] = t0;
    buf[1] = buf[2];
    buf[2] = t1;
#endif
    return *(s32*)buf;
}

extern "C" f32 fn_1_237474(void* arg0_) {
    char* arg0 = (char*)arg0_;
    u8 buf[4];
    fn_1_238788(*(void**)(arg0 + 8), buf, 4);
#ifndef PORT  // the stream is already little-endian
    u8 t0 = buf[0];
    u8 t1 = buf[1];
    buf[0] = buf[3];
    buf[3] = t0;
    buf[1] = buf[2];
    buf[2] = t1;
#endif
    return *(f32*)buf;
}
