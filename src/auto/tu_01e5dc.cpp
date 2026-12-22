// REL unit .text 0x1E5DC..0x1E640: activation of the side camera (updated by
// fn_1_1E14C): unless only testing, pick the side at random.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual s32 next(s32 range);  // 0x14
};

struct Glob730 {
    u8 pad0[0x98];
    Rng rng;  // 0x98
};

extern "C" Glob730* lbl_1_bss_730;

struct SideCam {
    u8 pad0[0x10];
    u8 keepSide;  // 0x10
};

extern "C" s32 fn_1_1E5DC(SideCam* self, u8 testOnly) {
    if (!testOnly) {
        self->keepSide = lbl_1_bss_730->rng.next(2) > 0;
    }
    return 1;
}
