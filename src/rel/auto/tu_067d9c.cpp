// main_rel unit .text 0x67D9C-0x67EAC

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" u8 lbl_1_data_D0EC[];
extern "C" void* lbl_1_bss_9A2C;

extern "C" void* fn_1_530B8(void* self, void* a1, void* a2, void* a3, void* a4,
                            f32* vec, void* a6, u32 a7, void* a8, void* a9,
                            void* a10);
extern "C" void fn_1_30A64(void* list);
extern "C" void fn_1_30A74(void* list);
extern "C" void* fn_1_53520(void* self, short flags);
extern "C" void fn_80006E00(void* p);

extern "C" void* fn_1_67D9C(void* self, void* a1, void* a2, void* a3, void* a4,
                            f32* vec, void* a6, void* a8, void* a9, void* a10) {
    fn_1_530B8(self, a1, a2, a3, a4, vec, a6, 7, a8, a9, a10);
    PTR(self, 0x4) = lbl_1_data_D0EC;
    PTR(self, 0x30) = lbl_1_data_D0EC + 0x10;
    S32(self, 0x270) = 0;
    U32(self, 0x274) = 0;
    for (s32 i = 63; i >= 0; i--) {
        U32(self, 0x170 + i * 4) = 0;
    }
    fn_1_30A64(lbl_1_bss_9A2C);
    return self;
}

extern "C" void* fn_1_67E30(void* self, short flags) {
    if (self != 0) {
        PTR(self, 0x4) = lbl_1_data_D0EC;
        PTR(self, 0x30) = lbl_1_data_D0EC + 0x10;
        fn_1_30A74(lbl_1_bss_9A2C);
        fn_1_53520(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
