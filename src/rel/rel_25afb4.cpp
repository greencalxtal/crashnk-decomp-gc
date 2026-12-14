// REL unit .text 0x25AFB4..0x25AFD4: zeroes +0/+4,
// stores the byte at arg1 into +8, then stores arg0+4
// at +0xC.

typedef unsigned char u8;

extern "C" {
void fn_1_25AFB4(void* arg0, u8* arg1);
}

extern "C" void fn_1_25AFB4(void* arg0_, u8* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = 0;
    *(void**)(arg0 + 4) = 0;
    *(u8*)(arg0 + 8) = *arg1;
    *(void**)(arg0 + 0xC) = arg0 + 4;
}
