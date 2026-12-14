// REL unit .text 0x250C44..0x250C68: sets the byte at
// +0xEC when it is zero and arg1 is non-null, then
// returns the pointer at +0x150.

typedef unsigned char u8;

extern "C" {
void* fn_1_250C44(void* arg0, void* arg1);
}

extern "C" void* fn_1_250C44(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(u8*)(arg0 + 0xEC) == 0 && arg1 != 0) {
        *(u8*)(arg0 + 0xEC) = 1;
    }
    return *(void**)(arg0 + 0x150);
}
