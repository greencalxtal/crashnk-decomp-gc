// REL unit .text 0x24BDE0..0x24BE04: lazy latch.
// If the byte at +0xEC is clear and arg1 is non-null,
// set it; returns the pointer at +0x150.

extern "C" {
void* fn_1_24BDE0(void* arg0, void* arg1);
}

extern "C" void* fn_1_24BDE0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(unsigned char*)(arg0 + 0xEC) == 0 && arg1 != 0) {
        *(unsigned char*)(arg0 + 0xEC) = 1;
    }
    return *(void**)(arg0 + 0x150);
}
