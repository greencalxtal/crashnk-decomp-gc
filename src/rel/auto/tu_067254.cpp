// main_rel unit .text 0x67254-0x67388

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

extern "C" u8 lbl_1_data_CFA0[];
extern "C" void* lbl_1_bss_1E0A4;

extern "C" s32 fn_1_57480(void* o);
extern "C" void fn_1_6554C(void* o);
extern "C" void fn_1_64730(void* drv, void* path);
extern "C" char* fn_1_673D0(void* object);
extern "C" void fn_1_67414(void* self, char* name);

extern "C" void fn_1_67254(void* self) {
    if (U8(self, 0x10)) {
        if (U8(self, 0x11)) {
            if (S32(self, 0x20) != fn_1_57480(PTR(self, 0xC))) {
                S32(self, 0x20) = fn_1_57480(PTR(self, 0xC));
                s32 n = S32(self, 0x20);
                if (n > 0 && n <= 3) {
                    void* drv = PTR(self, 0xC);
                    F32(drv, 0x1D8) = F32(self, 0x10 + n * 4);
                    if (!U8(drv, 0x205)) {
                        fn_1_6554C(drv);
                    }
                }
            }
        } else {
            void* path = PTR(lbl_1_bss_1E0A4, 0x20);
            if (path != 0 && U8(path, 0x18)) {
                fn_1_64730(PTR(self, 0xC), path);
                S32(self, 0x20) = 1;
                void* drv = PTR(self, 0xC);
                F32(drv, 0x1D8) = F32(self, 0x14);
                if (!U8(drv, 0x205)) {
                    fn_1_6554C(drv);
                }
                U8(self, 0x11) = 1;
            }
        }
    } else {
        fn_1_67414(self, fn_1_673D0(PTR(self, 0x8)));
    }
}

extern "C" void* fn_1_67360(void* self, void* alloc, void* owner, void* drv) {
    PTR(self, 0x0) = alloc;
    PTR(self, 0x4) = lbl_1_data_CFA0;
    PTR(self, 0x8) = owner;
    PTR(self, 0xC) = drv;
    U8(self, 0x10) = 0;
    U8(self, 0x11) = 0;
    return self;
}
