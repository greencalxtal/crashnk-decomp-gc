// REL unit .text 0x89A1C..0x89AA0 (fn_1_89A1C): returns 5/4/3 for the first of
// three tables (+0x14, +0x10, +0xc) whose entry at slot-2 exceeds a threshold
// taken from the global at lbl_1_bss_84C0 (minus 10000 when two globals agree), else 0.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_84C0;

extern "C" s32 fn_1_89A1C(char* self, s32 slot) {
    char* g = (char*)lbl_1_bss_1ED2C;
    char* q = *(char**)((char*)lbl_1_bss_84C0 + 0x10);
    u32 thr = *(u32*)(q + 0xc);
    if (*(s32*)(g + 0x1a8) == *(s32*)(g + 0x1ac)) thr -= 0x2710;
    s32 off = (slot - 2) * 4;
    if (*(u32*)(*(char**)(self + 0x14) + off) > thr) return 5;
    if (*(u32*)(*(char**)(self + 0x10) + off) > thr) return 4;
    if (*(u32*)(*(char**)(self + 0xc) + off) > thr) return 3;
    return 0;
}
