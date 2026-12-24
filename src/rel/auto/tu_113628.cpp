// REL unit .text 0x113628..0x1137A4: constructor of the nine-slot HUD reel
// (two widgets and a symbol id per slot, plus one caption object).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
void* fn_1_EE5E8(void* self, void* mgr);
void* fn_1_ED4FC(void* self, void* mgr);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_1_1137A4(void);
extern u8 lbl_1_data_13398[];
extern u8 lbl_1_data_13500[];
extern u8 lbl_1_data_141E0[];
extern u8 lbl_1_data_15310[];
extern u8 lbl_1_data_16AA8[];
}

typedef void* (*AllocFn)(void*, u32);
static inline void* alloc(void* mgr, u32 size) {
    return ((AllocFn)(*(void***)mgr)[0x1C / 4])(mgr, size);
}

extern "C" void* fn_1_113628(void* self, void* mgr) {
    PTR(self, 0) = mgr;
    PTR(self, 4) = lbl_1_data_13500;
    U8(self, 8) = 0;
    S32(self, 0x1C) = 0;
    PTR(self, 4) = lbl_1_data_16AA8;
    fn_80007024((u8*)self + 0x8C, (void*)fn_1_1137A4, 0, 0xC, 7);
    F32(self, 0xE4) = 0.0f;
    S32(self, 0xF4) = 0;
    for (s32 i = 0; i < 9; i++) {
        void* p = alloc(mgr, 0xB0);
        if (p) {
            fn_1_EE5E8(p, mgr);
            PTR(p, 4) = lbl_1_data_15310;
            F32(p, 0xAC) = 1.0f;
        }
        PTR(self, 0x20 + i * 0xC) = p;
        p = alloc(mgr, 0xAC);
        if (p) {
            fn_1_ED4FC(p, mgr);
            PTR(p, 4) = lbl_1_data_141E0;
        }
        PTR(self, 0x24 + i * 0xC) = p;
        S32(self, 0x28 + i * 0xC) = 0;
    }
    void* p = alloc(mgr, 0x8C);
    if (p) {
        fn_1_EE5E8(p, mgr);
        PTR(p, 4) = lbl_1_data_13398;
        S32(p, 0x28) = 0;
    }
    PTR(self, 0xE0) = p;
    return self;
}
