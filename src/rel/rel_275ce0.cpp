// REL unit .text 0x275CE0..0x275D00: zero +0/+4, store
// *arg1 byte at +8, then overwrite +8 with arg0+4.

typedef unsigned char u8;

#pragma optimization_level 1
extern "C" void fn_1_275CE0(char* arg0, u8* arg1) {
    u8 b = *arg1;
    void* zero = 0;
    *(void**)arg0 = zero;
    *(void**)(arg0 + 4) = zero;
    *(u8*)(arg0 + 8) = b;
    *(void**)(arg0 + 8) = arg0 + 4;
}
#pragma optimization_level 4
