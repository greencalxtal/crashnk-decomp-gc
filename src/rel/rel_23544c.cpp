// REL unit .text 0x23544C..0x2354B8: fn_1_23544C returns the
// idx-th word of the list at self+0x2C (count at self+0x30) or 0
// when out of range; fn_1_235478 scans that list for the first
// entry whose +0x94 word equals the key.

typedef unsigned int u32;
typedef signed long s32;

extern "C" s32 fn_1_23544C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 < 0 || arg1 >= *(s32*)(arg0 + 0x30)) {
        return 0;
    }
    return *(s32*)(*(char**)(arg0 + 0x2C) + arg1 * 4);
}

extern "C" void* fn_1_235478(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 count = *(s32*)(arg0 + 0x30);
    for (s32 i = 0; i < count; i++) {
        char* entry = *(char**)(*(char**)(arg0 + 0x2C) + i * 4);
        if (*(u32*)(entry + 0x94) == arg1) {
            return entry;
        }
    }
    return 0;
}
