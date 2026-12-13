// REL unit .text 0x242688..0x242694: stores 3 at arg0+0xF4.

typedef signed int s32;

extern "C" void fn_1_242688(void* arg0) {
    *(s32*)((char*)arg0 + 0xF4) = 3;
}
