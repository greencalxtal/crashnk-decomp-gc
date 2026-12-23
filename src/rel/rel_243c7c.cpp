// REL unit .text 0x243C7C..0x243C8C: returns the word at
// *(arg0+0xF0)+0x124, then +0x84.

typedef signed int s32;

extern "C" s32 fn_1_243C7C(void* arg0) {
    void* obj = *(void**)((char*)arg0 + 0xF0);
    obj = *(void**)((char*)obj + 0x124);
    return *(s32*)((char*)obj + 0x84);
}
