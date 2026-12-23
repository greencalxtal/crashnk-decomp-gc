// REL unit .text 0x254570..0x254590: zeroes +0/+4, stores
// the byte at arg1 into +8, then overwrites +8 with arg0+4.

typedef unsigned char u8;

extern "C" {
void fn_1_254570(void* arg0, u8* arg1);
}

extern "C" void fn_1_254570(void* arg0_, u8* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = 0;
    *(void**)(arg0 + 4) = 0;
    *(u8*)(arg0 + 8) = *arg1;
    *(void**)(arg0 + 8) = arg0 + 4;
}
