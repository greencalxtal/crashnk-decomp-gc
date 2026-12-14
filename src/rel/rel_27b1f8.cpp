// REL unit .text 0x27B1F8..0x27B204: return the float at
// *(arg0+0x14)+0x14.

typedef float f32;

extern "C" f32 fn_1_27B1F8(void* arg0) {
    char* inner = *(char**)((char*)arg0 + 0x14);
    return *(f32*)(inner + 0x14);
}
