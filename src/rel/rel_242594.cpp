// REL unit .text 0x242594..0x2425B4: zeroes arg0+0/+4,
// byte-stores *arg1 at arg0+8, then overwrites arg0+8 with
// arg0+4 (both stores preserved from the retail asm).

typedef unsigned char u8;

extern "C" void fn_1_242594(void* arg0, u8* arg1) {
    char* obj = (char*)arg0;
    *(void**)(obj + 0) = 0;
    u8 b = *arg1;
    *(void**)(obj + 4) = 0;
    *(u8*)(obj + 8) = b;
    *(void**)(obj + 8) = obj + 4;
}
