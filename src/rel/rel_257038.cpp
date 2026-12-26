// REL unit .text 0x257038..0x257054: stores arg1 at
// +0x30, zeroes the word at +0x6C, sets the byte at +0
// to 1 and the byte at +0x58 to 0.

typedef unsigned char u8;

extern "C" {
void* fn_1_257038(void* arg0, void* arg1);
}

extern "C" void* fn_1_257038(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0x30) = arg1;
    *(void**)(arg0 + 0x6C) = 0;
    *(u8*)(arg0 + 0) = 1;
    *(u8*)(arg0 + 0x58) = 0;
    return arg0_;
}
