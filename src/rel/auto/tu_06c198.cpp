// REL unit .text 0x6C198..0x6C2FC: play an animation on a pool slot (two
// variants of the timed-record filler) and return the fraction of the current
// loop that has elapsed.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
extern char* lbl_1_bss_84C0;
extern const double lbl_1_rodata_14868;
extern const float lbl_1_rodata_14870;
double __cvt_sll_dbl(long long v);
// Parameter list as defined in rel_18356c; the fourth one is not read.
void fn_1_1837BC(void* self, void* obj, u32 a5, u32 a6, u32 sec, u32 sub, u32 a9, u32 a10, u8 flag);
void fn_1_183A48(void* self, void* obj, u32 a5, u32 a6, u32 sec, u32 sub, u32 a9, u32 a10, u8 flag);
}

extern "C" void fn_1_6C198(char* self, s32 anim, s32 a, s32 b, s32 flag) {
    *(s32*)(self + 0x40) = anim;
    char* obj = *(char**)self;
    char* clock = *(char**)(lbl_1_bss_84C0 + 4);
    fn_1_1837BC(*(void**)(obj + 0x1C), obj, anim, (u32)clock, 0, *(u32*)(clock + 0xC), a, b, flag);
}

extern "C" void fn_1_6C1E8(char* self, s32 anim, s32 a, s32 b, s32 flag) {
    *(s32*)(self + 0x40) = anim;
    char* obj = *(char**)self;
    char* clock = *(char**)(lbl_1_bss_84C0 + 4);
    fn_1_183A48(*(void**)(obj + 0x1C), obj, anim, (u32)clock, 0, *(u32*)(clock + 0xC), a, b, flag);
}

extern "C" float fn_1_6C238(char* self) {
    char* obj = *(char**)self;
    float length = (float)(lbl_1_rodata_14868 * __cvt_sll_dbl(*(long long*)(obj + 0xA8)));
    float start = (float)(lbl_1_rodata_14868 * __cvt_sll_dbl(*(long long*)(obj + 0x38)));
    float t = (float)(lbl_1_rodata_14868 * __cvt_sll_dbl(*(long long*)(obj + 0x28)));
    t = (t - start) / length;
    while (t > lbl_1_rodata_14870) {
        t -= lbl_1_rodata_14870;
    }
    return t;
}
